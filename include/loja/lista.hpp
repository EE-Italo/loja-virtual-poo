#ifndef LOJA_LISTA_HPP
#define LOJA_LISTA_HPP

#include <ostream>
#include <type_traits>
#include <vector>

#include "loja/cupom.hpp"
#include "loja/produto.hpp"

namespace loja {

// T1 · O que o pedido soma. Na Unidade II isto era o Carrinho, escrito só para
// ponteiros de produto. O pedido também precisa de uma lista de cupons, que se
// soma, se percorre e se imprime do mesmo jeito -- seria a mesma classe copiada.
//
// Herança privada (R9): a lista é FEITA com um vector, não É um vector.
// A definição inteira mora aqui: template não tem .cpp.
template <typename T>
class Lista : private std::vector<T> {
    // T2 · restrições, na definição -- quem instancia errado lê estas frases
    static_assert(!std::is_pointer_v<T> ||
                      std::is_base_of_v<Produto, std::remove_cv_t<std::remove_pointer_t<T>>>,
                  "Lista<T*>: so aponta para Produto -- a lista guarda itens do acervo da loja, "
                  "e qualquer outro ponteiro nao tem preco()");
    static_assert(!std::is_pointer_v<T> || std::is_const_v<std::remove_pointer_t<T>>,
                  "Lista<T*>: o ponteiro tem de ser para const -- a lista so observa o acervo; "
                  "quem esta comprando nao pode mudar o preco nem o bordado de um produto da loja");
    static_assert(std::is_pointer_v<T> || std::is_copy_constructible_v<T>,
                  "Lista<T>: por valor, so tipos copiaveis como Cupom -- um Produto nao se guarda "
                  "por valor: copiar a peca seria vende-la duas vezes (e Produto nao e copiavel)");

    using Itens = std::vector<T>;

public:
    // reexpostos: percorrer, contar, ver se está vazia, esvaziar
    using Itens::begin;
    using Itens::end;
    using Itens::size;
    using Itens::empty;
    using Itens::clear;
    // NÃO reexpostos: push_back, insert, erase, operator[]... a entrada é o +=

    // R12: membro, altera a lista à esquerda e devolve *this, como o += embutido
    Lista& operator+=(const T& item) {
        Itens::push_back(item);
        return *this;
    }

    // T3 · operação própria, decidida em tempo de compilação conforme o T
    double soma() const {
        double total = 0.0;
        for (const T& item : *this) {
            if constexpr (std::is_pointer_v<T>) {
                total += item->preco();   // produto: preço polimórfico (virtual)
            } else {
                total += item.valor();    // cupom: valor do desconto
            }
        }
        return total;
    }
};

// os apelidos mantêm o caso comum curto
using Carrinho = Lista<const Produto*>;
using ListaDeCupons = Lista<Cupom>;

template <typename T>
std::ostream& operator<<(std::ostream& os, const Lista<T>& lista) {
    for (const T& item : lista) {
        os << "    - ";
        if constexpr (std::is_pointer_v<T>) {
            os << *item;
        } else {
            os << item;
        }
        os << '\n';
    }
    return os << "    soma: " << formatarReais(lista.soma()) << '\n';
}

}  // namespace loja

#endif
