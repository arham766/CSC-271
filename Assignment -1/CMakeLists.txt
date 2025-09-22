cmake_minimum_required(VERSION 3.27)

project(CGProject)

set(CMAKE_CXX_STANDARD 17)

include_directories(
        ${CMAKE_SOURCE_DIR}/glfw-3.4.bin.WIN64/glfw-3.4.bin.WIN64/include
        ${CMAKE_SOURCE_DIR}/include
)

set(GLFW_LIB "${CMAKE_SOURCE_DIR}/glfw-3.4.bin.WIN64/glfw-3.4.bin.WIN64/lib-mingw-w64/libglfw3.a")

# If the above doesn't work, try these alternatives:
# set(GLFW_LIB "${CMAKE_SOURCE_DIR}/glfw-3.4.bin.WIN64/lib-mingw/libglfw3.a")
# set(GLFW_LIB "${CMAKE_SOURCE_DIR}/glfw-3.4.bin.WIN64/lib/libglfw3.a")

add_library(glad ${CMAKE_SOURCE_DIR}/glad/src/glad.c)
target_include_directories(glad PUBLIC ${CMAKE_SOURCE_DIR}/glad/include)

add_executable(CGProject
        main.cpp
        include/shaderprogram.h
        src/shaderprogram.cpp
)

add_compile_definitions(SHADER_DIR="${CMAKE_SOURCE_DIR}/shaders/")

target_link_libraries(CGProject
        glad
        ${GLFW_LIB}
        opengl32
        gdi32
        user32
        kernel32
)

add_custom_command(TARGET CGProject POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_directory
        ${CMAKE_SOURCE_DIR}/shaders
        $<TARGET_FILE_DIR:CGProject>/shaders
)