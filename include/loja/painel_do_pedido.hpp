#ifndef LOJA_PAINEL_DO_PEDIDO_HPP
#define LOJA_PAINEL_DO_PEDIDO_HPP

#include <string_view>

#include "loja/motivo_cupom.hpp"

namespace loja {

class Pedido;

// Interface de domínio (C4): o contrato "acompanha um pedido em andamento".
// O Pedido avisa quem estiver acompanhando, sem saber quem é: o terminal
// imprime, a janela atualiza a lista e o rótulo de status. O núcleo só
// conhece este contrato, nunca um front-end concreto.
class PainelDoPedido {
public:
    virtual ~PainelDoPedido() = default;

    // os itens, os cupons ou o total mudaram
    virtual void pedidoAtualizado(const Pedido& pedido) = 0;

    // o cliente digitou um cupom e ele não entrou -- o motivo diz por quê
    virtual void cupomRecusado(std::string_view codigo, MotivoCupom motivo) = 0;
};

}  // namespace loja

#endif
