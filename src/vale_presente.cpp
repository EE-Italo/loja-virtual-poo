#include "loja/vale_presente.hpp"

#include <utility>

namespace loja {

ValePresente::ValePresente(std::string nomeVale, double valorNominal, std::string emailDestino)
    : Produto(std::move(nomeVale), valorNominal), email_(std::move(emailDestino)) {
    ++vivos_;
    ++criados_;
}

ValePresente::~ValePresente() { --vivos_; }

double ValePresente::preco() const { return precoBase(); }   // paga-se o valor nominal

std::string ValePresente::entrega() const {
    return "digital, codigo enviado para " + email_;
}

}  // namespace loja
