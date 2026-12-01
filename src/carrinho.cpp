#include "loja/carrinho.hpp"

#include <ostream>
#include <stdexcept>

namespace loja {

Carrinho::Carrinho(double frete) : frete_(frete) {
    if (frete < 0.0) {
        throw std::invalid_argument("frete nao pode ser negativo");
    }
}

Carrinho& Carrinho::operator+=(const Produto& p) {
    push_back(&p);
    return *this;
}

double Carrinho::subtotal() const {
    double soma = 0.0;
    for (const Produto* p : *this) {
        soma += p->preco();   // chamada virtual
    }
    return soma;
}

double Carrinho::total() const { return empty() ? 0.0 : subtotal() + frete_; }

std::ostream& operator<<(std::ostream& os, const Carrinho& c) {
    os << "  carrinho com " << c.size() << " item(ns):\n";
    for (const Produto* p : c) {
        os << "    - " << *p << '\n';
    }
    os << "  subtotal: " << formatarReais(c.subtotal()) << '\n'
       << "  frete:    " << formatarReais(c.frete()) << '\n'
       << "  total:    " << formatarReais(c.total()) << '\n';
    return os;
}

}  // namespace loja
