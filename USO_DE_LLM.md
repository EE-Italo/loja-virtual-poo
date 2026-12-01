# Registro de uso de LLM

**Ferramenta:** Claude (Anthropic), modelo Claude Opus 5.5, pelo app Claude.
**Data:** 26/11/2026.

## Como foi usado

Entreguei ao modelo o código da Unidade I (o carrinho da loja virtual) e o
enunciado da Unidade II e pedi que ele montasse o projeto atendendo aos
quatorze requisitos. O modelo:

- propôs a hierarquia (`Produto`, `Personalizavel`, `Roupa`, `Uniforme`,
  `ValePresente`, `Carrinho`) a partir do domínio da Unidade I;
- escreveu o código, o `CMakeLists.txt`, o `Makefile`, o `contrato.hpp`, o
  `README.md` e um rascunho do `DECISAO.md`;
- compilou e testou com GCC 13 e Clang sob o portão de avisos com `-Werror`.

Os commits feitos com ajuda do modelo levam a linha `Co-Authored-By: Claude`.

## O que eu revisei

Antes da entrega, revisei e entendi cada arquivo, em especial as respostas do
`DECISAO.md` e as afirmações do `contrato.hpp`, e confirmei que `make verifica`
passa na minha máquina.
