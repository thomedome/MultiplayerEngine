cmake_minimum_required(VERSION 4.0)
project(untitled1 LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 20)

include(FetchContent)

FetchContent_Declare(
        raylib
        GIT_REPOSITORY https://github.com/raysan5/raylib.git
        GIT_TAG 6.2
        GIT_SHALLOW TRUE
)

FetchContent_MakeAvailable(raylib)

add_executable(untitled1
        main.cpp
        Headers/DataTypes/Vec3.h
        Headers/Components/TransformComponent.h
        Headers/Classes/Source/Node.cpp
        Headers/Classes/Node.h
        Headers/Enums.h
        config.h
        Headers/Classes/Source/MoveGizmo.cpp
        Headers/Classes/MoveGizmo.h
        Headers/Classes/Source/EditorCamera.cpp
        Headers/Classes/EditorCamera.h
        Headers/Classes/Source/HierarchyPanel.cpp
        Headers/Classes/HierarchyPanel.h
        Headers/Classes/Script.cpp
        Headers/Classes/Script.h
)

target_link_libraries(untitled1 PRIVATE raylib)