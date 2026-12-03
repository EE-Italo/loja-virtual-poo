# Loja Virtual — Trabalho Prático da Unidade II (POO · UFPB · 2026.2)

**Aluno:** Ítalo Mendonça de Souza · **Matrícula:** 20250158718

## O tema

É o mesmo tema da Unidade I: o carrinho de compras de uma loja virtual de roupas
e fardamentos. A loja tem um acervo de produtos, e cada produto tem código (gerado
por um contador estático), nome e preço base. Só que nem todos se vendem do mesmo
jeito: uma **roupa** de pronta entrega tem tamanho, pode estar com desconto e vai
pela transportadora. Um **uniforme** (farda escolar ou de empresa) pode receber
bordado, e aí custa mais e é feito sob encomenda. Um **vale-presente** é digital,
não tem frete por peça e o código chega por e-mail.

Por isso o preço final e a forma de entrega são as duas operações que cada tipo
responde à sua maneira. O cliente monta um **carrinho** que só aponta para os
produtos do acervo, porque quem é dono deles é a loja. O carrinho soma o subtotal
pelos preços polimórficos, aplica o frete e mostra o total.

## Como compilar e rodar

Precisa de CMake ≥ 3.16 e de um compilador C++17 (GCC ou Clang).

```sh
make            # configura e compila (em build/)
make roda       # compila e executa a demonstração
make verifica   # portão: compila com -Werror, roda e confere que a última linha é vivos=0
make limpa      # apaga build/
```

## As classes

| Classe | Arquivo | Papel no domínio | Forma de herança |
|---|---|---|---|
| `Produto` | `include/loja/produto.hpp` | qualquer item vendido; dona da moldura `etiqueta()` | base abstrata (R5): `preco()` e `entrega()` puras, destrutor virtual, cópia `= delete` |
| `Personalizavel` | `include/loja/personalizavel.hpp` | contrato "aceita bordado/estampa" | interface pura (R6), sem nenhum dado |
| `Roupa` | `include/loja/roupa.hpp` | peça de pronta entrega com tamanho e desconto | concreta `final`, `public Produto` (R7) + `ContadorDeInstancias<Roupa>` |
| `Uniforme` | `include/loja/uniforme.hpp` | farda que pode receber bordado (`optional`) e ser feita sob encomenda | concreta `final`, `public Produto, public Personalizavel` (R7 + R8) + `ContadorDeInstancias<Uniforme>` |
| `ValePresente` | `include/loja/vale_presente.hpp` | crédito digital entregue por e-mail | concreta `final`, `public Produto` (R7) + `ContadorDeInstancias<ValePresente>` |
| `Lista<T>` | `include/loja/lista.hpp` | o que o pedido soma: `Carrinho = Lista<const Produto*>` e `ListaDeCupons = Lista<Cupom>` | template, `private std::vector<T>` (R9, T1–T3) |
| `ContadorDeInstancias<T>` | `include/loja/contador_de_instancias.hpp` | vivos/criados de cada tipo concreto | base CRTP, não-virtual, membros especiais protegidos (T4) |
| `Cupom` | `include/loja/cupom.hpp` | desconto já validado; só nasce por `interpretar_cupom`/`exigir_cupom` | valor copiável, sem herança (E3, E4) |
| `ErroLoja` | `include/loja/erro_loja.hpp` | raiz das exceções da loja | `public std::runtime_error` (E1) |
| `CupomRecusado` | `include/loja/cupom_recusado.hpp` | falha de conteúdo: o código não serve; guarda o `MotivoCupom` | `final`, `public ErroLoja` (E1) |
| `ProdutoIndisponivel` | `include/loja/produto_indisponivel.hpp` | falha de acesso: o código não está no acervo; guarda o código | `final`, `public ErroLoja` (E1) |

O contrato `include/loja/contrato.hpp` reúne os `static_assert` do R14 e é incluído
pelo `main.cpp`.

Unidade III: o `Carrinho` virou a `Lista<T>`, os contadores viraram o CRTP, e
entraram o `Cupom` (com `MotivoCupom` e o par `interpretar_cupom`/`exigir_cupom`)
e a hierarquia de exceções. As respostas e as mensagens do compilador estão no
`DECISAO.md`, seção Unidade III.

