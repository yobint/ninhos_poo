## Unidade III — o segundo front-end

### 9. O que mudou de lugar no seu código para que a GUI fosse possível?

O projeto inteiro foi construído nesta entrega final — não havia código de
domínio separado de entregas anteriores. Por isso a separação não foi
obtida movendo código: foi projetada desde o início. `NestRegistry` e
`Nest` já nasceram sem Qt — guardam `std::string`, não `QString` — e
`toString(RefusalReason)` mora em `core/RefusalReason.h` porque tanto o
terminal quanto a janela precisam dela. A interface `NestPresenter`
(`core/NestPresenter.h`) foi adicionada para dar à janela uma base de
domínio ao lado de `QWidget`, exigência do C4. O terminal também a
implementa — há uma `TerminalPresenter` em `terminal/main_terminal.cpp`
que imprime a linha em vez de mostrar em `QLabel`. A conversão para
`QString` acontece exclusivamente dentro de `NestWindow.cpp`, na fronteira.

### 10. Como se liga e desliga a GUI, e o que acontece com o find_package quando ela está desligada?

A opção é `BUILD_GUI`, declarada com `option(BUILD_GUI ... ON)` no
`CMakeLists.txt`. Desligada:

```
cmake -B build-off -DBUILD_GUI=OFF
cmake --build build-off
```

Nesse modo o `if(BUILD_GUI)` não é executado, então `find_package(Qt6 ...)`
não é chamado, `CMAKE_AUTOMOC` não é ligado, e `core` + `terminal` compilam
sem Qt instalado. Ligada:

```
cmake -B build-on -DBUILD_GUI=ON
cmake --build build-on
```

produz `terminal` e `gui`.

### 11. O Qt cria widgets com new e você não escreve delete. Isso contradiz o que você aprendeu sobre posse?

Não contradiz. O Qt tem uma disciplina de posse própria: a árvore de objetos.
Quando um widget recebe um pai, o pai passa a ser dono dele e o destrói junto
consigo. No meu projeto a fronteira é esta: o `NestRegistry` é dono dos
objetos `Nest` (via `Repository<Nest>`, que guarda valores); a `NestWindow`
é dona dos widgets (via `new QLineEdit(this)` etc.). A janela não recebe
posse de nenhum `Nest` — ela só lê `summary()` e copia o texto para o
`QListWidget`. As duas disciplinas não se misturam.

### 12. O Qt proíbe duas bases QObject em vez de resolvê-las com herança virtual. Por quê?

Porque um `QObject` carrega identidade: nome, pai, lista de filhos e conexões.
Se uma classe derivasse de dois `QObject` e a herança virtual fundisse as duas
bases, o objeto teria **um** `QObject` compartilhado, mas as duas classes base
esperariam cada uma ser "o" QObject daquele objeto — pai, nome e conexões
entrariam em conflito sobre quem manda em quê. O Qt escolhe proibir o caso
porque "este botão" precisa ter uma única identidade de objeto, não duas
parcialmente fundidas.

## Sobre o uso de assistente de IA

Usei Claude (Anthropic) durante toda a entrega. Pedi a estrutura inicial do
projeto (núcleo, terminal, GUI), a implementação dos front-ends sobre o
mesmo núcleo, e ajuda para interpretar as mensagens do compilador e do moc
nas três quebras do Bloco D.

O que ele errou:

- Na primeira versão de `NestRegistry::registerNest`, a função pré-checava
  `eggs < 0` antes de chamar o construtor de `Nest`. Resultado: o
  `InvalidNestException` lançado pelo construtor nunca era capturado em
  `NestWindow::onAddClicked` — o `catch` era código morto e o requisito C3
  não se demonstrava. Corrigi removendo a pré-checagem.
- A primeira versão de `RefusalReason` tinha só `EmptyLocation`, insuficiente
  para o C2 ("cada motivo do seu enum class produz um texto diferente").
  Adicionei `DuplicateLocation`.
- `Nest.cpp` usava `std::move` sem incluir `<utility>`.
- `NestPresenter::present` retornava `std::string` sem que ninguém usasse o
  retorno; simplifiquei para `void`.

## O que o compilador disse

### Quebra 1 — AUTOMOC desligado

(Comentei `set(CMAKE_AUTOMOC ON)` em `CMakeLists.txt`, apaguei `build-on/` e reconstruí.)

```
[100%] Linking CXX executable gui
/usr/bin/ld: CMakeFiles/gui.dir/gui/main_gui.cpp.o: na função "NestWindow::~NestWindow()":
main_gui.cpp:(.text._ZN10NestWindowD2Ev[_ZN10NestWindowD5Ev]+0xf): referência não definida para "vtable for NestWindow"
/usr/bin/ld: CMakeFiles/gui.dir/gui/NestWindow.cpp.o: na função "NestWindow::NestWindow(QWidget*)":
NestWindow.cpp:(.text+0x64): referência não definida para "vtable for NestWindow"
collect2: error: ld returned 1 exit status
```

Etapa: **ligação** (linker), não compilação. A macro `Q_OBJECT` em
`NestWindow.h` promete os membros que o moc gera; sem o `AUTOMOC`, esses
membros não existem e o ligador reclama da vtable ausente.


### Quebra 2 — ordem das bases invertida

(Troquei em `gui/NestWindow.h` a declaração
`class NestWindow : public QWidget, public NestPresenter`
por
`class NestWindow : public NestPresenter, public QWidget`,
apaguei `build-on/` e reconstruí.)

```
/home/ymer_ren/Documentos/ninhos_poo/build-on/gui_autogen/DMHXEJ42XS/moc_NestWindow.cpp:58:49: error: 'staticMetaObject' is not a member of 'NestPresenter'
   58 |     QMetaObject::SuperData::link<NestPresenter::staticMetaObject>(),
      |                                                 ^~~~~~~~~~~~~~~~
```

O moc gera código que presume que a primeira base é a do `QObject`. Com
`NestPresenter` primeiro, ele procura em `NestPresenter` membros que só o
`QWidget` tem (`staticMetaObject`, `qt_metacast`, `qt_metacall`), e o erro
aparece na **compilação** do `.cpp` gerado pelo moc — não na ligação.


### Quebra 3 — duas classes QObject

(Criei `gui/Bad.h` com `class Bad : public QWidget, public QLabel { Q_OBJECT };`
e adicionei `gui/Bad.h` à lista de fontes do target `gui` no
`CMakeLists.txt`. Apaguei `build-on/` e reconstruí.)

Mensagem do moc (capturada rodando `/usr/lib/qt6/moc -I/usr/include/qt6
-I/usr/include/qt6/QtWidgets gui/Bad.h 2>&1 >/dev/null`; o AUTOMOC do
CMake não mostrou o aviso durante a build):

```
gui/Bad.h:7:1: warning: Class Bad inherits from two QObject subclasses QWidget and QLabel. This is not supported!
```

Mensagem do compilador (etapa de compilação do `.cpp` gerado pelo moc):

```
/home/ymer_ren/Documentos/ninhos_poo/build-on/gui_autogen/DMHXEJ42XS/moc_Bad.cpp:66:37: error: ‘QObject’ is an ambiguous base of ‘Bad’
   66 |     auto *_t = static_cast<Bad *>(_o);
      |                                     ^
```

O moc **avisa** que não suporta herdar de duas classes QObject; o
compilador, em seguida, **erra** ao compilar o código gerado, porque
`QObject` vira uma base ambígua de `Bad` — o mesmo diamante da disciplina,
agora dentro de um framework. São mensagens diferentes, de etapas
diferentes: uma do gerador de código do Qt (moc), outra do compilador.