cmake_minimum_required(VERSION 4.3)
project(untitled1)

set(CMAKE_CXX_STANDARD 20)

add_executable(untitled1 main.cpp
        Headers/DataTypes/Vec3.h
        Headers/Components/TransformComponent.h
        Headers/Classes/Node.cpp
        Headers/Classes/Node.h
        Headers/Enums.h)
