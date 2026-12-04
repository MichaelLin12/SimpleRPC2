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
target_compile_features(simplerpc_public INTERFACE 
    ${SIMPLERPC_COMMON_FEATURES}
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