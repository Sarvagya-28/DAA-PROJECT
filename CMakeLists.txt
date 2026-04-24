cmake_minimum_required(VERSION 3.10)
project(GraphColoring C)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED True)

# Enable compiler warnings
set(CMAKE_C_FLAGS "${CMAKE_C_FLAGS} -Wall -Wextra")

# Find raylib using pkg-config
find_package(PkgConfig REQUIRED)
pkg_check_modules(RAYLIB REQUIRED raylib)

add_executable(GraphColoring 
    src/main.c
    src/graph.c
    src/coloring.c
    src/gui.c
    src/ui.c
    src/utils.c
)

target_include_directories(GraphColoring PRIVATE ${RAYLIB_INCLUDE_DIRS} src)
target_link_libraries(GraphColoring PRIVATE ${RAYLIB_LIBRARIES})
target_link_directories(GraphColoring PRIVATE ${RAYLIB_LIBRARY_DIRS})

# Standard math library is often needed
target_link_libraries(GraphColoring PRIVATE m)

# For macOS, ensure we can find OpenGL and other frameworks if necessary
if(APPLE)
    target_link_libraries(GraphColoring PRIVATE "-framework OpenGL" "-framework Cocoa" "-framework IOKit" "-framework CoreVideo")
endif()
