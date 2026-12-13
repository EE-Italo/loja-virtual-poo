#include <string>

#include "loja/cupom_recusado.hpp"
#include "loja/produto_indisponivel.hpp"

namespace loja {

CupomRecusado::CupomRecusado(MotivoCupom motivo)
    : ErroLoja("cupom recusado: " + std::string(descrever(motivo))), motivo_(motivo) {}

ProdutoIndisponivel::ProdutoIndisponivel(int codigo)
    : ErroLoja("produto " + std::to_string(codigo) + " indisponivel no acervo"), codigo_(codigo) {}

}  // namespace loja
