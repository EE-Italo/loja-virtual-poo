#include <iostream>
#include <memory>
#include <string_view>
#include <utility>
#include <variant>

#include "loja/contrato.hpp"   // R14: se uma afirmação falhar, nada compila

#include "loja/acervo.hpp"
#include "loja/cupom.hpp"
#include "loja/cupom_recusado.hpp"
#include "loja/lista.hpp"
#include "loja/pedido.hpp"
#include "loja/produto.hpp"
#include "loja/produto_indisponivel.hpp"
#include "loja/roupa.hpp"
#include "loja/uniforme.hpp"
#include "loja/vale_presente.hpp"

#include "painel_terminal.hpp"
#include "saida.hpp"   // operator<< do terminal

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

// visitante do variant de E3: uma sobrecarga por alternativa, nenhuma esquecida
struct MostrarResposta {
    void operator()(const loja::Cupom& c) const { std::cout << "aceito -> " << c << '\n'; }
    void operator()(loja::MotivoCupom m) const {
        std::cout << "recusado -> " << loja::descrever(m) << '\n';
    }
};

void mostrarInterpretacao(std::string_view codigo) {
    std::cout << "    interpretar_cupom(\"" << codigo << "\"): ";
    std::visit(MostrarResposta{}, loja::interpretar_cupom(codigo));
}

}  // namespace

int main() {
    {
        // ---------------------------------------------------------------
        std::cout << "=== 1. o acervo polimorfico ===\n";

        // o acervo da loja é o dono dos produtos (unique_ptr)
        loja::Acervo acervo;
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

    {
        // ---------------------------------------------------------------
        std::cout << "\n=== 4. os templates ===\n";

        loja::Roupa camiseta("Camiseta polo", 69.90, "G");
        loja::Roupa bermuda("Bermuda tactel", 59.90, "40", 0.20);
        loja::Uniforme jaleco("Jaleco", 89.90);
        jaleco.personalizar("Clinica Vida");

        // Lista<const Produto*> e Lista<Cupom>: dois tipos sem parentesco nenhum
        loja::Carrinho carrinho;            // = Lista<const Produto*>
        carrinho += &camiseta;
        carrinho += &bermuda;
        carrinho += &jaleco;

        loja::ListaDeCupons cupons;         // = Lista<Cupom>
        cupons += loja::exigir_cupom("BOASVINDAS-10");   // cupom só nasce validado
        cupons += loja::exigir_cupom("FARDA-15");

        std::cout << "  Lista<const Produto*> (soma pelo preco() virtual):\n" << carrinho;
        std::cout << "  Lista<Cupom> (soma pelo valor() do cupom):\n" << cupons;
        std::cout << "  total do pedido: " << loja::formatarReais(carrinho.soma()) << " - "
                  << loja::formatarReais(cupons.soma()) << " = "
                  << loja::formatarReais(carrinho.soma() - cupons.soma()) << '\n';

        std::cout << "  contadores do CRTP, um por tipo:\n"
                  << "    Roupa:        vivos=" << loja::Roupa::vivos()
                  << " criados=" << loja::Roupa::criados() << '\n'
                  << "    Uniforme:     vivos=" << loja::Uniforme::vivos()
                  << " criados=" << loja::Uniforme::criados() << '\n'
                  << "    ValePresente: vivos=" << loja::ValePresente::vivos()
                  << " criados=" << loja::ValePresente::criados() << '\n';
    }

    {
        // ---------------------------------------------------------------
        std::cout << "\n=== 5. os erros ===\n";

        std::cout << "  E3 - variant<Cupom, MotivoCupom>:\n";
        mostrarInterpretacao("FARDA-15");     // boa
        mostrarInterpretacao("");             // recusas, cada uma por um motivo
        mostrarInterpretacao("FARDA15");
        mostrarInterpretacao("NATAL-10");
        mostrarInterpretacao("FARDA-dez");
        mostrarInterpretacao("FARDA-80");

        std::cout << "  E2 - optional (bordado do uniforme):\n";
        loja::Uniforme lisa("Farda lisa", 54.90);
        loja::Uniforme bordada("Farda bordada", 54.90);
        bordada.personalizar("Tvestir");
        for (const loja::Uniforme* u : {&lisa, &bordada}) {
            std::cout << "    " << u->nome() << ".bordado(): ";
            if (const auto& texto = u->bordado()) {
                std::cout << '"' << *texto << "\"\n";
            } else {
                std::cout << "nullopt (farda lisa, segue sem bordado)\n";
            }
        }

        std::cout << "  E4 - o par de promessas, com a MESMA entrada \"FARDA-80\":\n";
        constexpr std::string_view entradaRuim = "FARDA-80";
        mostrarInterpretacao(entradaRuim);    // responde que nao serve
        try {
            const loja::Cupom c = loja::exigir_cupom(entradaRuim);
            std::cout << "    exigir_cupom: " << c << '\n';
        } catch (const loja::CupomRecusado& e) {   // nao pode devolver: lanca
            std::cout << "    exigir_cupom(\"" << entradaRuim << "\"): lancou CupomRecusado -> "
                      << e.what() << " [motivo: " << loja::descrever(e.motivo()) << "]\n";
        }

        std::cout << "  E1 - a folha de acesso:\n";
        loja::Acervo acervo;
        acervo.push_back(std::make_unique<loja::ValePresente>("Vale-presente", 50.00, "a@b.com"));
        try {
            const loja::Produto& p = loja::exigir_produto(acervo, 999);
            std::cout << "    achou " << p << '\n';
        } catch (const loja::ProdutoIndisponivel& e) {
            std::cout << "    exigir_produto(999): lancou ProdutoIndisponivel -> " << e.what()
                      << " [codigo: " << e.codigo() << "]\n";
        }
    }

    {
        // ---------------------------------------------------------------
        std::cout << "\n=== 6. o pedido (o mesmo nucleo que a janela Qt usa) ===\n";

        loja::Acervo acervo;
        acervo.push_back(std::make_unique<loja::Roupa>("Camiseta basica", 49.90, "M"));
        acervo.push_back(std::make_unique<loja::Uniforme>("Farda escolar", 59.90));
        const int camiseta = acervo[0]->codigo();
        const int farda = acervo[1]->codigo();

        loja::Pedido pedido(acervo, 20.00);
        PainelTerminal painel;          // declarado depois do pedido: morre antes dele
        pedido.observar(&painel);

        std::cout << "  adicionarProduto(" << camiseta << ") e (" << farda << "):\n";
        pedido.adicionarProduto(camiseta);
        pedido.adicionarProduto(farda);

        std::cout << "  adicionarProduto(999):\n";
        try {
            pedido.adicionarProduto(999);
        } catch (const loja::ProdutoIndisponivel& e) {
            std::cout << "    lancou ProdutoIndisponivel -> " << e.what() << " [codigo: " << e.codigo()
                      << "]\n";
        }

        for (std::string_view codigo : {"FARDA-15", "FARDA-10", "BOASVINDAS10"}) {
            std::cout << "  aplicarCupom(\"" << codigo << "\"):\n";
            pedido.aplicarCupom(codigo);
        }
        pedido.observar(nullptr);
    }

    std::cout << "vivos=" << totalVivos() << '\n';
    return 0;
}
