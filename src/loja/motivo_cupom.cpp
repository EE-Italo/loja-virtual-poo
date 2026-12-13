#include "loja/motivo_cupom.hpp"

namespace loja {

std::string_view descrever(MotivoCupom motivo) {
    // sem default: se um motivo novo entrar no enum e não for tratado aqui,
    // -Wswitch avisa -- e com -Werror o projeto não compila
    switch (motivo) {
        case MotivoCupom::CodigoVazio:
            return "codigo vazio";
        case MotivoCupom::SemSeparador:
            return "falta o '-' entre campanha e valor";
        case MotivoCupom::CampanhaDesconhecida:
            return "campanha desconhecida";
        case MotivoCupom::ValorNaoNumerico:
            return "valor do desconto nao e numero";
        case MotivoCupom::ValorForaDoLimite:
            return "desconto fora do limite (1 a 50 reais)";
        case MotivoCupom::CampanhaJaAplicada:
            return "o pedido ja tem um cupom desta campanha";
    }
    return "motivo invalido";   // só alcançado com um valor fora do enum
}

}  // namespace loja
