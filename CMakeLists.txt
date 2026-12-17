cmake_minimum_required(VERSION 3.16)

project(Halo LANGUAGES C)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS OFF)

add_library(halo
    lexer.c
    lexicon.c
    utils/type_conversion.c
)

target_include_directories(halo
    PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}
)
