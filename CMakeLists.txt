cmake_minimum_required(VERSION 3.20)
project(game C CXX)

set(CMAKE_C_STANDARD 23)
set(CMAKE_CXX_STANDARD 23)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

if(EMSCRIPTEN)
    set(CMAKE_EXECUTABLE_SUFFIX ".html")
endif()

set(GLM_HEADERS
    vendor/glm/vec3.hpp
)

set(SOKOL_HEADERS
    vendor/sokol/sokol_gfx.h
    vendor/sokol/sokol_app.h
    vendor/sokol/sokol_audio.h
    vendor/sokol/sokol_glue.h
)

add_library(glm INTERFACE)
add_library(sokol STATIC vendor/sokol/sokol.c ${SOKOL_HEADERS})

target_include_directories(glm INTERFACE vendor/glm)
target_include_directories(glm INTERFACE vendor/stb)
target_include_directories(sokol INTERFACE vendor/sokol)

find_package(Threads REQUIRED)
target_link_libraries(sokol PUBLIC Threads::Threads)

add_executable(game src/main.cpp)
target_link_libraries(game
    glm
    sokol
)

set(CMAKE_EXECUTABLE_SUFFIX ".html")

# We're only focusing on HTML5
target_link_options(game PRIVATE 
    "-sUSE_WEBGL2=1"
    "-sALLOW_MEMORY_GROWTH=1"
    "-sASYNCIFY=0"
    "--preload-file" "${CMAKE_CURRENT_SOURCE_DIR}/src/assets@/assets"
    # "--shell-file" "../web/shell.html"
)
