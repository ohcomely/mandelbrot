cmake_minimum_required(VERSION 3.28)
project(mandelbrot)

set(CMAKE_CXX_STANDARD 20)

find_package(OpenMP REQUIRED)

add_executable(mandelbrot main.cpp)
target_compile_options(mandelbrot PRIVATE -O3 -march=native)
target_link_libraries(mandelbrot PRIVATE mpfr png OpenMP::OpenMP_CXX)