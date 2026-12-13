#ifndef LOJA_CUPOM_HPP
#define LOJA_CUPOM_HPP

#include <string>
#include <string_view>
#include <variant>

#include "loja/motivo_cupom.hpp"

namespace loja {

class Cupom;
std::variant<Cupom, MotivoCupom> interpretar_cupom(std::string_view codigo);

// Cupom de desconto já validado: campanha + valor em reais abatido do pedido.
// É um valor (copiável), não um produto: dois cupons iguais são o mesmo cupom.
// O construtor é privado: o único jeito de nascer um Cupom é passar pela
// validação de interpretar_cupom (ou de exigir_cupom, que a reaproveita).
class Cupom {
public:
    const std::string& campanha() const { return campanha_; }
    double valor() const { return valor_; }

    // texto do domínio: "cupom FARDA (-R$ 15,00)", o mesmo nos dois front-ends
    std::string etiqueta() const;

private:
    Cupom(std::string campanha, double valor);
    friend std::variant<Cupom, MotivoCupom> interpretar_cupom(std::string_view codigo);

    std::string campanha_;
    double valor_;
};

// E3/E4 · o par de promessas sobre a MESMA validação do código digitado.

// Promete RESPONDER se o código serve: ou o Cupom, ou o motivo da recusa.
// A tela de checkout usa o motivo para escolher a mensagem ao cliente.
std::variant<Cupom, MotivoCupom> interpretar_cupom(std::string_view codigo);

// Promete DEVOLVER um Cupom. Reaproveita interpretar_cupom (valida uma vez só)
// e, se não pode cumprir, lança CupomRecusado com o motivo.
Cupom exigir_cupom(std::string_view codigo);

}  // namespace loja

#endif
