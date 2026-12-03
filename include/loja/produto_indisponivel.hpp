#ifndef LOJA_PRODUTO_INDISPONIVEL_HPP
#define LOJA_PRODUTO_INDISPONIVEL_HPP

#include "loja/erro_loja.hpp"

namespace loja {

// Folha de ACESSO: não deu para chegar no produto -- o código pedido não está
// (ou não está mais) no acervo. Guarda o código, não uma frase sobre ele.
class ProdutoIndisponivel final : public ErroLoja {
public:
    explicit ProdutoIndisponivel(int codigo);
    int codigo() const noexcept { return codigo_; }

private:
    int codigo_;
};

}  // namespace loja

#endif
