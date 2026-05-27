cmake_minimum_required(VERSION 3.16)
project(game_of_life LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

option(GOL_PARALLEL "Enable parallel processing by default" OFF)
option(GOL_BUILD_TESTS "Build equivalence tests" ON)
option(GOL_BUILD_BENCH "Build benchmark harness" ON)

find_package(Threads REQUIRED)

add_library(gol_core STATIC
    src/grid.cpp
)
target_include_directories(gol_core PUBLIC include)
target_link_libraries(gol_core PUBLIC Threads::Threads)
if(GOL_PARALLEL)
    target_compile_definitions(gol_core PUBLIC GOL_PARALLEL_BUILD)
endif()

add_executable(game_of_life
    src/main.cpp
    src/renderer.cpp
)
target_link_libraries(game_of_life PRIVATE gol_core)

if(GOL_BUILD_TESTS)
    enable_testing()
    add_executable(test_equivalence tests/test_equivalence.cpp)
    target_link_libraries(test_equivalence PRIVATE gol_core)
    add_test(NAME equivalence COMMAND test_equivalence)
endif()

if(GOL_BUILD_BENCH)
    add_executable(bench tools/bench.cpp)
    target_link_libraries(bench PRIVATE gol_core)
endif()
