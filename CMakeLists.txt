cmake_minimum_required(VERSION 3.16)

project(Procedure LANGUAGES CXX)

include(GNUInstallDirs)
include(CMakePackageConfigHelpers)
include(CTest)

option(PROCEDURE_ENABLE_WARNINGS "Enable useful compiler warnings" ON)

add_library(procedure
    src/MatrixImporter.cpp
    src/MatrixExporter.cpp
    src/matrixModifiers/MatrixGenerator.cpp
    src/matrixModifiers/SmoothMatrix.cpp
)
add_library(Procedure::Procedure ALIAS procedure)
set_target_properties(procedure PROPERTIES
    EXPORT_NAME Procedure
    CXX_STANDARD 17
    CXX_STANDARD_REQUIRED YES
    CXX_EXTENSIONS NO
)

target_compile_features(procedure PUBLIC cxx_std_17)
target_include_directories(procedure
    PUBLIC
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
        $<INSTALL_INTERFACE:${CMAKE_INSTALL_INCLUDEDIR}>
)

if(PROCEDURE_ENABLE_WARNINGS)
    if(MSVC)
        target_compile_options(procedure PRIVATE /W4 /permissive-)
    else()
        target_compile_options(procedure PRIVATE -Wall -Wextra -Wpedantic)
    endif()
endif()

install(TARGETS procedure
    EXPORT ProcedureTargets
    ARCHIVE DESTINATION ${CMAKE_INSTALL_LIBDIR}
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)
install(DIRECTORY include/ DESTINATION ${CMAKE_INSTALL_INCLUDEDIR})
install(EXPORT ProcedureTargets
    FILE ProcedureTargets.cmake
    NAMESPACE Procedure::
    DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/Procedure
)

configure_package_config_file(
    cmake/ProcedureConfig.cmake.in
    ${CMAKE_CURRENT_BINARY_DIR}/ProcedureConfig.cmake
    INSTALL_DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/Procedure
)
install(FILES ${CMAKE_CURRENT_BINARY_DIR}/ProcedureConfig.cmake
    DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/Procedure
)

if(BUILD_TESTING)
    add_executable(procedure_tests tests/ProcedureTests.cpp)
    target_link_libraries(procedure_tests PRIVATE Procedure::Procedure)
    set_target_properties(procedure_tests PROPERTIES
        CXX_STANDARD 17
        CXX_STANDARD_REQUIRED YES
        CXX_EXTENSIONS NO
    )

    if(PROCEDURE_ENABLE_WARNINGS)
        if(MSVC)
            target_compile_options(procedure_tests PRIVATE /W4 /permissive-)
        else()
            target_compile_options(procedure_tests PRIVATE -Wall -Wextra -Wpedantic)
        endif()
    endif()

    find_program(PROCEDURE_FFMPEG_EXECUTABLE NAMES ffmpeg)
    if(PROCEDURE_FFMPEG_EXECUTABLE)
        target_compile_definitions(procedure_tests PRIVATE PROCEDURE_TEST_FFMPEG=1)
    endif()

    add_test(NAME procedure_tests COMMAND procedure_tests)
endif()
