cmake_minimum_required(VERSION 3.29)
project(lista3)

set(CMAKE_CXX_STANDARD 98)

add_executable(lista3 main.cpp
        Node.cpp
        Node.h
        Tree.cpp
        Tree.h
        consts.h
        consts.cpp
        Result.h
        Error.cpp
        Error.h)
