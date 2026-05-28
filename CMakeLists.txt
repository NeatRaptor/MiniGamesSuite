cmake_minimum_required(VERSION 4.1)
project(MiniGamesSuite C)

set(CMAKE_C_STANDARD 11)

add_executable(MiniGamesSuite
        main.c
        utils.c
        maze.c
        resource_game.c)
