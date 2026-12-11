cmake_minimum_required(VERSION 3.16)

project(Procedure LANGUAGES CXX)

add_library(procedure
    src/MatrixImporter.cpp
    src/MatrixPrinter.cpp
    src/matrixModifiers/MatrixGenerator.cpp
    src/matrixModifiers/SmoothMatrix.cpp
)

add_library(Procedure::Procedure ALIAS procedure)

target_compile_features(procedure PUBLIC cxx_std_17)
target_include_directories(procedure PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}/include")
