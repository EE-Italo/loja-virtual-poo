#include <iostream>
#include <memory>
#include <utility>
#include <vector>

#include "loja/contrato.hpp"   // R14: se uma afirmação falhar, nada compila

#include "loja/lista.hpp"
#include "loja/produto.hpp"
#include "loja/roupa.hpp"
#include "loja/uniforme.hpp"
#include "loja/vale_presente.hpp"

namespace {

int totalVivos() {
    return loja::Roupa::vivos() + loja::Uniforme::vivos() + loja::ValePresente::vivos();
}

int totalCriados() {
    return loja::Roupa::criados() + loja::Uniforme::criados() + loja::ValePresente::criados();
}

void mostrarContadores(const char* momento) {
    std::cout << "  " << momento << ":"
              << " Roupa " << loja::Roupa::vivos() << '/' << loja::Roupa::criados()
              << " | Uniforme " << loja::Uniforme::vivos() << '/' << loja::Uniforme::criados()
              << " | ValePresente " << loja::ValePresente::vivos() << '/'
              << loja::ValePresente::criados()
              << " | vivos=" << totalVivos() << " criados=" << totalCriados() << '\n';
}

}  // namespace

int main() {
    {
        // ---------------------------------------------------------------
        std::cout << "=== 1. o acervo polimorfico ===\n";

        // o acervo da loja é o dono dos produtos (unique_ptr)
        std::vector<std::unique_ptr<loja::Produto>> acervo;
        acervo.push_back(std::make_unique<loja::Roupa>("Camiseta basica", 49.90, "M"));

        auto farda = std::make_unique<loja::Uniforme>("Farda escolar", 59.90);
        farda->personalizar("Escola Sol");   // ainda como Uniforme, antes de ir pro acervo
        acervo.push_back(std::move(farda));

        acervo.push_back(
            std::make_unique<loja::ValePresente>("Vale-presente", 100.00, "cliente@email.com"));
        acervo.push_back(std::make_unique<loja::Roupa>("Calca jeans", 129.90, "42", 0.10));

        // percorrido por ponteiro base, sem if de tipo e sem dynamic_cast
        double valorAcervo = 0.0;
        for (const auto& p : acervo) {
            std::cout << "  " << *p << '\n';   // operator<< -> etiqueta() -> preco()/entrega()
            valorAcervo += p->preco();
        }
        std::cout << "  valor do acervo: " << loja::formatarReais(valorAcervo) << '\n';

        // ---------------------------------------------------------------
        std::cout << "\n=== 2. os operadores ===\n";

        loja::Carrinho carrinho;   // declarado depois do acervo: morre antes dele
        (carrinho += acervo[0].get()) += acervo[1].get();   // += devolve Lista&, encadeia
        carrinho += acervo[2].get();
        std::cout << "  carrinho com " << carrinho.size() << " item(ns):\n"
                  << carrinho;   // operator<< livre da Lista
        const double frete = 20.00;
        std::cout << "    frete: " << loja::formatarReais(frete) << '\n'
                  << "    total: " << loja::formatarReais(carrinho.soma() + frete) << '\n';

        // ---------------------------------------------------------------
        std::cout << "\n=== 3. os contadores ===\n";
        mostrarContadores("dentro do escopo");
    }   // carrinho e acervo saem de escopo; unique_ptr destrói cada produto

    mostrarContadores("depois do escopo");
    std::cout << "vivos=" << totalVivos() << '\n';
    return 0;
}
