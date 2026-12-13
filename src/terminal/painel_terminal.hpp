#ifndef LOJA_TERMINAL_PAINEL_TERMINAL_HPP
#define LOJA_TERMINAL_PAINEL_TERMINAL_HPP

#include <iostream>
#include <string_view>

#include "loja/motivo_cupom.hpp"
#include "loja/painel_do_pedido.hpp"
#include "loja/pedido.hpp"
#include "saida.hpp"

// O terminal cumpre o contrato PainelDoPedido à sua maneira: imprimindo.
// A janela Qt cumpre o mesmo contrato pondo o texto em widgets.
class PainelTerminal final : public loja::PainelDoPedido {
public:
    void pedidoAtualizado(const loja::Pedido& pedido) override {
        std::cout << "    [painel] pedido com " << pedido.carrinho().size() << " item(ns) e "
                  << pedido.cupons().size() << " cupom(ns): subtotal "
                  << loja::formatarReais(pedido.subtotal()) << ", desconto "
                  << loja::formatarReais(pedido.desconto()) << ", frete "
                  << loja::formatarReais(pedido.frete()) << ", total "
                  << loja::formatarReais(pedido.total()) << '\n';
    }

    void cupomRecusado(std::string_view codigo, loja::MotivoCupom motivo) override {
        // a MESMA função do núcleo que a janela usa no rótulo de status (C2)
        std::cout << "    [painel] cupom \"" << codigo << "\" recusado: "
                  << loja::descrever(motivo) << '\n';
    }
};

#endif
