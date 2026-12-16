cmake_minimum_required(VERSION 3.16)
project(tartaruga CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

option(BUILD_GUI "Build the Qt GUI front-end" ON)

add_compile_options(-Wall -Wextra -Werror)

add_library(core STATIC
    core/Nest.cpp
    core/NestRegistry.cpp
)
target_include_directories(core PUBLIC core)

add_executable(terminal terminal/main_terminal.cpp)
target_link_libraries(terminal PRIVATE core)

if(BUILD_GUI)
    find_package(Qt6 REQUIRED COMPONENTS Widgets)
    set(CMAKE_AUTOMOC ON)

    add_executable(gui
        gui/main_gui.cpp
        gui/NestWindow.cpp
        gui/NestWindow.h
    )
    target_link_libraries(gui PRIVATE core Qt6::Widgets)
endif()