# CS271 - Assignment 1: Two Triangles

OpenGL project that renders two triangles with separate shader programs.

## Prerequisites

- CMake 3.27 or higher
- MinGW-w64 (for Windows) or appropriate C++ compiler
- OpenGL 4.1 support

## Project Structure

```
cs-graphics-assignment/
├── CMakeLists.txt
├── main.cpp
├── include/
│   └── shaderprogram.h
├── src/
│   └── shaderprogram.cpp
├── glad/
│   ├── include/
│   │   └── glad/glad.h
│   └── src/
│       └── glad.c
├── shaders/
│   ├── vertex.vert
│   ├── fragment_red.frag
│   └── fragment_green.frag
└── glfw-3.4.bin.WIN64/  (needs to be downloaded)
```

## Setup Instructions

1. **Clone the repository**
   ```bash
   git clone [repository-url]
   cd cs-graphics-assignment
   ```

2. **Download GLFW**
   - Go to https://www.glfw.org/download.html
   - Download "Windows pre-compiled binaries" (64-bit)
   - Extract the zip file
   - Rename the extracted folder to `glfw-3.4.bin.WIN64`
   - Place it in the project root directory
   - Make sure it contains `lib-mingw-w64/libglfw3.a`

3. **Build the project**
   ```bash
   mkdir cmake-build-debug
   cd cmake-build-debug
   cmake .. -G "MinGW Makefiles"
   cmake --build .
   ```

4. **Run the executable**
   ```bash
   ./CGProject.exe
   ```

## Controls

- **ESC** - Close the window

## Output

The program displays:
- A red triangle on the left side
- A green triangle on the right side

## Troubleshooting

- If you get "libglfw3.a not found" error, check that GLFW is in the correct folder structure
- If shaders fail to load, ensure the shaders folder is in the same directory as the executable
- For Visual Studio users, modify CMakeLists.txt to use `lib-vc2022` instead of `lib-mingw-w64`

## Dependencies

- GLFW 3.4 (download required)
- GLAD (included in repository)
- OpenGL 4.1