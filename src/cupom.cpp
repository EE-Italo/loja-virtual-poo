#include "loja/cupom.hpp"

#include <ostream>
#include <utility>

#include "loja/produto.hpp"   // formatarReais

namespace loja {

Cupom::Cupom(std::string campanha, double valor) : campanha_(std::move(campanha)), valor_(valor) {}

std::ostream& operator<<(std::ostream& os, const Cupom& c) {
    return os << "cupom " << c.campanha() << " (-" << formatarReais(c.valor()) << ")";
}

}  // namespace loja
