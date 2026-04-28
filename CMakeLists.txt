cmake_minimum_required(VERSION 3.20)

project(to_do_liste C)

set(CMAKE_C_STANDARD 11)

add_executable(to_do_liste
        main.c
        file.c
        pile.c
        util.c
        file.h
        pile.h
        util.h
        tache.h
)