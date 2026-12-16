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

---

# Unidade III

## 5. Por que a sua classe virou um template?

Porque o pedido soma duas coisas: os produtos do carrinho e os cupons de
desconto. Na Unidade II o `Carrinho` só sabia guardar `const Produto*`. Para os
cupons eu teria escrito uma segunda classe `ListaDeCupons` igual, com os mesmos
`using` da herança privada, o mesmo `+=`, o mesmo `operator<<` e a mesma soma,
trocando só `item->preco()` por `item.valor()`. Uma lista de brindes ou de
vales seria a terceira cópia. Agora existe uma `Lista<T>`, e `Carrinho` e
`ListaDeCupons` são apelidos dela. Pelo mesmo motivo o contador de instâncias,
que estava escrito à mão três vezes (`Roupa`, `Uniforme` e `ValePresente`),
virou o CRTP `ContadorDeInstancias<T>`.

## 6. Qual a razão de domínio de cada restrição?

- **Ponteiro só para `Produto`**: a lista por ponteiro é o carrinho, e o
  carrinho aponta para itens do acervo. Uma `Lista<const std::string*>`
  compilaria até a hora de somar e quebraria lá dentro, porque uma string não
  tem preço.
- **Ponteiro só para `const`**: com `Lista<Produto*>` o carrinho de um cliente
  poderia chamar `personalizar()` na farda do acervo e mudar o bordado e o
  preço que todos os outros clientes veem. Quem está comprando só observa a
  loja.
- **Por valor, só tipos copiáveis**: cupom é valor, e copiar um cupom não muda
  nada. Uma `Lista<Roupa>` copiaria a peça, o que seria vender a mesma camiseta
  duas vezes. A frase do `static_assert` diz isso antes que o erro venha de
  dentro do `std::vector`.

## 7. Por que cada operação de erro tem a forma que tem?

- **`optional`, em `Uniforme::bordado()`**: farda sem bordado é uma farda lisa,
  não um defeito. Quem pergunta segue de qualquer jeito: sem bordado, a entrega
  é imediata e não há custo de personalização. Não precisa de motivo nenhum.
- **`variant<Cupom, MotivoCupom>`, em `interpretar_cupom`**: o cliente digitou
  um código e a tela de checkout precisa escolher o que dizer a ele. "Falta o
  traço" pede para redigitar, "campanha desconhecida" pede outro cupom, "fora do
  limite" explica o teto. Sem o motivo, a tela não sabe qual caminho seguir.
- **Exceção, em `exigir_cupom` e `exigir_produto`**: quem chama prometeu
  continuar com um cupom ou um produto na mão, por exemplo ao fechar um pedido
  já revisado. Se não há o que devolver, não há caminho local a escolher: a
  pilha desenrola até quem cancela o fechamento. `CupomRecusado` é falha de
  conteúdo (o código existe e não serve) e `ProdutoIndisponivel` é falha de
  acesso (o código pedido não está no acervo). A mesma entrada `FARDA-80` dá
  "recusado" numa função e exceção na outra, porque as duas assinaturas
  prometem coisas diferentes.

## 8. Por que a base do CRTP não é virtual, e por que o construtor é protegido?

Porque `ContadorDeInstancias<Roupa>` não é um tipo de produto nem uma
interface. Ninguém guarda um ponteiro para ele nem o destrói por esse ponteiro.
Ele é só a contabilidade de uma classe. Um destrutor virtual colocaria um
ponteiro de vtable em cada roupa, uniforme e vale, por um uso que nunca
acontece. O construtor é protegido porque um contador sozinho não conta
ninguém, e o destrutor protegido impede o `delete` pela base, que sem destrutor
virtual seria comportamento indefinido. A proteção é o que torna seguro não ser
virtual. O `contrato.hpp` também barra o erro silencioso de escrever
`ContadorDeInstancias<Produto>` nas concretas.

## O que o compilador disse

Mensagens copiadas do terminal (GCC 13.3, `cmake --build build`). Cada quebra
foi feita, compilada e desfeita. Nenhuma está no código da tag v2.0. Os caminhos
foram encurtados para relativos ao projeto.

