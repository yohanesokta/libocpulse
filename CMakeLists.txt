cmake_minimum_required(VERSION 3.10)
project(ocpulse-visualizer VERSION 1.0.0 LANGUAGES CXX C)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED True)

option(BUILD_SHARED_LIBS "Build shared libraries" ON)

if(WIN32 AND BUILD_SHARED_LIBS)
    add_compile_definitions(BUILD_SHARED_LIBS=1)
endif()

set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/lib)
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/lib)
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)

include(ExternalProject)

ExternalProject_Add(
    cava_ext
    SOURCE_DIR ${CMAKE_SOURCE_DIR}/extern/cava
    CONFIGURE_COMMAND cd <SOURCE_DIR> && ./autogen.sh && ./configure
    BUILD_COMMAND cd <SOURCE_DIR> && make
    INSTALL_COMMAND mkdir -p ${CMAKE_RUNTIME_OUTPUT_DIRECTORY} && cp <SOURCE_DIR>/cava ${CMAKE_RUNTIME_OUTPUT_DIRECTORY}/
    PREFIX ${CMAKE_BINARY_DIR}/cava-prefix
)

add_subdirectory(src)
add_subdirectory(examples)
