#ifndef LOJA_UNIFORME_HPP
#define LOJA_UNIFORME_HPP

#include <string>

#include "loja/contador_de_instancias.hpp"
#include "loja/personalizavel.hpp"
#include "loja/produto.hpp"

namespace loja {

// Concreta com herança múltipla (R7 + R8): é um Produto e cumpre o contrato
// Personalizavel. A farda recebe bordado (nome da escola/empresa) e só é
// produzida depois do pedido.
class Uniforme final : public Produto,
                       public Personalizavel,
                       public ContadorDeInstancias<Uniforme> {
public:
    Uniforme(std::string nomeUniforme, double valor);
    ~Uniforme() override;

    double preco() const override;
    std::string entrega() const override;

    void personalizar(const std::string& texto) override;
    double custoPersonalizacao() const override;

private:
    std::string bordado_;

    static constexpr double taxaBordado = 8.00;          // por peça
    static constexpr double custoPorCaractere = 0.50;
};

}  // namespace loja

#endif
