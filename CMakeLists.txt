cmake_minimum_required(VERSION 3.16)


project(rays LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_GENERATOR Make)

find_package(SDL2 REQUIRED)
file(GLOB RT_SOURCES CONFIGURE_DEPENDS RayTracer/*.cpp RayTracer/Lights/*.cpp RayTracer/Materials/*.cpp RayTracer/Primitives/*.cpp) 
add_executable(MERGI main.cpp app.cpp ${RT_SOURCES})

target_link_libraries(MERGI PRIVATE SDL2::SDL2)

target_compile_options(MERGI PRIVATE -Wall -Wextra -Wpedantic -Wno-comment -Wno-unused-parameter)