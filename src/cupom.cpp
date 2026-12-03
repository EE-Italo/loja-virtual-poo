#include "loja/cupom.hpp"

#include <array>
#include <charconv>
#include <ostream>
#include <utility>

#include "loja/cupom_recusado.hpp"
#include "loja/produto.hpp"   // formatarReais

namespace loja {

namespace {
constexpr std::array<std::string_view, 3> campanhasAtivas{"FARDA", "BOASVINDAS", "VOLTAAULAS"};
constexpr int descontoMinimo = 1;    // reais
constexpr int descontoMaximo = 50;   // teto da loja por cupom
}  // namespace

Cupom::Cupom(std::string campanha, double valor) : campanha_(std::move(campanha)), valor_(valor) {}

std::ostream& operator<<(std::ostream& os, const Cupom& c) {
    return os << "cupom " << c.campanha() << " (-" << formatarReais(c.valor()) << ")";
}

std::variant<Cupom, MotivoCupom> interpretar_cupom(std::string_view codigo) {
    if (codigo.empty()) {
        return MotivoCupom::CodigoVazio;
    }
    const auto traco = codigo.find('-');
    if (traco == std::string_view::npos) {
        return MotivoCupom::SemSeparador;
    }

    const std::string_view campanha = codigo.substr(0, traco);
    bool ativa = false;
    for (std::string_view c : campanhasAtivas) {
        ativa = ativa || (c == campanha);
    }
    if (!ativa) {
        return MotivoCupom::CampanhaDesconhecida;
    }

    const std::string_view texto = codigo.substr(traco + 1);
    int valor = 0;
    const char* fim = texto.data() + texto.size();
    const auto [onde, erro] = std::from_chars(texto.data(), fim, valor);
    if (texto.empty() || erro != std::errc{} || onde != fim) {
        return MotivoCupom::ValorNaoNumerico;
    }
    if (valor < descontoMinimo || valor > descontoMaximo) {
        return MotivoCupom::ValorForaDoLimite;
    }
    return Cupom(std::string(campanha), static_cast<double>(valor));
}

Cupom exigir_cupom(std::string_view codigo) {
    auto resposta = interpretar_cupom(codigo);   // a validação mora num lugar só
    if (const MotivoCupom* motivo = std::get_if<MotivoCupom>(&resposta)) {
        throw CupomRecusado(*motivo);           // a promessa não pode ser cumprida
    }
    return std::get<Cupom>(std::move(resposta));
}

}  // namespace loja
