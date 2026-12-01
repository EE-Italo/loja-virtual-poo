#ifndef LOJA_PERSONALIZAVEL_HPP
#define LOJA_PERSONALIZAVEL_HPP

#include <string>

namespace loja {

// Interface pura (R6): o contrato "aceita personalização" (bordado/estampa).
// Não é algo que o produto *é*, é algo que ele *cumpre*: uma farda aceita
// receber o nome da escola bordado; uma camiseta de pronta entrega, não.
class Personalizavel {
public:
    virtual ~Personalizavel() = default;

    virtual void personalizar(const std::string& texto) = 0;
    virtual double custoPersonalizacao() const = 0;
};

}  // namespace loja

#endif
