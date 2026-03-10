cmake_minimum_required(VERSION 3.29)
project(lista1)

set(CMAKE_CXX_STANDARD 14)

include_directories(zad1)

add_executable(lista1
    .idea/.gitignore
    .idea/editor.xml
    .idea/lista1.iml
    .idea/misc.xml
    .idea/modules.xml
    .idea/workspace.xml
    zad1/.idea/.gitignore
    zad1/.idea/editor.xml
    zad1/.idea/misc.xml
    zad1/.idea/modules.xml
    zad1/.idea/workspace.xml
    zad1/.idea/zad1.iml
        zad1/Array1.cpp
        zad1/Array1.h
        zad2,3/task2,3.cpp
        zad2,3/2DTableFuncs.h
        mainFuncs.h
        main.cpp
        zad4/CTable.h
        zad4/CTable.cpp
        zad1/stale1.h
        zad4/stale4.h
        zad4/Procedures.cpp
        zad4/Procedures.h
)
