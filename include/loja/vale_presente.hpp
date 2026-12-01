#ifndef LOJA_VALE_PRESENTE_HPP
#define LOJA_VALE_PRESENTE_HPP

#include <string>

#include "loja/produto.hpp"

namespace loja {

// Concreta (R7): produto digital. Não tem tamanho, não vai pela transportadora;
// o código chega por e-mail ao presenteado.
class ValePresente final : public Produto {
public:
    ValePresente(std::string nomeVale, double valorNominal, std::string emailDestino);
    ~ValePresente() override;

    double preco() const override;
    std::string entrega() const override;

    static int vivos() { return vivos_; }
    static int criados() { return criados_; }

private:
    std::string email_;

    inline static int vivos_ = 0;     // R13
    inline static int criados_ = 0;
};

}  // namespace loja

#endif
