#include "loja/pedido.hpp"

#include <algorithm>
#include <stdexcept>

namespace loja {

Pedido::Pedido(const Acervo& acervo, double frete) : acervo_(acervo), frete_(frete) {
    if (frete < 0.0) {
        throw std::invalid_argument("frete nao pode ser negativo");
    }
}

void Pedido::adicionarProduto(int codigo) {
    carrinho_ += &exigir_produto(acervo_, codigo);   // lança antes de mudar o carrinho
    avisar();
}

std::variant<Cupom, MotivoCupom> Pedido::aplicarCupom(std::string_view codigo) {
    auto resposta = interpretar_cupom(codigo);   // a mesma validação de sempre

    if (const Cupom* novo = std::get_if<Cupom>(&resposta)) {
        for (const Cupom& c : cupons_) {
            if (c.campanha() == novo->campanha()) {
                resposta = MotivoCupom::CampanhaJaAplicada;   // uma por campanha
                break;
            }
        }
    }

    if (const MotivoCupom* motivo = std::get_if<MotivoCupom>(&resposta)) {
        if (painel_ != nullptr) {
            painel_->cupomRecusado(codigo, *motivo);
        }
    } else {
        cupons_ += std::get<Cupom>(resposta);
        avisar();
    }
    return resposta;
}

void Pedido::limpar() {
    carrinho_.clear();
    cupons_.clear();
    avisar();
}

double Pedido::desconto() const { return std::min(cupons_.soma(), subtotal()); }

void Pedido::avisar() {
    if (painel_ != nullptr) {
        painel_->pedidoAtualizado(*this);
    }
}

}  // namespace loja
