#ifndef LOJA_CUPOM_RECUSADO_HPP
#define LOJA_CUPOM_RECUSADO_HPP

#include "loja/erro_loja.hpp"
#include "loja/motivo_cupom.hpp"

namespace loja {

// Folha de CONTEÚDO: o código chegou, mas não serve como cupom.
// A mensagem vai para a base; ao lado fica o motivo estruturado (um enum,
// cuja cópia não lança), que quem trata consulta sem reanalisar texto.
class CupomRecusado final : public ErroLoja {
public:
    explicit CupomRecusado(MotivoCupom motivo);
    MotivoCupom motivo() const noexcept { return motivo_; }

private:
    MotivoCupom motivo_;
};

}  // namespace loja

#endif
