#ifndef LOJA_CONTADOR_DE_INSTANCIAS_HPP
#define LOJA_CONTADOR_DE_INSTANCIAS_HPP

namespace loja {

// T4 · CRTP: a classe derivada se passa como argumento da própria base,
//      e por isso cada tipo concreto ganha o SEU par de contadores.
//      class Roupa final : public Produto, public ContadorDeInstancias<Roupa>
//
// Escrever ContadorDeInstancias<Produto> nas concretas compilaria em silêncio
// e faria todas dividirem o mesmo contador -- o contrato.hpp proíbe isso.
template <typename T>
class ContadorDeInstancias {
public:
    static int vivos() { return vivos_; }
    static int criados() { return criados_; }

protected:
    // protegidos e NÃO-virtuais: ninguém usa esta base por ponteiro,
    // então ela não paga vtable nem destrutor virtual
    ContadorDeInstancias() noexcept {
        ++vivos_;
        ++criados_;
    }
    ContadorDeInstancias(const ContadorDeInstancias&) noexcept {   // copiar é nascer
        ++vivos_;
        ++criados_;
    }
    ContadorDeInstancias& operator=(const ContadorDeInstancias&) noexcept = default;
    ~ContadorDeInstancias() { --vivos_; }

private:
    inline static int vivos_ = 0;
    inline static int criados_ = 0;
};

}  // namespace loja

#endif
