#ifndef LOJA_ERRO_LOJA_HPP
#define LOJA_ERRO_LOJA_HPP

#include <stdexcept>
#include <string>

namespace loja {

// E1 · raiz das exceções da loja. Deriva de runtime_error, que já guarda a
// mensagem e implementa what(): não há std::string aqui dentro.
// Quem quiser tratar "qualquer falha da loja" captura const ErroLoja&.
class ErroLoja : public std::runtime_error {
public:
    explicit ErroLoja(const std::string& mensagem) : std::runtime_error(mensagem) {}
};

}  // namespace loja

#endif
