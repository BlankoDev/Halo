cmake_minimum_required(VERSION 3.16)

project(Halo LANGUAGES C)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS OFF)

add_library(halo SHARED
    src/lexer.c
    src/lexicon.c
)

target_include_directories(halo
    PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}/src
    PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}/include
)

target_link_libraries(halo
    PRIVATE
        "${CMAKE_CURRENT_SOURCE_DIR}/lib/libsafemem.a"
)
