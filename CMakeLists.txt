cmake_minimum_required(VERSION 3.16)

project(Mandelbrot)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)



file(GLOB SOURCES src/*.cpp)


add_executable(Mandelbrot ${SOURCES})


target_compile_options(Mandelbrot PRIVATE -g -O0)

target_include_directories(Mandelbrot PRIVATE include)

find_package(SFML 3 COMPONENTS Graphics Window System REQUIRED)

target_link_libraries(Mandelbrot PRIVATE
    SFML::Graphics
    SFML::Window
    SFML::System
)