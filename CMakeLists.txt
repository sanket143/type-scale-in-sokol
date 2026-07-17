cmake_minimum_required(VERSION 3.16)
project(game C CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

if(EMSCRIPTEN)
    set(CMAKE_EXECUTABLE_SUFFIX ".html")
endif()

find_package(SDL3 REQUIRED)
find_package(bgfx REQUIRED)
find_package(cglm REQUIRED)

add_executable(game src/main.cpp src/state.cpp)

target_compile_options(game PRIVATE -Wall -Wextra)
target_link_libraries(game PRIVATE SDL3::SDL3 bgfx::bgfx cglm::cglm)

if ("${PLATFORM}" STREQUAL "Web")
    add_custom_command(
        TARGET ${PROJECT_NAME} PRE_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_directory ${CMAKE_SOURCE_DIR}/src/shaders $<TARGET_FILE_DIR:${PROJECT_NAME}>/../resources
    )
else()
    add_custom_command(
        TARGET ${PROJECT_NAME} POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_directory ${CMAKE_SOURCE_DIR}/src/shaders $<TARGET_FILE_DIR:${PROJECT_NAME}>/shaders
    )
endif()

if(EMSCRIPTEN)
    target_link_options(game PRIVATE 
        "-sUSE_SDL=0"              # Prevent Emscripten from injecting its legacy SDL2 port
        "-sALLOW_MEMORY_GROWTH=1"  # Allow the WebAssembly memory heap to expand
        "-sASYNCIFY=0"             # Keep disabled unless you absolutely need blocking C code
        # "--preload-file assets"  # Uncomment this later to bundle a folder of images/sounds
    )
endif()

