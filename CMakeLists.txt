cmake_minimum_required(VERSION 3.10)
project(BuscaOrdenacaoProjeto2 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(projeto2
    main.cpp
    kmp.cpp
    nuvem_palavras.cpp
    mineracao.cpp
)