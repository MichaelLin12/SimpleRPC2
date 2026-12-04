# Increase Configuration and Build Speed
if(NOT DEFINED CMAKE_CXX_COMPILER_LAUNCHER)
    find_program(CCACHE_PROGRAM NAMES ccache)

    if(CCACHE_PROGRAM)
        set(CMAKE_CXX_COMPILER_LAUNCHER "${CCACHE_PROGRAM}")
        message(STATUS "ccache enabled: ${CCACHE_PROGRAM}")
    else()
        message(STATUS "ccache not found")
    endif()
endif()

find_program(MOLD_PROGRAM NAMES mold)
find_program(LLD_PROGRAM NAMES ld.lld)

if(MOLD_PROGRAM)
    set(SIMPLERPC_LINKER_FLAGS -fuse-ld=mold)
    message(STATUS "Using mold linker")
elseif(LLD_PROGRAM)
    set(SIMPLERPC_LINKER_FLAGS -fuse-ld=lld)
    message(STATUS "Using LLD linker")
else()
    message(STATUS "Using default linker")
endif()

target_precompile_headers(simplerpc_private INTERFACE
    ${SIMPLERPC_PCH}
)