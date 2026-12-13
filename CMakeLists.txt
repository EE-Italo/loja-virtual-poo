cmake_minimum_required(VERSION 3.16)
project(loja_virtual LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Portão de avisos da Unidade I: qualquer aviso vira erro
set(PORTAO
    -Wall -Wextra -Wpedantic -Wshadow -Wold-style-cast -Wcast-align
    -Wconversion -Wsign-conversion -Wnon-virtual-dtor -Wdouble-promotion
    -Wformat=2 -Werror
)

# As classes do domínio, numa biblioteca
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

# O programa de demonstração, que liga na biblioteca
add_executable(demo src/terminal/main.cpp)
target_link_libraries(demo PRIVATE loja)
target_compile_options(demo PRIVATE ${PORTAO})
