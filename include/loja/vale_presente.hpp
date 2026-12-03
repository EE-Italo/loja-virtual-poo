#ifndef LOJA_VALE_PRESENTE_HPP
#define LOJA_VALE_PRESENTE_HPP

#include <string>

#include "loja/contador_de_instancias.hpp"
#include "loja/produto.hpp"

namespace loja {

// Concreta (R7): produto digital. Não tem tamanho, não vai pela transportadora;
// o código chega por e-mail ao presenteado.
class ValePresente final : public Produto,
                         public ContadorDeInstancias<ValePresente> {
public:
    ValePresente(std::string nomeVale, double valorNominal, std::string emailDestino);
    ~ValePresente() override;

    double preco() const override;
    std::string entrega() const override;

private:
    std::string email_;
};

}  // namespace loja

#endif
