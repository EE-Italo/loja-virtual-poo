#ifndef LOJA_TERMINAL_SAIDA_HPP
#define LOJA_TERMINAL_SAIDA_HPP

// Os operadores de saída são do FRONT-END DE TERMINAL, não do núcleo.
// Até a v2.0 eles moravam na biblioteca; a GUI provou que eram apresentação:
// a janela mostra os mesmos objetos sem precisar de ostream nenhum.
// Ficam no namespace loja para que a busca por ADL os encontre.

#include <ostream>
#include <type_traits>

#include "loja/cupom.hpp"
#include "loja/lista.hpp"
#include "loja/produto.hpp"

namespace loja {

// R12: livres, porque o operando da esquerda é o ostream
inline std::ostream& operator<<(std::ostream& os, const Produto& p) {
    return os << p.etiqueta();
}

inline std::ostream& operator<<(std::ostream& os, const Cupom& c) {
    return os << c.etiqueta();
}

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
