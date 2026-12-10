cmake_minimum_required(VERSION 3.28)
project(SimpleRPC VERSION 1.0 DESCRIPTION "RPC framework" LANGUAGES CXX)
enable_testing()

include(cmake/Doxygen.cmake)
include(cmake/Dependencies.cmake)
include(cmake/Optimizations.cmake)



set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
set(CMAKE_CONFIGURATION_TYPES "Debug;Release;DebugASAN;DebugTSAN;RelWithInfo"
    CACHE STRING
    "List of available configuration types"
    FORCE)


set(SIMPLERPC_MACROS
    NDEBUG
)
set(SIMPLERPC_INCLUDE_DIRECTORIES 
    "${PROJECT_SOURCE_DIR}/include" 
    "${CMAKE_SOURCE_DIR}/googletest/include" 
    "${CMAKE_SOURCE_DIR}/googlemock/include")
set(SIMPLERPC_COMMON_FEATURES "cxx_std_23")
set(SIMPLERPC_COMMON_WARNINGS 
    -Wall 
    -Wextra 
    -Wpedantic 
    -Wno-shadow 
    -Wconversion 
    -Wsign-conversion 
    -Wnon-virtual-dtor 
    -Wold-style-cast
    -Wformat=2)
set(SIMPLERPC_DEBUG -g -O0)
set(SIMPLERPC_RELEASE -O3 -march=native -fno-omit-frame-pointer)
set(SIMPLERPC_ASAN -fsanitize=address,undefined -fno-optimize-sibling-calls)
set(SIMPLERPC_TSAN -fsanitize=thread)

set(SIMPLERPC_PCH
    <string>
    <string_view>
    <vector>
    <array>
    <memory>
    <utility>
    <span>
    <ranges>
    <bit>
)


# Settings bundles (no code). Link them to inherit what they carry:
#   simplerpc_public     - include paths and required C++ features that
#                          consumers of the library also need
#   simplerpc_private    - warning flags for building SimpleRPC's own targets;
#                          always link with PRIVATE so they don't leak to users
#   simplerpc_sanitizers - flags for sanitizers
add_library(simplerpc_public INTERFACE)
add_library(simplerpc_private INTERFACE)
add_library(simplerpc_sanitizers INTERFACE)

target_include_directories(simplerpc_public INTERFACE 
    ${SIMPLERPC_INCLUDE_DIRECTORIES}
)

target_compile_definitions(simplerpc_public INTERFACE "$<$<CONFIG:Release>:${SIMPLERPC_MACROS}>")

target_compile_features(simplerpc_public INTERFACE 
    ${SIMPLERPC_COMMON_FEATURES}
)

target_compile_options(simplerpc_public INTERFACE 
    ${SIMPLERPC_COMMON_WARNINGS}
)

target_compile_options(simplerpc_private INTERFACE
    "$<$<CONFIG:Debug>:${SIMPLERPC_DEBUG}>"
    "$<$<CONFIG:Release>:${SIMPLERPC_RELEASE}>"
)

target_compile_options(simplerpc_sanitizers INTERFACE
    "$<$<CONFIG:DebugASAN>:${SIMPLERPC_DEBUG};${SIMPLERPC_ASAN}>"
    "$<$<CONFIG:DebugTSAN>:${SIMPLERPC_DEBUG};${SIMPLERPC_TSAN}>"
)


target_link_options(simplerpc_sanitizers INTERFACE
    "$<$<CONFIG:DebugASAN>:${SIMPLERPC_ASAN_LINK}>"
    "$<$<CONFIG:DebugTSAN>:${SIMPLERPC_TSAN_LINK}>"
)
target_link_options(simplerpc_private INTERFACE
    ${SIMPLERPC_LINKER_FLAGS}
)

target_precompile_headers(simplerpc_private INTERFACE
    ${SIMPLERPC_PCH}
)

add_subdirectory(src)
add_subdirectory(tests)
add_subdirectory(benchmarks)