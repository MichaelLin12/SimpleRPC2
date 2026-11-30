cmake_minimum_required(VERSION 3.22.1)
project(SimpleRPC VERSION 1.0 DESCRIPTION "RPC framework" LANGUAGES CXX)

# Allow clangd to be used
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

set(SIMPLERPC_INCLUDE_DIRECTORIES "${PROJECT_SOURCE_DIR}/include")
set(SIMPLERPC_COMMON_FEATURES "cxx_std_23")
set(SIMPLERPC_COMMON_WARNINGS -Wall -Wextra -Wpedantic)


find_program(CCACHE_PROGRAM ccache)
if(CCACHE_PROGRAM)
    message(STATUS "ccache was enabled")
    set(CMAKE_CXX_COMPILER_LAUNCHER "${CCACHE_PROGRAM}")
else()
    message(STATUS "ccache was not enabled")
endif()

# Install Libraries and Packages
FetchContent_Declare(
  GTEST
  GIT_REPOSITORY https://github.com/google/googletest
  GIT_TAG        v1.18.0 
)

FetchContent_MakeAvailable(GTEST)

FetchContent_Declare(
  GBENCH
  GIT_REPOSITORY https://github.com/google/benchmark
  GIT_TAG        v1.10.0 
)

FetchContent_MakeAvailable(GBENCH)



# Settings bundles (no code). Link them to inherit what they carry:
#   simplerpc_public  - include paths and required C++ features that
#                       consumers of the library also need
#   simplerpc_private - warning flags for building SimpleRPC's own targets;
#                       always link with PRIVATE so they don't leak to users
add_library(simplerpc_public INTERFACE)
add_library(simplerpc_private INTERFACE)

target_include_directories(simplerpc_public INTERFACE ${SIMPLERPC_INCLUDE_DIRECTORIES})
target_compile_features(simplerpc_public INTERFACE ${SIMPLERPC_COMMON_FEATURES})
target_compile_options(simplerpc_private INTERFACE ${SIMPLERPC_COMMON_WARNINGS})
