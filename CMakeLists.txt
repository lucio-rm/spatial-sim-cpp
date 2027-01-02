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

# Núcleo del motor (sin dependencias gráficas)
add_library(spatial_core
    src/ply_parser.cpp
)
target_include_directories(spatial_core PUBLIC include)
target_link_libraries(spatial_core PUBLIC spatial_options)

# Ejecutable base
add_executable(spatial_sim src/main.cpp)
target_link_libraries(spatial_sim PRIVATE spatial_core)

# Tests
enable_testing()
add_executable(unit_tests
    tests/test_inicial.cpp
    tests/test_ply_parser.cpp
    tests/test_geometry.cpp
)
target_link_libraries(unit_tests PRIVATE spatial_core GTest::gtest_main)
target_compile_definitions(unit_tests PRIVATE
    TEST_FIXTURES_DIR="${CMAKE_SOURCE_DIR}/tests/fixtures"
)

include(GoogleTest)
gtest_discover_tests(unit_tests)

option(SPATIAL_BUILD_VIZ "Build Polyscope 3D viewer" ON)
if(SPATIAL_BUILD_VIZ)
    add_subdirectory(viz)
endif()

