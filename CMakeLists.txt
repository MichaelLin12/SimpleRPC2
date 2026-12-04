cmake_minimum_required(VERSION 3.24)
project(SimpleRPC VERSION 1.0 DESCRIPTION "RPC framework" LANGUAGES CXX)

include(cmake/Variables.cmake)
include(cmake/Libraries.cmake)
include(cmake/Doxygen.cmake)
include(cmake/Dependencies.cmake)
include(cmake/Optimizations.cmake)


add_subdirectory(src)