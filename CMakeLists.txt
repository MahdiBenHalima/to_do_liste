cmake_minimum_required(VERSION 3.20)

project(task_manager C)

set(CMAKE_C_STANDARD 11)

add_executable(task_manager
        main.c
        queue.c
        stack.c
        utils.c
        queue.h
        stack.h
        utils.h
        task.h
)