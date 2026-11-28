# Perlin Noise

Ken Perlin's improved noise algorithm coded in C++, with octaves, and shown as a grayscale grid using OpenGL.

## Requirements
- [CMake](https://cmake.org/download/) >= 3.28.1
- [vcpkg](https://vcpkg.io/en/getting-started)
- A C++20 compiler

## Run program
I recommend using VSCode integrated with cmake and vcpkg. Once it is set up running `vcpkg install` should install all other needed dependencies `glfw3 / glad / glm` depending your OS.
Executing `CMake: Build` on VSCode should be generating executable file under `build` folder.

From a terminal:
```
cmake --preset default
cmake --build build
./build/Perlin-noise
```
Run it from the repository root so the `shaders` folder is found.

![Perlin Noise Exec](images/perlin.png)