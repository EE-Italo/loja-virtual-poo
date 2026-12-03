#ifndef LOJA_ACERVO_HPP
#define LOJA_ACERVO_HPP

#include <memory>
#include <vector>

#include "loja/produto.hpp"

namespace loja {

// O acervo da loja é o dono dos produtos.
using Acervo = std::vector<std::unique_ptr<Produto>>;

// Promete DEVOLVER o produto do código pedido. Se ele não está no acervo,
// não há o que devolver: lança ProdutoIndisponivel.
const Produto& exigir_produto(const Acervo& acervo, int codigo);

}  // namespace loja

#endif
