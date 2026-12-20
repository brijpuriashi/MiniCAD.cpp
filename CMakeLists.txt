cmake_minimum_required(VERSION 3.16)

project(MiniCAD LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Qt6 REQUIRED COMPONENTS Widgets)

add_executable(minicad_gui gui_main.cpp shapes.h)
target_link_libraries(minicad_gui PRIVATE Qt6::Widgets)