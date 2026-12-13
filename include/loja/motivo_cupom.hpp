#ifndef LOJA_MOTIVO_CUPOM_HPP
#define LOJA_MOTIVO_CUPOM_HPP

#include <string_view>

namespace loja {

// E3 · por que um código de cupom digitado pelo cliente foi recusado.
// Formato aceito: CAMPANHA-VALOR, por exemplo FARDA-15 (R$ 15 de desconto).
enum class MotivoCupom {
    CodigoVazio,            // o cliente apertou "aplicar" sem digitar nada
    SemSeparador,           // falta o '-' entre campanha e valor
    CampanhaDesconhecida,   // a loja não tem essa campanha
    ValorNaoNumerico,       // depois do '-' não vem um número
    ValorForaDoLimite,      // desconto zero ou acima do teto da loja
    CampanhaJaAplicada,     // o pedido já tem um cupom desta campanha
};

// literais: não aloca, e o switch cobre todos os valores (sem default)
std::string_view descrever(MotivoCupom motivo);

}  // namespace loja

#endif
