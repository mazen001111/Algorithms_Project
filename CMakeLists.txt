cmake_minimum_required(VERSION 3.15)

project(AlgorithmsProject
    VERSION 0.1.0
    DESCRIPTION "EED461 Design and Analysis of Algorithms - group project"
    LANGUAGES CXX)

# ----- C++ standard -----------------------------------------------------------
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Writes build/compile_commands.json so editors (VS Code, CLion) understand the project.
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
    set(CMAKE_BUILD_TYPE Debug CACHE STRING "Build type" FORCE)
endif()

# ----- Sources ----------------------------------------------------------------
set(UTILITY_SOURCES
    src/utils/console_utils.cpp
    src/utils/test_utils.cpp
)

set(TASK_SOURCES
    src/task1_coin_removal.cpp
    src/task2_domino_tiling.cpp
    src/task3_security_switches.cpp
    src/task4_point_coloring.cpp
    src/task5_round_table.cpp
    src/task6_killing_squares.cpp
    src/task7_poisoned_wine.cpp
    src/task8_tromino_tiling.cpp
)

set(TEST_SOURCES
    tests/task1_tests.cpp
    tests/task2_tests.cpp
    tests/task3_tests.cpp
    tests/task4_tests.cpp
    tests/task5_tests.cpp
    tests/task6_tests.cpp
    tests/task7_tests.cpp
    tests/task8_tests.cpp
)

# ----- Executable -------------------------------------------------------------
add_executable(algorithms_project
    src/main.cpp
    ${UTILITY_SOURCES}
    ${TASK_SOURCES}
    ${TEST_SOURCES}
)

target_include_directories(algorithms_project PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/include)

if(MSVC)
    target_compile_options(algorithms_project PRIVATE /W4 /permissive- /utf-8)
else()
    target_compile_options(algorithms_project PRIVATE -Wall -Wextra -Wpedantic)
endif()

# MinGW: link the C++ runtime statically so the .exe runs outside the MinGW shell.
if(MINGW)
    target_link_options(algorithms_project PRIVATE -static)
endif()
