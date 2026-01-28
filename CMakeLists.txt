cmake_minimum_required(VERSION 3.20)
project(CAEngine VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_POSITION_INDEPENDENT_CODE ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

option(CA_ENGINE_BUILD_TESTS "Build CA Engine tests" ON)
option(CA_ENGINE_BUILD_BENCH "Build CA Engine benchmarks" ON)
option(CA_ENGINE_BUILD_GUI "Build CA Engine GUI" ON)

include(FetchContent)

# Dependencies
set(FETCHCONTENT_QUIET OFF)
FetchContent_Declare(
  fmt
  GIT_REPOSITORY https://github.com/fmtlib/fmt.git
  GIT_TAG 10.2.1
)
FetchContent_Declare(
  cli11
  GIT_REPOSITORY https://github.com/CLIUtils/CLI11.git
  GIT_TAG v2.4.2
)
FetchContent_Declare(
  nlohmann_json
  GIT_REPOSITORY https://github.com/nlohmann/json.git
  GIT_TAG v3.11.3
)
FetchContent_Declare(
  catch2
  GIT_REPOSITORY https://github.com/catchorg/Catch2.git
  GIT_TAG v3.5.3
)

if (CA_ENGINE_BUILD_GUI)
  set(SDL2_DISABLE_INSTALL ON CACHE BOOL "" FORCE)
  set(SDL2_DISABLE_UNINSTALL ON CACHE BOOL "" FORCE)
  set(SDL2_TEST OFF CACHE BOOL "" FORCE)
  FetchContent_Declare(
    sdl2
    GIT_REPOSITORY https://github.com/libsdl-org/SDL.git
    GIT_TAG release-2.30.6
  )
  FetchContent_Declare(
    sdl2_ttf
    GIT_REPOSITORY https://github.com/libsdl-org/SDL_ttf.git
    GIT_TAG release-2.22.0
  )
endif()

FetchContent_MakeAvailable(fmt cli11 nlohmann_json catch2)
if (CA_ENGINE_BUILD_GUI)
  FetchContent_MakeAvailable(sdl2)
  FetchContent_MakeAvailable(sdl2_ttf)
endif()

add_subdirectory(src/ca_lib)
add_subdirectory(src/ca_cli)
if (CA_ENGINE_BUILD_GUI)
  add_subdirectory(src/ca_gui)
  add_subdirectory(src/ca_launcher)
endif()

if (CA_ENGINE_BUILD_TESTS)
  enable_testing()
  add_subdirectory(tests)
endif()

if (CA_ENGINE_BUILD_BENCH)
  add_subdirectory(bench)
endif()
