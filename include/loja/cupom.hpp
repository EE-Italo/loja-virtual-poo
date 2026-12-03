#ifndef LOJA_CUPOM_HPP
#define LOJA_CUPOM_HPP

#include <iosfwd>
#include <string>

namespace loja {

// Cupom de desconto já validado: campanha + valor em reais abatido do pedido.
// É um valor (copiável), não um produto: dois cupons iguais são o mesmo cupom.
class Cupom {
public:
    Cupom(std::string campanha, double valor);

    const std::string& campanha() const { return campanha_; }
    double valor() const { return valor_; }

private:
    std::string campanha_;
    double valor_;
};

std::ostream& operator<<(std::ostream& os, const Cupom& c);

}  // namespace loja

#endif
