#include <QApplication>
#include <memory>

#include "janela_caixa.hpp"
#include "loja/acervo.hpp"
#include "loja/pedido.hpp"
#include "loja/roupa.hpp"
#include "loja/uniforme.hpp"
#include "loja/vale_presente.hpp"

// O segundo front-end: o mesmo núcleo que o terminal usa, agora numa janela.
int main(int argc, char* argv[]) {
    QApplication app(argc, argv);

    // ordem de declaração = ordem inversa de destruição:
    // a janela morre primeiro, depois o pedido, por último o acervo
    loja::Acervo acervo;   // dono dos produtos (unique_ptr), como no terminal
    acervo.push_back(std::make_unique<loja::Roupa>("Camiseta basica", 49.90, "M"));
    acervo.push_back(std::make_unique<loja::Roupa>("Calca jeans", 129.90, "42", 0.10));
    auto farda = std::make_unique<loja::Uniforme>("Farda escolar", 59.90);
    farda->personalizar("Escola Sol");
    acervo.push_back(std::move(farda));
    acervo.push_back(std::make_unique<loja::Uniforme>("Farda lisa", 54.90));
    acervo.push_back(
        std::make_unique<loja::ValePresente>("Vale-presente", 100.00, "cliente@email.com"));

    loja::Pedido pedido(acervo, 20.00);

    JanelaCaixa janela(pedido);   // sem pai: a janela de topo vive na pilha do main
    janela.show();
    return QApplication::exec();
}
