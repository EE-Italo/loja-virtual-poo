#ifndef LOJA_CARRINHO_HPP
#define LOJA_CARRINHO_HPP

#include <iosfwd>
#include <vector>

#include "loja/produto.hpp"

namespace loja {

// Herança privada (R9): o carrinho é *feito com* um vector, mas não *é* um vector.
// Guarda ponteiros observadores para produtos que pertencem ao acervo da loja
// (agregação, como na Unidade I): o carrinho não é dono de nada.
class Carrinho : private std::vector<const Produto*> {
    using Itens = std::vector<const Produto*>;

public:
    explicit Carrinho(double frete);

    // reexpostos: percorrer, contar, ver se está vazio e esvaziar
    using Itens::begin;
    using Itens::end;
    using Itens::size;
    using Itens::empty;
    using Itens::clear;
    // não reexpostos: push_back, insert, emplace, erase, operator[], resize...
    // a única porta de entrada é o operator+=

    // R12: membro, porque altera o carrinho à esquerda; devolve *this
    Carrinho& operator+=(const Produto& p);

    double subtotal() const;
    double frete() const { return frete_; }
    double total() const;

private:
    double frete_;
};

std::ostream& operator<<(std::ostream& os, const Carrinho& c);

}  // namespace loja

#endif
