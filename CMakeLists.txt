cmake_minimum_required(VERSION 3.15)
project(Tutorial C CXX)

set(CMAKE_CXX_STANDARD 20)

find_package(OpenGL REQUIRED)
find_package(glfw3 REQUIRED)

include_directories(${CMAKE_CURRENT_SOURCE_DIR}/include)

add_executable(Tutorial 
    ${CMAKE_CURRENT_SOURCE_DIR}/src/main.cpp 
    ${CMAKE_CURRENT_SOURCE_DIR}/src/gl.c
    ${CMAKE_CURRENT_SOURCE_DIR}/src/stb_image_implementation.cpp
)

add_executable(2d_Physics
    ${CMAKE_CURRENT_SOURCE_DIR}/src/2d_Physics.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/src/gl.c
    ${CMAKE_CURRENT_SOURCE_DIR}/src/stb_image_implementation.cpp
)

add_executable(AI
    ${CMAKE_CURRENT_SOURCE_DIR}/src/ai.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/src/nn.hpp
)
target_compile_options(AI PRIVATE -O3)

add_executable(Chess
    ${CMAKE_CURRENT_SOURCE_DIR}/src/chess.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/src/gl.c
    ${CMAKE_CURRENT_SOURCE_DIR}/src/stb_image_implementation.cpp
)

add_executable(2d
    ${CMAKE_CURRENT_SOURCE_DIR}/src/2d/main.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/src/2d/helper.hpp
    ${CMAKE_CURRENT_SOURCE_DIR}/src/gl.c
    ${CMAKE_CURRENT_SOURCE_DIR}/src/stb_image_implementation.cpp
)

add_executable(td
    ${CMAKE_CURRENT_SOURCE_DIR}/src/td/main.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/src/td/include.hpp
    ${CMAKE_CURRENT_SOURCE_DIR}/src/gl.c
    ${CMAKE_CURRENT_SOURCE_DIR}/src/stb_image_implementation.cpp
)

target_link_libraries(Tutorial PRIVATE OpenGL::GL glfw)
target_link_libraries(2d_Physics PRIVATE OpenGL::GL glfw)
target_link_libraries(Chess PRIVATE OpenGL::GL glfw)
target_link_libraries(2d PRIVATE OpenGL::GL glfw)
target_link_libraries(td PRIVATE OpenGL::GL glfw)