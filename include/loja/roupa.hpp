#ifndef LOJA_ROUPA_HPP
#define LOJA_ROUPA_HPP

#include <string>

#include "loja/produto.hpp"

namespace loja {

// Concreta (R7): peça de pronta entrega, física, com tamanho e desconto opcional.
class Roupa final : public Produto {
public:
    Roupa(std::string nomeRoupa, double valor, std::string tamanho, double desconto = 0.0);
    ~Roupa() override;

    double preco() const override;
    std::string entrega() const override;

    static int vivos() { return vivos_; }
    static int criados() { return criados_; }

private:
    std::string tamanho_;
    double desconto_;   // fração: 0.10 = 10%

    inline static int vivos_ = 0;     // R13
    inline static int criados_ = 0;
};

}  // namespace loja

#endif
