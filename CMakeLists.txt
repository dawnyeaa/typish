cmake_minimum_required(VERSION 3.31)
project(typish)

set(CMAKE_CXX_STANDARD 20)

include_directories($ENV{OPENGL_PATH}/include)
link_directories($ENV{OPENGL_PATH}/lib)

add_executable(typish main.cpp
        transform.cpp
        transform.h
        camera.cpp
        camera.h
        glad.c
        glmhelpers.h
        quaternion.cpp
        quaternion.h
)

target_link_libraries(typish glfw3 GL GLEW)
