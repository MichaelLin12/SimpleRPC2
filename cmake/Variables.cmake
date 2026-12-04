
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
set(CMAKE_CONFIGURATION_TYPES "Debug;Release;DebugASAN;DebugTSAN;RelWithInfo"
    CACHE STRING
    "List of available configuration types"
    FORCE)



set(SIMPLERPC_INCLUDE_DIRECTORIES "${PROJECT_SOURCE_DIR}/include")
set(SIMPLERPC_COMMON_FEATURES "cxx_std_23")
set(SIMPLERPC_COMMON_WARNINGS 
    -Wall 
    -Wextra 
    -Wpedantic 
    -Wshadow 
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
    <unordered_map>
    <functional>
    <optional>
    <span>
)