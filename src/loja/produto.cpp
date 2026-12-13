#include "loja/produto.hpp"

#include <cmath>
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

std::string formatarReais(double valor) {
    // em centavos inteiros: nada de stream no núcleo, e nada de 0,1 + 0,2
    const long long centavos = std::llround(std::fabs(valor) * 100.0);
    std::string reais = std::to_string(centavos / 100);
    std::string resto = std::to_string(centavos % 100);
    if (resto.size() < 2) {
        resto.insert(0, "0");
    }
    return std::string(valor < 0.0 ? "-" : "") + "R$ " + reais + "," + resto;
}

}  // namespace loja
