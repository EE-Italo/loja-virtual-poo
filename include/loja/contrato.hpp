#ifndef LOJA_CONTRATO_HPP
#define LOJA_CONTRATO_HPP

// R14: o contrato do projeto. Só static_assert — se algo aqui falhar,
// o main.cpp (que inclui este cabeçalho) não compila.

#include <type_traits>
#include <vector>

#include "loja/lista.hpp"
#include "loja/painel_do_pedido.hpp"
#include "loja/pedido.hpp"
#include "loja/contador_de_instancias.hpp"
#include "loja/personalizavel.hpp"
#include "loja/produto.hpp"
#include "loja/roupa.hpp"
#include "loja/uniforme.hpp"
#include "loja/vale_presente.hpp"

// (a) R5 — a base é abstrata
static_assert(std::is_abstract_v<loja::Produto>,
              "Produto deve ser abstrata: preco() e entrega() nao tem resposta na base");

// (b) R5 — a base tem destrutor virtual
static_assert(std::has_virtual_destructor_v<loja::Produto>,
              "Produto deve ter destrutor virtual: e destruida via unique_ptr<Produto>");

// (c) R5 — a base não é copiável
static_assert(!std::is_copy_constructible_v<loja::Produto>,
              "Produto nao pode ter construtor de copia (evita fatiamento)");
static_assert(!std::is_copy_assignable_v<loja::Produto>,
              "Produto nao pode ter operator= de copia (evita fatiamento)");

// (d) R6 — a interface pura não tem dado algum: só o ponteiro da vtable
static_assert(sizeof(loja::Personalizavel) == sizeof(void*),
              "Personalizavel nao pode ter membros de dado, so a vtable");
static_assert(std::is_abstract_v<loja::Personalizavel>,
              "Personalizavel deve ser abstrata: e um contrato, nao um objeto");
static_assert(std::has_virtual_destructor_v<loja::Personalizavel>,
              "Personalizavel deve ter destrutor virtual");

// (e) R7 — as concretas não são abstratas, e são final
static_assert(!std::is_abstract_v<loja::Roupa> && std::is_final_v<loja::Roupa>,
              "Roupa deve ser concreta e final");
static_assert(!std::is_abstract_v<loja::Uniforme> && std::is_final_v<loja::Uniforme>,
              "Uniforme deve ser concreta e final");
static_assert(!std::is_abstract_v<loja::ValePresente> && std::is_final_v<loja::ValePresente>,
              "ValePresente deve ser concreta e final");

// (f) R7 — as concretas convertem para a base: a herança é pública
static_assert(std::is_convertible_v<loja::Roupa*, loja::Produto*>,
              "Roupa* deve converter para Produto* (heranca publica)");
static_assert(std::is_convertible_v<loja::Uniforme*, loja::Produto*>,
              "Uniforme* deve converter para Produto* (heranca publica)");
static_assert(std::is_convertible_v<loja::ValePresente*, loja::Produto*>,
              "ValePresente* deve converter para Produto* (heranca publica)");

// (g) R8 — a classe de herança múltipla deriva das duas
static_assert(std::is_base_of_v<loja::Produto, loja::Uniforme>,
              "Uniforme deve derivar de Produto");
static_assert(std::is_base_of_v<loja::Personalizavel, loja::Uniforme>,
              "Uniforme deve derivar de Personalizavel");
static_assert(std::is_convertible_v<loja::Uniforme*, loja::Personalizavel*>,
              "Uniforme* deve converter para Personalizavel* (heranca publica)");

// (h) R9 — o carrinho deriva do vector, mas não converte para ele
static_assert(std::is_base_of_v<std::vector<const loja::Produto*>, loja::Carrinho>,
              "Carrinho deve derivar de std::vector<const Produto*>");
static_assert(!std::is_convertible_v<loja::Carrinho*, std::vector<const loja::Produto*>*>,
              "Carrinho* NAO pode converter para vector*: a heranca e privada");
static_assert(!std::is_convertible_v<loja::Carrinho&, std::vector<const loja::Produto*>&>,
              "Carrinho& NAO pode virar vector&: ninguem de fora mexe nos itens direto");

// ---------------- Unidade III ----------------

// T4 — cada concreta conta a si mesma (CRTP com o próprio tipo)...
static_assert(std::is_base_of_v<loja::ContadorDeInstancias<loja::Roupa>, loja::Roupa>,
              "Roupa deve derivar de ContadorDeInstancias<Roupa>, com o proprio tipo");
static_assert(std::is_base_of_v<loja::ContadorDeInstancias<loja::Uniforme>, loja::Uniforme>,
              "Uniforme deve derivar de ContadorDeInstancias<Uniforme>, com o proprio tipo");
static_assert(std::is_base_of_v<loja::ContadorDeInstancias<loja::ValePresente>, loja::ValePresente>,
              "ValePresente deve derivar de ContadorDeInstancias<ValePresente>, com o proprio tipo");
// ...e nenhuma usa o contador da base, que compilaria em silêncio e mentiria
static_assert(!std::is_base_of_v<loja::ContadorDeInstancias<loja::Produto>, loja::Roupa> &&
              !std::is_base_of_v<loja::ContadorDeInstancias<loja::Produto>, loja::Uniforme> &&
              !std::is_base_of_v<loja::ContadorDeInstancias<loja::Produto>, loja::ValePresente>,
              "CRTP errado: ContadorDeInstancias<Produto> faria as concretas dividirem um contador");
// a base do CRTP não é polimórfica: não paga vtable nem destrutor virtual
static_assert(!std::is_polymorphic_v<loja::ContadorDeInstancias<loja::Roupa>>,
              "ContadorDeInstancias nao pode ter funcao virtual: ninguem o usa por ponteiro");

// ---------------- Unidade III, o segundo front-end ----------------

// C4 — o contrato que as duas telas cumprem é uma interface pura, sem estado
static_assert(std::is_abstract_v<loja::PainelDoPedido> &&
                  std::has_virtual_destructor_v<loja::PainelDoPedido>,
              "PainelDoPedido deve ser interface: abstrata e com destrutor virtual");
static_assert(sizeof(loja::PainelDoPedido) == sizeof(void*),
              "PainelDoPedido nao pode ter dado: so a vtable (heranca multipla segura com a janela)");

// um pedido em andamento é um só no caixa: não se copia
static_assert(!std::is_copy_constructible_v<loja::Pedido> && !std::is_copy_assignable_v<loja::Pedido>,
              "Pedido nao pode ser copiado: duas copias seriam dois carrinhos para um cliente");

#endif