### Quebra 1: instanciar `Lista` com um T proibido

Acrescentei `loja::Lista<loja::Produto*> errada;` no `main`. Disparou o segundo
`static_assert`, o do **ponteiro para const**:

```
In file included from include/loja/contrato.hpp:10,
                 from src/main.cpp:7:
include/loja/lista.hpp: In instantiation of 'class loja::Lista<loja::Produto*>':
src/main.cpp:111:37:   required from here
include/loja/lista.hpp:26:41: error: static assertion failed: Lista<T*>: o ponteiro tem de ser para const -- a lista so observa o acervo; quem esta comprando nao pode mudar o preco nem o bordado de um produto da loja
   26 |     static_assert(!std::is_pointer_v<T> || std::is_const_v<std::remove_pointer_t<T>>,
      |                   ~~~~~~~~~~~~~~~~~~~~~~^~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
include/loja/lista.hpp:26:41: note: '((!(bool)std::is_pointer_v<loja::Produto*>) || ((bool)std::is_const_v<loja::Produto>))' evaluates to false
```

### Quebra 2: trocar `if constexpr` por `if` comum

Troquei os dois `if constexpr` de `lista.hpp`, em `soma()` e no `operator<<`.
Foram três erros. Para `T = const Produto*`, deixou de valer o ramo de valor
(`item.valor()`). Para `T = Cupom`, deixaram de valer os ramos de ponteiro
(`item->preco()` e `*item`):

```
In file included from include/loja/contrato.hpp:10,
                 from src/main.cpp:7:
include/loja/lista.hpp: In instantiation of 'double loja::Lista<T>::soma() const [with T = const loja::Produto*]':
src/main.cpp:88:72:   required from here
include/loja/lista.hpp:57:31: error: request for member 'valor' in 'item', which is of pointer type 'const loja::Produto* const' (maybe you meant to use '->' ?)
   57 |                 total += item.valor();    // cupom: valor do desconto
      |                          ~~~~~^~~~~
include/loja/lista.hpp: In instantiation of 'std::ostream& loja::operator<<(std::ostream&, const Lista<T>&) [with T = Cupom; std::ostream = std::basic_ostream<char>]':
src/main.cpp:116:74:   required from here
include/loja/lista.hpp:73:19: error: no match for 'operator*' (operand type is 'const loja::Cupom')
   73 |             os << *item;
      |                   ^~~~~
include/loja/lista.hpp: In instantiation of 'double loja::Lista<T>::soma() const [with T = loja::Cupom]':
src/main.cpp:118:53:   required from here
include/loja/lista.hpp:55:26: error: base operand of '->' has non-pointer type 'const loja::Cupom'
   55 |                 total += item->preco();   // produto: preço polimórfico (virtual)
      |                          ^~~~
```

Só três erros, e não quatro: no `operator<<` com `T = const Produto*`, o ramo
`os << item` compila, porque imprimir um ponteiro é legal (sairia o endereço).
Com `if` comum ele nunca executaria, mas é um lembrete de que compilar não é
estar certo.

### Quebra 3: um motivo novo sem tratamento no `switch`

Acrescentei `CampanhaEncerrada` ao `enum class MotivoCupom` e não o tratei em
`descrever`:

```
src/motivo_cupom.cpp: In function 'std::string_view loja::descrever(MotivoCupom)':
src/motivo_cupom.cpp:8:12: error: enumeration value 'CampanhaEncerrada' not handled in switch [-Werror=switch]
    8 |     switch (motivo) {
      |            ^
cc1plus: all warnings being treated as errors
```

## Uso de assistente de IA na Unidade III

**Assistente:** Claude (Anthropic), modelo Claude Opus 5.5, pelo app Claude.

**Para quê:** a partir deste enunciado e do repositório da Unidade II, propôs
onde cada requisito cabe no domínio, escreveu o código, executou as três
quebras e redigiu um rascunho destas respostas, que eu revisei.

