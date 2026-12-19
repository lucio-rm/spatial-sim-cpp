cmake_minimum_required(VERSION 3.20)
project(SpatialSim LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# Flags estrictos aplicados solo a tu código
add_library(spatial_options INTERFACE)
target_compile_options(spatial_options INTERFACE
    -Wall -Wextra -Werror
    $<$<CONFIG:Debug>:-O0 -g -fsanitize=address,undefined -fno-omit-frame-pointer>
    $<$<CONFIG:Release>:-O3 -march=native -DNDEBUG>
)
target_link_options(spatial_options INTERFACE
    $<$<CONFIG:Debug>:-fsanitize=address,undefined>
)

# GoogleTest (URL completa)
include(FetchContent)
FetchContent_Declare(
    googletest
    GIT_REPOSITORY https://github.com/google/googletest.git
    GIT_TAG        v1.14.0
    GIT_SHALLOW    TRUE
)
FetchContent_MakeAvailable(googletest)

# Ejecutable base
add_executable(spatial_sim src/main.cpp)
target_link_libraries(spatial_sim PRIVATE spatial_options)

# Tests
enable_testing()
add_executable(unit_tests tests/test_inicial.cpp)
target_link_libraries(unit_tests PRIVATE spatial_options GTest::gtest_main)

include(GoogleTest)
gtest_discover_tests(unit_tests)

