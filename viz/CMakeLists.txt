include(FetchContent)

FetchContent_Declare(
    polyscope
    GIT_REPOSITORY https://github.com/nmwsharp/polyscope.git
    GIT_TAG        v2.5.0
    GIT_SHALLOW    TRUE
    SYSTEM
)
FetchContent_MakeAvailable(polyscope)

add_executable(spatial_viewer viewer_main.cpp)
target_link_libraries(spatial_viewer PRIVATE spatial_core polyscope)
