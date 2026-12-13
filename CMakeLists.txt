cmake_minimum_required(VERSION 3.16)
project(loja_virtual LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# A4: a GUI pode ser desligada (-DLOJA_GUI=OFF). Desligada, o Qt não é sequer
# procurado, e o núcleo e o terminal constroem numa máquina sem Qt.
option(LOJA_GUI "Constroi o front-end Qt (loja_gui)" ON)

# Portão de avisos da Unidade I: qualquer aviso vira erro
set(PORTAO
    -Wall -Wextra -Wpedantic -Wshadow -Wold-style-cast -Wcast-align
    -Wconversion -Wsign-conversion -Wnon-virtual-dtor -Wdouble-promotion
    -Wformat=2 -Werror
)

# ---------------------------------------------------------------- núcleo
# As classes do domínio, numa biblioteca. Não conhece Qt nem terminal.
add_library(loja
    src/loja/produto.cpp
    src/loja/roupa.cpp
    src/loja/uniforme.cpp
    src/loja/vale_presente.cpp
    src/loja/cupom.cpp
    src/loja/motivo_cupom.cpp
    src/loja/erros.cpp
    src/loja/acervo.cpp
    src/loja/pedido.cpp
)
target_include_directories(loja PUBLIC ${PROJECT_SOURCE_DIR}/include)
target_compile_options(loja PRIVATE ${PORTAO})

# -------------------------------------------------------------- terminal
# O primeiro front-end: a demonstração de terminal, que liga no núcleo
add_executable(loja_terminal src/terminal/main.cpp)
target_link_libraries(loja_terminal PRIVATE loja)
target_compile_options(loja_terminal PRIVATE ${PORTAO})

# ------------------------------------------------------------------- GUI
# O segundo front-end. Tudo o que é Qt mora DENTRO deste bloco: o
# find_package, o AUTOMOC e o alvo. Fora dele, ninguém sabe que o Qt existe.
if(LOJA_GUI)
    find_package(Qt6 REQUIRED COMPONENTS Widgets)

    add_executable(loja_gui
        src/gui/main.cpp
        src/gui/janela_caixa.cpp
        src/gui/janela_caixa.hpp   # listado para o moc encontrar o Q_OBJECT
    )
    # o moc gera os membros que o Q_OBJECT promete (sem ele: vtable indefinida)
    set_target_properties(loja_gui PROPERTIES AUTOMOC ON)

    # Qt6::Widgets é alvo importado: os cabeçalhos do Qt entram como de
    # SISTEMA, e o portão vale só para o nosso código
    target_link_libraries(loja_gui PRIVATE loja Qt6::Widgets)
    target_compile_options(loja_gui PRIVATE ${PORTAO})
    message(STATUS "LOJA_GUI=ON: constroi loja_terminal e loja_gui (Qt ${Qt6_VERSION})")
else()
    message(STATUS "LOJA_GUI=OFF: o Qt nao e procurado; constroi so loja e loja_terminal")
endif()
