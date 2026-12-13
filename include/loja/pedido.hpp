#ifndef LOJA_PEDIDO_HPP
#define LOJA_PEDIDO_HPP

#include <string_view>
#include <variant>

#include "loja/acervo.hpp"
#include "loja/cupom.hpp"
#include "loja/lista.hpp"
#include "loja/motivo_cupom.hpp"
#include "loja/painel_do_pedido.hpp"

namespace loja {

// O pedido em andamento no caixa: o carrinho, os cupons e o frete.
// Até a v2.0 estas contas (frete, total, cupom repetido) moravam no main do
// terminal; a GUI precisaria repeti-las. Agora as duas telas usam esta classe.
//
// Posse: o Pedido NÃO é dono do acervo (referência) nem do painel (ponteiro
// observador). Ele é dono só das suas duas listas.
class Pedido {
public:
    Pedido(const Acervo& acervo, double frete);

    Pedido(const Pedido&) = delete;              // um pedido é um só no caixa
    Pedido& operator=(const Pedido&) = delete;

    // quem acompanha o pedido; nullptr para ninguém. Não transfere posse.
    void observar(PainelDoPedido* painel) noexcept { painel_ = painel; }

    // promete pôr o produto no carrinho: código fora do acervo lança
    // ProdutoIndisponivel (C3)
    void adicionarProduto(int codigo);

    // responde se o cupom entrou: o Cupom aplicado, ou o motivo da recusa (C2)
    std::variant<Cupom, MotivoCupom> aplicarCupom(std::string_view codigo);

    void limpar();

    const Acervo& acervo() const noexcept { return acervo_; }
    const Carrinho& carrinho() const noexcept { return carrinho_; }
    const ListaDeCupons& cupons() const noexcept { return cupons_; }

    double subtotal() const { return carrinho_.soma(); }
    double desconto() const;   // nunca maior que o subtotal
    double frete() const noexcept { return carrinho_.empty() ? 0.0 : frete_; }
    double total() const { return subtotal() - desconto() + frete(); }

private:
    void avisar();

    const Acervo& acervo_;
    Carrinho carrinho_;
    ListaDeCupons cupons_;
    double frete_;
    PainelDoPedido* painel_ = nullptr;
};

}  // namespace loja

#endif
