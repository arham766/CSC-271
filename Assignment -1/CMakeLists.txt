# Minimum required CMake version
cmake_minimum_required(VERSION 3.27)

# Project name
project(demo)

# Use C++17
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Common include directories (GLM, GLAD, project headers)
include_directories(
        ${CMAKE_SOURCE_DIR}/glad/include
        include
        ${CMAKE_SOURCE_DIR}/glm-1.0.1/glm
)

# Add GLAD source as a static library
add_library(glad ${CMAKE_SOURCE_DIR}/glad/src/glad.c)
target_include_directories(glad PUBLIC ${CMAKE_SOURCE_DIR}/glad/include)

# Define the main executable target
add_executable(demo
        main.cpp
        src/shaderprogram.cpp
        src/stb_image.cpp
        src/mesh.cpp
)

# Define shader and asset directories for runtime access
add_compile_definitions(SHADER_DIR="${CMAKE_SOURCE_DIR}/shaders/")
add_compile_definitions(ASSETS_DIR="${CMAKE_SOURCE_DIR}/assets/")

# OS-specific configuration
if(WIN32)
    message(STATUS "Configuring for Windows...")

    # GLFW include + lib paths
    include_directories(${CMAKE_SOURCE_DIR}/glfw-3.4.bin.WIN64/glfw-3.4.bin.WIN64/include)
    set(GLFW_LIB "${CMAKE_SOURCE_DIR}/glfw-3.4.bin.WIN64/glfw-3.4.bin.WIN64/lib-mingw-w64/libglfw3.a")

    # Link Windows-specific system libraries
    target_link_libraries(demo
            glad
            ${GLFW_LIB}
            opengl32
            gdi32
            user32
            kernel32
    )

elseif(APPLE)
    message(STATUS "Configuring for macOS...")

    # GLFW include + lib paths
    include_directories(${CMAKE_SOURCE_DIR}/glfw-3.4.bin.MACOS/include)
    link_directories(${CMAKE_SOURCE_DIR}/glfw-3.4.bin.MACOS/lib-arm64)

    # Link macOS frameworks + dynamic GLFW lib
    target_link_libraries(demo
            glad
            ${CMAKE_SOURCE_DIR}/glfw-3.4.bin.MACOS/lib-arm64/libglfw.3.dylib
            "-framework OpenGL"
            "-framework Cocoa"
            "-framework IOKit"
            "-framework CoreVideo"
    )
else()
    message(FATAL_ERROR "Unsupported platform: only Windows and macOS are configured.")
endif()

# Copy shader directory to build folder (for both OS)
add_custom_command(TARGET demo POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_directory
        ${CMAKE_SOURCE_DIR}/shaders
        $<TARGET_FILE_DIR:demo>/shaders
)
