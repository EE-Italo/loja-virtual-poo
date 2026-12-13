#ifndef LOJA_GUI_JANELA_CAIXA_HPP
#define LOJA_GUI_JANELA_CAIXA_HPP

#include <QString>
#include <QWidget>
#include <string_view>

#include "loja/motivo_cupom.hpp"
#include "loja/painel_do_pedido.hpp"

class QLabel;
class QLineEdit;
class QListWidget;
class QListWidgetItem;
class QPushButton;

namespace loja {
class Pedido;
}

// B1 + C4: a janela do caixa. É um QWidget e cumpre o contrato de domínio
// PainelDoPedido, o mesmo que o terminal cumpre imprimindo.
// A base do Qt vem PRIMEIRO: o código que o moc gera presume isso.
class JanelaCaixa final : public QWidget, public loja::PainelDoPedido {
    Q_OBJECT

public:
    // a janela não é dona do pedido: só o acompanha
    explicit JanelaCaixa(loja::Pedido& pedido, QWidget* pai = nullptr);
    ~JanelaCaixa() override;

    // PainelDoPedido: o núcleo avisa, a janela redesenha
    void pedidoAtualizado(const loja::Pedido& pedido) override;
    void cupomRecusado(std::string_view codigo, loja::MotivoCupom motivo) override;

private:
    // ligados por connect (sintaxe moderna, ponteiro-para-membro)
    void adicionarDigitado();
    void adicionarDoAcervo(QListWidgetItem* item);
    void aplicarCupom();
    void limparPedido();

    void adicionar(int codigo);
    void preencherAcervo();
    void mostrarStatus(const QString& texto, bool erro);

    loja::Pedido& pedido_;

    // widgets: criados com new e com pai -- a árvore de objetos do Qt é a dona
    QListWidget* listaAcervo_;
    QLineEdit* editCodigo_;
    QPushButton* botaoAdicionar_;
    QListWidget* listaPedido_;
    QLineEdit* editCupom_;
    QPushButton* botaoCupom_;
    QLabel* rotuloTotal_;
    QPushButton* botaoLimpar_;
    QLabel* rotuloStatus_;
};

#endif
