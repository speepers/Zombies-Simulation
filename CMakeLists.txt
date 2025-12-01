cmake_minimum_required(VERSION 4.0)
project(Assignment_4)

set(CMAKE_CXX_STANDARD 20)

add_executable(Assignment_4 main.cpp
        Organism.h
        Organism.cpp
        Human.h
        Human.cpp
        Zombie.h
        Zombie.cpp
        City.h
        City.cpp)
