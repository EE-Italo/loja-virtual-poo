#include "janela_caixa.hpp"

#include <QHBoxLayout>
#include <QLabel>
#include <QLineEdit>
#include <QListWidget>
#include <QMessageBox>
#include <QPushButton>
#include <QVBoxLayout>
#include <string>
#include <variant>

#include "loja/cupom.hpp"
#include "loja/erro_loja.hpp"
#include "loja/motivo_cupom.hpp"
#include "loja/pedido.hpp"
#include "loja/produto.hpp"
#include "loja/produto_indisponivel.hpp"

namespace {

// A fronteira: o núcleo fala std::string, a janela fala QString.
// A conversão acontece aqui, e em lugar nenhum antes.
QString paraQString(std::string_view texto) {
    return QString::fromUtf8(texto.data(), static_cast<qsizetype>(texto.size()));
}

}  // namespace

JanelaCaixa::JanelaCaixa(loja::Pedido& pedido, QWidget* pai)
    : QWidget(pai),
      pedido_(pedido),
      listaAcervo_(new QListWidget(this)),
      editCodigo_(new QLineEdit(this)),
      botaoAdicionar_(new QPushButton(QStringLiteral("Adicionar"), this)),
      listaPedido_(new QListWidget(this)),
      editCupom_(new QLineEdit(this)),
      botaoCupom_(new QPushButton(QStringLiteral("Aplicar cupom"), this)),
      rotuloTotal_(new QLabel(this)),
      botaoLimpar_(new QPushButton(QStringLiteral("Limpar pedido"), this)),
      rotuloStatus_(new QLabel(this)) {
    setWindowTitle(QStringLiteral("Loja virtual - caixa"));
    resize(900, 520);

    editCodigo_->setPlaceholderText(QStringLiteral("codigo do produto, ex.: 100"));
    editCupom_->setPlaceholderText(QStringLiteral("cupom, ex.: FARDA-15"));
    rotuloStatus_->setWordWrap(true);

    // B2: só layouts, nada por coordenada. Os layouts recebem pai ao serem
    // aninhados, e os widgets passam a ser filhos da janela.
    auto* colunaAcervo = new QVBoxLayout;
    colunaAcervo->addWidget(new QLabel(QStringLiteral("<b>Acervo</b> (duplo clique adiciona)"), this));
    colunaAcervo->addWidget(listaAcervo_);
    auto* linhaCodigo = new QHBoxLayout;
    linhaCodigo->addWidget(editCodigo_);
    linhaCodigo->addWidget(botaoAdicionar_);
    colunaAcervo->addLayout(linhaCodigo);

    auto* colunaPedido = new QVBoxLayout;
    colunaPedido->addWidget(new QLabel(QStringLiteral("<b>Pedido</b>"), this));
    colunaPedido->addWidget(listaPedido_);
    auto* linhaCupom = new QHBoxLayout;
    linhaCupom->addWidget(editCupom_);
    linhaCupom->addWidget(botaoCupom_);
    colunaPedido->addLayout(linhaCupom);
    auto* linhaTotal = new QHBoxLayout;
    linhaTotal->addWidget(rotuloTotal_, 1);
    linhaTotal->addWidget(botaoLimpar_);
    colunaPedido->addLayout(linhaTotal);

    auto* colunas = new QHBoxLayout;
    colunas->addLayout(colunaAcervo, 1);
    colunas->addLayout(colunaPedido, 1);

    auto* raiz = new QVBoxLayout(this);   // o layout raiz pertence à janela
    raiz->addLayout(colunas);
    raiz->addWidget(rotuloStatus_);

    // B4: connect moderno, ponteiro-para-membro. O botão não conhece a janela:
    // ele emite clicked, e quem quiser que se ligue.
    connect(botaoAdicionar_, &QPushButton::clicked, this, &JanelaCaixa::adicionarDigitado);
    connect(editCodigo_, &QLineEdit::returnPressed, this, &JanelaCaixa::adicionarDigitado);
    connect(listaAcervo_, &QListWidget::itemDoubleClicked, this, &JanelaCaixa::adicionarDoAcervo);
    connect(botaoCupom_, &QPushButton::clicked, this, &JanelaCaixa::aplicarCupom);
    connect(editCupom_, &QLineEdit::returnPressed, this, &JanelaCaixa::aplicarCupom);
    connect(botaoLimpar_, &QPushButton::clicked, this, &JanelaCaixa::limparPedido);

    preencherAcervo();
    pedido_.observar(this);       // daqui em diante o núcleo avisa esta janela
    pedidoAtualizado(pedido_);
    mostrarStatus(QStringLiteral("Digite o codigo de um produto ou um cupom."), false);
}

