#include "loja/produto.hpp"

#include <iomanip>
#include <ostream>
#include <sstream>
#include <stdexcept>
#include <utility>

namespace loja {

Produto::Produto(std::string nomeProduto, double valorBase)
    : codigo_(proximoCodigo_++), nome_(std::move(nomeProduto)), precoBase_(valorBase) {
    if (valorBase < 0.0) {
        throw std::invalid_argument("preco base nao pode ser negativo");
    }
}

std::string Produto::etiqueta() const {
    // a moldura é sempre a mesma; preco() e entrega() variam por derivada
    return "[" + std::to_string(codigo_) + "] " + nome_ + " - " +
           formatarReais(preco()) + " | " + entrega();
}

std::ostream& operator<<(std::ostream& os, const Produto& p) {
    return os << p.etiqueta();
}

std::string formatarReais(double valor) {
    std::ostringstream ss;
    ss << std::fixed << std::setprecision(2) << valor;
    std::string s = ss.str();
    const auto ponto = s.find('.');
    if (ponto != std::string::npos) {
        s[ponto] = ',';
    }
    return "R$ " + s;
}

}  // namespace loja
