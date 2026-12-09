include(FetchContent)

# Install Libraries and Packages

set(BENCHMARK_ENABLE_TESTING OFF CACHE BOOL "" FORCE)
set(BENCHMARK_ENABLE_INSTALL OFF CACHE BOOL "" FORCE)

FetchContent_Declare(
  googletest
  GIT_REPOSITORY https://github.com/google/googletest
  GIT_TAG        v1.18.0
  GIT_SHALLOW    TRUE
)

FetchContent_Declare(
  googlebenchmark
  GIT_REPOSITORY https://github.com/google/benchmark
  GIT_TAG        v1.10.0
  GIT_SHALLOW    TRUE
  FIND_PACKAGE_ARGS 1.10.0 CONFIG
)

FetchContent_Declare(
  spdlog
  GIT_REPOSITORY https://github.com/gabime/spdlog
  GIT_TAG        v1.17.0
  GIT_SHALLOW    TRUE
  FIND_PACKAGE_ARGS 1.17.0 CONFIG
)


FetchContent_MakeAvailable(googletest googlebenchmark spdlog)