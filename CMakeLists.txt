cmake_minimum_required(VERSION 4.1)
project(planer_treningow)

set(CMAKE_CXX_STANDARD 20)

add_executable(planer_treningow main.cpp
        Trening.cpp
        Trening.h
        Block.cpp
        Block.h
        ZoneColors.h
)
