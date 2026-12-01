# Decisões de projeto

## 1. Por que a base é abstrata?

Porque não existe "um produto" vendido sem ser de algum tipo. A loja não consegue
dizer o preço final nem como entregar um produto genérico: a roupa desconta a
promoção e vai pela transportadora, a farda soma o bordado e sai sob encomenda, o
vale-presente cobra o valor nominal e chega por e-mail. Se `preco()` e `entrega()`
tivessem corpo padrão na base (por exemplo, "preço base, envio por transportadora"),
um tipo novo que esquecesse de sobrescrever compilaria sem erro e passaria a
mandar vale-presente pela transportadora, ou a cobrar a farda sem o bordado. Com
as funções puras, esse esquecimento vira erro de compilação.

## 2. Por que cada herança é da forma que é?

- **Pública** (`Roupa`, `Uniforme` e `ValePresente` de `Produto`): cada uma *é* um
  produto e precisa poder estar no acervo e no carrinho em qualquer lugar onde se
  espera um `Produto`.
- **Múltipla** (`Uniforme` de `Produto` e de `Personalizavel`): a farda é um produto
  e, além disso, cumpre o contrato de aceitar bordado. Esse contrato não é de todo
  produto (camiseta de pronta entrega e vale-presente não são bordados), então ele
  não pode morar na base. Como a interface não tem estado, não há dado duplicado
  nem ambiguidade.
- **Privada** (`Carrinho` de `std::vector<const Produto*>`): o carrinho usa o vector
  para guardar os itens, mas não é um vector. Reexpus só o que o cliente faz com um
  carrinho: percorrer (`begin`/`end`), contar (`size`), ver se está vazio (`empty`) e
  esvaziar (`clear`). Deixei de fora `push_back`, `insert`, `emplace`, `erase`,
  `operator[]` e `resize`, porque a única forma de um produto entrar no carrinho é
  pelo `+=`, e ninguém de fora deve poder trocar um item já escolhido por outro
  na posição `[i]` nem enfiar um ponteiro nulo.

## 3. Quem é dono de quê?

O **acervo da loja** é o dono dos produtos. Ele é um
`std::vector<std::unique_ptr<Produto>>`, e o tipo já diz isso: cada produto tem um
único dono, e quando o acervo sai de escopo cada `unique_ptr` destrói o seu produto
pelo destrutor virtual (o contador `vivos=0` prova isso). O **carrinho** não é dono
de nada. Ele guarda `const Produto*`, ponteiros que só observam, porque tirar um
item do carrinho (ou o cliente desistir da compra) não pode destruir o produto da
loja. Isso é a agregação da Unidade I. Por isso, no `main`, o carrinho é declarado
depois do acervo: ele morre primeiro e nunca aponta para um produto já destruído.
O texto do bordado, o tamanho e o e-mail do vale são membros por valor: morrem
junto com o produto que os contém.

## 4. Por que cada operador é membro ou livre?

- **`operator<<` é livre** porque o lado esquerdo é o `std::ostream`, que não é uma
  classe minha. Não tenho como acrescentar um membro a ele, então o operador tem de
  ser uma função que recebe o stream e o produto (ou o carrinho).
- **`operator+=` é membro** porque o lado esquerdo é o carrinho e é ele que muda:
  `carrinho += produto` coloca o produto *neste* carrinho. Como é da família `=`,
  devolve `Carrinho&` (o próprio `*this`), igual ao `+=` embutido, o que permite
  `(carrinho += a) += b`.
