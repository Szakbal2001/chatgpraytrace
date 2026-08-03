# ChatGPRayTrace

A Visual Studio 2022 C++20 Win32 CPU ray tracer. The application renders into a 32-bit framebuffer and displays it with GDI via `StretchDIBits`; it does not require any external libraries.

## Features

- Spheres and a checker plane
- Lambert diffuse and Phong specular lighting
- Hard shadows from point lights
- Recursive reflections
- Multithreaded CPU rendering with `std::thread`
- WASD camera movement with automatic re-rendering

## Build

Open `ChatGPRayTrace.sln` in Visual Studio 2022 and build either `Debug|x64` or `Release|x64`.
