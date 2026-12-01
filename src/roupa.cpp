#include "loja/roupa.hpp"

#include <stdexcept>
#include <utility>

namespace loja {

Roupa::Roupa(std::string nomeRoupa, double valor, std::string tamanho, double desconto)
    : Produto(std::move(nomeRoupa), valor), tamanho_(std::move(tamanho)), desconto_(desconto) {
    if (desconto < 0.0 || desconto >= 1.0) {
        throw std::invalid_argument("desconto deve estar em [0, 1)");
    }
    ++vivos_;
    ++criados_;
}

Roupa::~Roupa() { --vivos_; }

double Roupa::preco() const { return precoBase() * (1.0 - desconto_); }

std::string Roupa::entrega() const {
    return "pronta entrega, envio por transportadora (tam. " + tamanho_ + ")";
}

}  // namespace loja