Na Unidade II eram seis classes, e não cinco: o R10 pede três objetos de **tipos diferentes** no
acervo, e o domínio tem três tipos de produto que se vendem de formas diferentes.
O `ValePresente` é o caso que mostra por que `entrega()` não pode ter corpo
padrão na base.

## Saída de `make roda`

```
=== 1. o acervo polimorfico ===
  [100] Camiseta basica - R$ 49,90 | pronta entrega, envio por transportadora (tam. M)
  [101] Farda escolar - R$ 72,90 | sob encomenda com bordado "Escola Sol", ate 7 dias uteis
  [102] Vale-presente - R$ 100,00 | digital, codigo enviado para cliente@email.com
  [103] Calca jeans - R$ 116,91 | pronta entrega, envio por transportadora (tam. 42)
  valor do acervo: R$ 339,71

=== 2. os operadores ===
  carrinho com 3 item(ns):
    - [100] Camiseta basica - R$ 49,90 | pronta entrega, envio por transportadora (tam. M)
    - [101] Farda escolar - R$ 72,90 | sob encomenda com bordado "Escola Sol", ate 7 dias uteis
    - [102] Vale-presente - R$ 100,00 | digital, codigo enviado para cliente@email.com
    soma: R$ 222,80
    frete: R$ 20,00
    total: R$ 242,80

=== 3. os contadores ===
  dentro do escopo: Roupa 2/2 | Uniforme 1/1 | ValePresente 1/1 | vivos=4 criados=4
  depois do escopo: Roupa 0/2 | Uniforme 0/1 | ValePresente 0/1 | vivos=0 criados=4

=== 4. os templates ===
  Lista<const Produto*> (soma pelo preco() virtual):
    - [104] Camiseta polo - R$ 69,90 | pronta entrega, envio por transportadora (tam. G)
    - [105] Bermuda tactel - R$ 47,92 | pronta entrega, envio por transportadora (tam. 40)
    - [106] Jaleco - R$ 103,90 | sob encomenda com bordado "Clinica Vida", ate 7 dias uteis
    soma: R$ 221,72
  Lista<Cupom> (soma pelo valor() do cupom):
    - cupom BOASVINDAS (-R$ 10,00)
    - cupom FARDA (-R$ 15,00)
    soma: R$ 25,00
  total do pedido: R$ 221,72 - R$ 25,00 = R$ 196,72
  contadores do CRTP, um por tipo:
    Roupa:        vivos=2 criados=4
    Uniforme:     vivos=1 criados=2
    ValePresente: vivos=0 criados=1

=== 5. os erros ===
  E3 - variant<Cupom, MotivoCupom>:
    interpretar_cupom("FARDA-15"): aceito -> cupom FARDA (-R$ 15,00)
    interpretar_cupom(""): recusado -> codigo vazio
    interpretar_cupom("FARDA15"): recusado -> falta o '-' entre campanha e valor
    interpretar_cupom("NATAL-10"): recusado -> campanha desconhecida
    interpretar_cupom("FARDA-dez"): recusado -> valor do desconto nao e numero
    interpretar_cupom("FARDA-80"): recusado -> desconto fora do limite (1 a 50 reais)
  E2 - optional (bordado do uniforme):
    Farda lisa.bordado(): nullopt (farda lisa, segue sem bordado)
    Farda bordada.bordado(): "Tvestir"
  E4 - o par de promessas, com a MESMA entrada "FARDA-80":
    interpretar_cupom("FARDA-80"): recusado -> desconto fora do limite (1 a 50 reais)
    exigir_cupom("FARDA-80"): lancou CupomRecusado -> cupom recusado: desconto fora do limite (1 a 50 reais) [motivo: desconto fora do limite (1 a 50 reais)]
  E1 - a folha de acesso:
    exigir_produto(999): lancou ProdutoIndisponivel -> produto 999 indisponivel no acervo [codigo: 999]
vivos=0
```

## Uso de LLM

Unidade II: [`USO_DE_LLM.md`](USO_DE_LLM.md). Unidade III: no fim do `DECISAO.md`, como o enunciado pede.