**O que conferi das armadilhas que o enunciado aponta:** não há `concepts`
(o projeto continua em C++17). A definição da `Lista<T>` está inteira no
cabeçalho, sem `.cpp`. O `std::visit` do `main` usa um visitante com uma
sobrecarga para cada alternativa do `variant` (`Cupom` e `MotivoCupom`).

**O que ele errou:**
- Deixou o construtor de `Cupom` público. Com isso dava para criar
  `Cupom("NATAL", 999)` sem passar por `interpretar_cupom`, e a seção 4 do
  `main` fazia exatamente isso. Corrigido: o construtor ficou privado, com
  `interpretar_cupom` como `friend`, e o `main` passou a criar os cupons por
  `exigir_cupom`.
- Ao trocar os contadores manuais pelo CRTP com um script, deixou linhas em
  branco soltas e as bases do `Uniforme` desalinhadas. Era só forma, e foi
  corrigido antes do commit.

---

# Unidade III — o segundo front-end

## 9. O que mudou de lugar no seu código para que a GUI fosse possível?

Mudaram de lugar três coisas que estavam no núcleo ou no `main` do terminal
sem serem do terminal:

- **A conta do pedido.** O frete fixo de R$ 20, o total, o desconto e a regra
  de um cupom por campanha estavam espalhados pelas seções 2 e 4 do `main`.
  Agora são da classe `Pedido`, no núcleo. Se continuassem no `main`, a janela
  teria de copiá-las.
- **Os `operator<<` de `Produto`, `Cupom` e `Lista<T>`.** Eles moravam na
  biblioteca e passaram para `src/terminal/saida.hpp`. Imprimir em `ostream` é
  apresentação: a janela mostra os mesmos objetos sem stream nenhum. O núcleo
  ficou só com o texto do domínio (`etiqueta()`, `formatarReais`, `descrever`),
  que os dois front-ends usam, e o `formatarReais` deixou de usar
  `ostringstream`.
- **O "mostrar o que mudou".** Virou o contrato `PainelDoPedido`: o `Pedido`
  avisa, e cada front-end decide como mostrar.

Também mudaram de pasta os arquivos: o núcleo foi para `include/loja` e
`src/loja`, e o terminal para `src/terminal`. A saída do terminal depois da
mudança ficou idêntica, byte a byte, à da v2.0.

## 10. Como se liga e desliga a GUI, e o que acontece com o find_package quando ela está desligada?

A opção é `LOJA_GUI`, ligada por padrão.

| Configuração | Pelo Makefile | Pelo CMake |
|---|---|---|
| com GUI (2 executáveis) | `make` | `cmake -S . -B build -DLOJA_GUI=ON && cmake --build build` |
| sem GUI (sem Qt) | `make sem-gui` (ou `make GUI=OFF verifica`) | `cmake -S . -B build -DLOJA_GUI=OFF && cmake --build build` |

