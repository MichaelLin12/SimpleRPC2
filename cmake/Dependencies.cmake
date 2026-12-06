include(FetchContent)

# Install Libraries and Packages
FetchContent_Declare(
  GTest
  GIT_REPOSITORY https://github.com/google/googletest
  GIT_TAG        v1.18.0
  GIT_SHALLOW    TRUE
  FIND_PACKAGE_ARGS 1.18.0 CONFIG
)

FetchContent_Declare(
  benchmark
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


FetchContent_MakeAvailable(GTest benchmark spdlog)