JanelaCaixa::~JanelaCaixa() {
    pedido_.observar(nullptr);    // o pedido sobrevive à janela: não pode avisá-la depois
}

// ---------------------------------------------------------------- PainelDoPedido

void JanelaCaixa::pedidoAtualizado(const loja::Pedido& pedido) {
    // C1: a lista é um REFLEXO das coleções do núcleo (Lista<const Produto*> e
    // Lista<Cupom>), redesenhada a cada aviso -- não uma segunda cópia dos dados
    listaPedido_->clear();
    for (const loja::Produto* produto : pedido.carrinho()) {
        listaPedido_->addItem(paraQString(produto->etiqueta()));
    }
    for (const loja::Cupom& cupom : pedido.cupons()) {
        listaPedido_->addItem(paraQString(cupom.etiqueta()));
    }

    rotuloTotal_->setText(QStringLiteral("Subtotal %1  |  desconto %2  |  frete %3  |  <b>total %4</b>")
                              .arg(paraQString(loja::formatarReais(pedido.subtotal())),
                                   paraQString(loja::formatarReais(pedido.desconto())),
                                   paraQString(loja::formatarReais(pedido.frete())),
                                   paraQString(loja::formatarReais(pedido.total()))));
    mostrarStatus(QStringLiteral("Pedido atualizado."), false);
}

void JanelaCaixa::cupomRecusado(std::string_view codigo, loja::MotivoCupom motivo) {
    // C2: o texto do motivo vem de loja::descrever, a MESMA função que o
    // terminal imprime. Nenhum switch sobre MotivoCupom mora na GUI.
    mostrarStatus(QStringLiteral("Cupom \"%1\" recusado: %2")
                      .arg(paraQString(codigo), paraQString(loja::descrever(motivo))),
                  true);
}

// ------------------------------------------------------------------ ações

void JanelaCaixa::adicionarDigitado() {
    bool ok = false;
    const int codigo = editCodigo_->text().trimmed().toInt(&ok);
    if (!ok) {
        // B5: entrada inválida abre um diálogo em vez de ser ignorada
        QMessageBox::warning(this, QStringLiteral("Codigo invalido"),
                             QStringLiteral("\"%1\" nao e um codigo de produto.\n\n"
                                            "Digite o numero que aparece entre colchetes no acervo.")
                                 .arg(editCodigo_->text()));
        return;
    }
    adicionar(codigo);
}

void JanelaCaixa::adicionarDoAcervo(QListWidgetItem* item) {
    adicionar(item->data(Qt::UserRole).toInt());
}

void JanelaCaixa::adicionar(int codigo) {
    try {
        pedido_.adicionarProduto(codigo);
        editCodigo_->clear();
    } catch (const loja::ProdutoIndisponivel& e) {
        // C3: a exceção vira diálogo -- o what() e, ao lado, o dado estruturado
        QMessageBox::warning(this, QStringLiteral("Produto indisponivel"),
                             QStringLiteral("%1\n\nCodigo pedido: %2")
                                 .arg(QString::fromUtf8(e.what()))
                                 .arg(e.codigo()));
        mostrarStatus(QString::fromUtf8(e.what()), true);
    } catch (const loja::ErroLoja& e) {   // qualquer outra falha da loja
        QMessageBox::critical(this, QStringLiteral("Erro da loja"), QString::fromUtf8(e.what()));
    }
}

void JanelaCaixa::aplicarCupom() {
    const std::string codigo = editCupom_->text().trimmed().toStdString();
    // a recusa chega por cupomRecusado(), o sucesso por pedidoAtualizado()
    const auto resposta = pedido_.aplicarCupom(codigo);
    if (std::holds_alternative<loja::Cupom>(resposta)) {
        editCupom_->clear();
    }
}

void JanelaCaixa::limparPedido() { pedido_.limpar(); }

// ------------------------------------------------------------- auxiliares

void JanelaCaixa::preencherAcervo() {
    listaAcervo_->clear();
    for (const auto& produto : pedido_.acervo()) {
        auto* item = new QListWidgetItem(paraQString(produto->etiqueta()), listaAcervo_);
        item->setData(Qt::UserRole, produto->codigo());   // a lista é dona do item
    }
}

void JanelaCaixa::mostrarStatus(const QString& texto, bool erro) {
    rotuloStatus_->setText(texto);
    rotuloStatus_->setStyleSheet(erro ? QStringLiteral("color: #b00020; font-weight: bold;")
                                      : QStringLiteral("color: #1b5e20;"));
}
