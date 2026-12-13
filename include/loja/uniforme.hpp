#ifndef LOJA_UNIFORME_HPP
#define LOJA_UNIFORME_HPP

#include <optional>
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

    // E2 · a farda pode não ter bordado: isso é resposta, não erro.
    // A quem pergunta: segue em frente com ou sem o texto (farda lisa).
    const std::optional<std::string>& bordado() const { return bordado_; }

private:
    std::optional<std::string> bordado_;   // nullopt = farda lisa

    static constexpr double taxaBordado = 8.00;          // por peça
    static constexpr double custoPorCaractere = 0.50;
};

}  // namespace loja

#endif
