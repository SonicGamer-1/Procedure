cmake_minimum_required(VERSION 3.16)

project(Procedure LANGUAGES CXX)

add_executable(procedure
    src/main.cpp
    src/MatrixPrinter.cpp
    src/matrixModifiers/MatrixGenerator.cpp
    src/matrixModifiers/SmoothMatrix.cpp
)

target_compile_features(procedure PRIVATE cxx_std_17)
target_include_directories(procedure PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/include")