O `find_package(Qt6 ...)`, o `AUTOMOC` e o alvo `loja_gui` estão todos dentro do
`if(LOJA_GUI)`. Desligada a opção, a linha do `find_package` nunca executa, e o
configure imprime `LOJA_GUI=OFF: o Qt nao e procurado`. Testei isso escondendo
o diretório CMake do Qt6 da máquina: `make` com a GUI falhou ("Could not find
Qt6"), e `make sem-gui` construiu `loja` e `loja_terminal` com `vivos=0`. O
`build/CMakeCache.txt` dessa configuração tem zero ocorrências de "Qt6".

## 11. O Qt cria widgets com new e você não escreve delete. Isso contradiz o que você aprendeu sobre posse?

Não contradiz. São duas disciplinas de posse, cada uma do seu lado da
fronteira.

- **No núcleo:** o `Acervo` (`vector<unique_ptr<Produto>>`) é dono dos
  produtos. O `Pedido` é dono das suas duas listas: o carrinho guarda
  `const Produto*` só observando, e os cupons ficam por valor. O `Pedido` não
  é dono do acervo (guarda uma referência) nem do painel (guarda um ponteiro
  observador).
- **Na GUI:** a `JanelaCaixa` mora na pilha do `main` da GUI, sem pai. Ela é
  dona, pela árvore de objetos, de todo widget e layout criado com `this` como
  pai. Cada `QListWidget` é dona dos seus `QListWidgetItem`. O `new` sem
  `delete` é entregar a posse ao pai, como o `make_unique` é entregar a posse
  ao `unique_ptr`.
- **A fronteira:** a janela guarda um `loja::Pedido&` e não é dona de nada do
  domínio. A função que põe um item na lista (`etiqueta()` mais `paraQString`)
  copia o texto, nunca o objeto, e não transfere posse nenhuma. A ordem de
  declaração no `main` da GUI (acervo, pedido, janela) faz a janela morrer
  primeiro, e o destrutor dela desliga o aviso (`pedido_.observar(nullptr)`).

## 12. O Qt proíbe duas bases QObject em vez de resolvê-las com herança virtual. Por quê?

Porque um `QObject` é uma identidade, e um objeto da interface tem de ter uma
só. Um `QObject` carrega nome, **um** pai, a lista de filhos e as conexões. Na
quebra 3, a `EtiquetaDupla` seria dois nós na árvore de objetos. Ela poderia
estar pendurada em dois pais, e cada um a destruiria quando morresse: um
`delete` duplo. Um `connect` em "esta etiqueta" ficaria pendurado num dos dois
subobjetos, e o sinal emitido pelo outro não chegaria a ninguém. "Quem é o pai
desta etiqueta" deixaria de ter resposta. A herança virtual juntaria a memória
num subobjeto só, mas o problema não é de memória: é que a árvore do Qt exige
que cada nó tenha exatamente um lugar. O compilador mostrou isso além do
diamante: `QLabel` já é um `QWidget`, então até a base `QWidget` ficou
duplicada ("direct base 'QWidget' inaccessible ... due to ambiguity"). A
`JanelaCaixa` escapa disso porque a segunda base, `PainelDoPedido`, não tem
estado nem identidade (o `contrato.hpp` confere `sizeof == sizeof(void*)`).

## O que o compilador disse (Qt)

Ambiente: Windows, MSYS2 UCRT64, GCC 16.2.0, Qt 6.12.1 e CMake com Ninja,
com `cmake --build build` num build limpo. Cada quebra foi feita, construída
e desfeita, e nenhuma está na tag v3.0. Os caminhos foram encurtados para
relativos ao projeto.

### Quebra 1: AUTOMOC desligado

Troquei `AUTOMOC ON` por `AUTOMOC OFF` no `CMakeLists.txt`. A compilação passou
e o erro veio na **ligação** (`ld`): o `Q_OBJECT` declara os membros da vtable
da `JanelaCaixa` que só o moc escreveria.

```
FAILED: [code=1] loja_gui.exe
C:/msys64/ucrt64/bin/../lib/gcc/x86_64-w64-mingw32/16.2.0/../../../../x86_64-w64-mingw32/bin/ld.exe: CMakeFiles/loja_gui.dir/src/gui/janela_caixa.cpp.obj:janela_caixa.cpp:(.rdata$.refptr._ZTV11JanelaCaixa[.refptr._ZTV11JanelaCaixa]+0x0): undefined reference to `vtable for JanelaCaixa'
collect2.exe: error: ld returned 1 exit status
ninja: build stopped: subcommand failed.
```

### Quebra 2: a interface antes de QWidget

Troquei a ordem para `class JanelaCaixa final : public loja::PainelDoPedido, public QWidget`.
Foram 5 erros, todos no `moc_janela_caixa.cpp` gerado. O primeiro cita a minha
interface:

```
FAILED: [code=1] CMakeFiles/loja_gui.dir/loja_gui_autogen/mocs_compilation.cpp.obj
In file included from build/loja_gui_autogen/mocs_compilation.cpp:2:
build/loja_gui_autogen/MXUWEOXILK/moc_janela_caixa.cpp:54:56: error: 'staticMetaObject' is not a member of 'loja::PainelDoPedido'
   54 |     QMetaObject::SuperData::link<loja::PainelDoPedido::staticMetaObject>(),
      |                                                        ^~~~~~~~~~~~~~~~
build/loja_gui_autogen/MXUWEOXILK/moc_janela_caixa.cpp:54:73: error: no matching function for call to 'QMetaObject::SuperData::link<<expression error> >()'
   54 |     QMetaObject::SuperData::link<loja::PainelDoPedido::staticMetaObject>(),
      |     ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~^~
  • there is 1 candidate
In file included from C:/msys64/ucrt64/include/qt6/QtGui/qwindowdefs.h:9,
                 from C:/msys64/ucrt64/include/qt6/QtWidgets/qwidget.h:9,
                 from C:/msys64/ucrt64/include/qt6/QtWidgets/QWidget:1,
                 from src/gui/janela_caixa.hpp:5,
                 from build/loja_gui_autogen/MXUWEOXILK/moc_janela_caixa.cpp:9:
    • candidate 1: 'template<const QMetaObject& MO> static constexpr QMetaObject::SuperData QMetaObject::SuperData::link()'
      C:/msys64/ucrt64/include/qt6/QtCore/qobjectdefs.h:603:69:
        603 |         template <const QMetaObject &MO> static constexpr SuperData link()
            |                                                                     ^~~~
      • template argument deduction/substitution failed:
        • error: template argument 1 is invalid
          build/loja_gui_autogen/MXUWEOXILK/moc_janela_caixa.cpp:54:73:
             54 |     QMetaObject::SuperData::link<loja::PainelDoPedido::staticMetaObject>(),
                |     ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~^~
build/loja_gui_autogen/MXUWEOXILK/moc_janela_caixa.cpp: In member function 'virtual void* JanelaCaixa::qt_metacast(const char*)':
build/loja_gui_autogen/MXUWEOXILK/moc_janela_caixa.cpp:84:34: error: 'qt_metacast' is not a member of 'loja::PainelDoPedido'
   84 |     return loja::PainelDoPedido::qt_metacast(_clname);
      |                                  ^~~~~~~~~~~
build/loja_gui_autogen/MXUWEOXILK/moc_janela_caixa.cpp: In member function 'virtual int JanelaCaixa::qt_metacall(QMetaObject::Call, int, void**)':
build/loja_gui_autogen/MXUWEOXILK/moc_janela_caixa.cpp:89:33: error: 'qt_metacall' is not a member of 'loja::PainelDoPedido'
   89 |     _id = loja::PainelDoPedido::qt_metacall(_c, _id, _a);
      |                                 ^~~~~~~~~~~
ninja: build stopped: subcommand failed.
```

### Quebra 3: uma classe com duas bases do Qt

Criei `src/gui/etiqueta_dupla.hpp` com `class EtiquetaDupla : public QWidget, public QLabel { Q_OBJECT };`
e o listei no alvo. São duas mensagens de fontes diferentes:

- **O moc** (`AutoMoc: ... warning`) recusa o modelo: "inherits from two QObject subclasses".
- **O compilador**, ao compilar o código que o moc gerou, recusa o C++:
  `'QObject' is an ambiguous base`, além do `QWidget` inacessível por
  ambiguidade.

```
AutoMoc: src/gui/etiqueta_dupla.hpp:7:1: warning: Class EtiquetaDupla inherits from two QObject subclasses QWidget and QLabel. This is not supported!
FAILED: [code=1] CMakeFiles/loja_gui.dir/loja_gui_autogen/mocs_compilation.cpp.obj
In file included from build/loja_gui_autogen/MXUWEOXILK/moc_etiqueta_dupla.cpp:9,
                 from build/loja_gui_autogen/mocs_compilation.cpp:2:
src/gui/etiqueta_dupla.hpp:5:7: error: direct base 'QWidget' inaccessible in 'EtiquetaDupla' due to ambiguity [-Werror=inaccessible-base]
    5 | class EtiquetaDupla : public QWidget, public QLabel {
      |       ^~~~~~~~~~~~~
build/loja_gui_autogen/MXUWEOXILK/moc_etiqueta_dupla.cpp: In static member function 'static void EtiquetaDupla::qt_static_metacall(QObject*, QMetaObject::Call, int, void**)':
build/loja_gui_autogen/MXUWEOXILK/moc_etiqueta_dupla.cpp:66:47: error: 'QObject' is an ambiguous base of 'EtiquetaDupla'
   66 |     auto *_t = static_cast<EtiquetaDupla *>(_o);
      |                                               ^
build/loja_gui_autogen/MXUWEOXILK/moc_etiqueta_dupla.cpp: In member function 'virtual const QMetaObject* EtiquetaDupla::metaObject() const':
build/loja_gui_autogen/MXUWEOXILK/moc_etiqueta_dupla.cpp:75:21: error: 'QObject' is an ambiguous base of 'EtiquetaDupla'
   75 |     return QObject::d_ptr->metaObject ? QObject::d_ptr->dynamicMetaObject() : &staticMetaObject;
      |                     ^~~~~
build/loja_gui_autogen/MXUWEOXILK/moc_etiqueta_dupla.cpp:75:50: error: 'QObject' is an ambiguous base of 'EtiquetaDupla'
   75 |     return QObject::d_ptr->metaObject ? QObject::d_ptr->dynamicMetaObject() : &staticMetaObject;
      |                                                  ^~~~~
build/loja_gui_autogen/MXUWEOXILK/moc_etiqueta_dupla.cpp: In member function 'virtual void* EtiquetaDupla::qt_metacast(const char*)':
build/loja_gui_autogen/MXUWEOXILK/moc_etiqueta_dupla.cpp:85:32: error: 'QWidget' is an ambiguous base of 'EtiquetaDupla'
   85 |     return QWidget::qt_metacast(_clname);
      |            ~~~~~~~~~~~~~~~~~~~~^~~~~~~~~
build/loja_gui_autogen/MXUWEOXILK/moc_etiqueta_dupla.cpp: In member function 'virtual int EtiquetaDupla::qt_metacall(QMetaObject::Call, int, void**)':
build/loja_gui_autogen/MXUWEOXILK/moc_etiqueta_dupla.cpp:90:31: error: 'QWidget' is an ambiguous base of 'EtiquetaDupla'
   90 |     _id = QWidget::qt_metacall(_c, _id, _a);
      |           ~~~~~~~~~~~~~~~~~~~~^~~~~~~~~~~~~
cc1plus.exe: all warnings being treated as errors
ninja: build stopped: subcommand failed.
```

## Uso de assistente de IA no segundo front-end

**Assistente:** Claude (Anthropic), modelo Claude Opus 5.5, pelo app Claude.

**Para quê:** separar o núcleo do terminal, escrever o `Pedido`, o
`PainelDoPedido` e a `JanelaCaixa`, montar o bloco condicional do CMake
e redigir um rascunho das respostas 9 a 12, que eu revisei. As três
quebras eu executei no meu PC, e as mensagens da seção "O que o
compilador disse (Qt)" são as do meu terminal.

**Conferido contra os três erros que o enunciado aponta:**
- Não há `SIGNAL()`/`SLOT()`: os seis `connect` usam ponteiro-para-membro.
- O `AUTOMOC` está ligado no alvo, dentro do `if(LOJA_GUI)`.
- Não há `QString` no núcleo: `make nucleo` roda `grep -rn "Q"` em
  `include/loja` e `src/loja` e não acha nada.

**O que ele errou:** vazou o Qt para o núcleo em texto, que é a variante
silenciosa do terceiro erro. A mensagem de um `static_assert` do
`contrato.hpp` dizia "segura com QWidget", e dois comentários do núcleo
começavam com "Quem". Nada disso quebrava a compilação, mas um grep por `Q`
no núcleo acusaria tudo. Foi o próprio alvo `make nucleo` que pegou a
mensagem do contrato. As três ocorrências foram reescritas.
