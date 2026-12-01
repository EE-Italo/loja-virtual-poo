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
| `Roupa` | `include/loja/roupa.hpp` | peça de pronta entrega com tamanho e desconto | concreta `final`, `public Produto` (R7) |
| `Uniforme` | `include/loja/uniforme.hpp` | farda que recebe bordado e é feita sob encomenda | concreta `final`, `public Produto, public Personalizavel` (R7 + R8) |
| `ValePresente` | `include/loja/vale_presente.hpp` | crédito digital entregue por e-mail | concreta `final`, `public Produto` (R7) |
| `Carrinho` | `include/loja/carrinho.hpp` | itens escolhidos pelo cliente, com frete | `private std::vector<const Produto*>` (R9) |

O contrato `include/loja/contrato.hpp` reúne os `static_assert` do R14 e é incluído
pelo `main.cpp`.

São seis classes, e não cinco: o R10 pede três objetos de **tipos diferentes** no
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
  subtotal: R$ 222,80
  frete:    R$ 20,00
  total:    R$ 242,80

=== 3. os contadores ===
  dentro do escopo: Roupa 2/2 | Uniforme 1/1 | ValePresente 1/1 | vivos=4 criados=4
  depois do escopo: Roupa 0/2 | Uniforme 0/1 | ValePresente 0/1 | vivos=0 criados=4
vivos=0
```

## Uso de LLM

Está registrado em [`USO_DE_LLM.md`](USO_DE_LLM.md).
