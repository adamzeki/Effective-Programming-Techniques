cmake_minimum_required(VERSION 3.29)
project(lista2)

set(CMAKE_CXX_STANDARD 98)

add_executable(lista2 main.cpp
        consts.h
        Number.cpp
        Number.h)
