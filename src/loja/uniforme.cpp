#include "loja/uniforme.hpp"

#include <utility>

namespace loja {

Uniforme::Uniforme(std::string nomeUniforme, double valor)
    : Produto(std::move(nomeUniforme), valor) {}

Uniforme::~Uniforme() = default;

double Uniforme::preco() const { return precoBase() + custoPersonalizacao(); }

std::string Uniforme::entrega() const {
    if (!bordado_) {
        return "liso, envio por transportadora";
    }
    return "sob encomenda com bordado \"" + *bordado_ + "\", ate 7 dias uteis";
}

void Uniforme::personalizar(const std::string& texto) {
    if (texto.empty()) {
        bordado_.reset();   // pedir bordado vazio é desistir do bordado
    } else {
        bordado_ = texto;
    }
}

double Uniforme::custoPersonalizacao() const {
    if (!bordado_) {
        return 0.0;
    }
    return taxaBordado + custoPorCaractere * static_cast<double>(bordado_->size());
}

}  // namespace loja
