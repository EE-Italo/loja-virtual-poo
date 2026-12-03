#include "loja/acervo.hpp"

#include "loja/produto_indisponivel.hpp"

namespace loja {

const Produto& exigir_produto(const Acervo& acervo, int codigo) {
    for (const auto& p : acervo) {
        if (p->codigo() == codigo) {
            return *p;
        }
    }
    throw ProdutoIndisponivel(codigo);
}

}  // namespace loja
