#ifndef LOJA_ROUPA_HPP
#define LOJA_ROUPA_HPP

#include <string>

#include "loja/contador_de_instancias.hpp"
#include "loja/produto.hpp"

namespace loja {

// Concreta (R7): peça de pronta entrega, física, com tamanho e desconto opcional.
class Roupa final : public Produto,
                  public ContadorDeInstancias<Roupa> {
public:
    Roupa(std::string nomeRoupa, double valor, std::string tamanho, double desconto = 0.0);
    ~Roupa() override;

    double preco() const override;
    std::string entrega() const override;

private:
    std::string tamanho_;
    double desconto_;   // fração: 0.10 = 10%
};

}  // namespace loja

#endif
