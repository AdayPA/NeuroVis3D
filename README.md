# NeuroVis3D

NeuroVis3D is a graph-oriented scientific 3D visualization framework for neural networks, computational graphs, evolved artificial neurons, and dendritic computation.

It is not a game engine. Its architecture is built around graphs as the central data model, with rendering treated as a visualization layer over research data.

## Version

Current milestone: `v0.1.0`

Implemented:

- GLFW window creation
- OpenGL 4.6 Core Profile context
- GLAD initialization
- Background clear render loop
- Compileable graph, neural, geometry, picking, renderer, camera, and debug skeletons

## Dependencies

NeuroVis3D uses CPM.cmake to download and configure project dependencies at CMake configure time.

CPM-managed dependencies:

- GLFW `3.4`, built as a static library
- GLM `1.0.1`
- GLAD `0.1.36`, generated for OpenGL `4.6` Core Profile
- Dear ImGui `1.91.9b`, including GLFW and OpenGL3 backends

Required system tools:

- CMake `3.22+`
- A C++20 compiler
- OpenGL development libraries and a working graphics driver

No system GLAD, GLFW, GLM, or Dear ImGui package is required.

## Build

```bash
mkdir build
cd build
cmake ..
cmake --build . -j
```

## Run

```bash
./NeuroVis3D
```

Press `Esc` or close the window to exit.

## Controls

Milestone 1 opens a window only.

Planned for Milestone 2:

- Left mouse: orbit
- Middle mouse: pan
- Mouse wheel: zoom

## Architecture

The application owns four top-level systems:

- `Window`: GLFW window, input state, framebuffer size, buffer swap, and event polling
- `Renderer`: OpenGL initialization and frame rendering
- `Scene`: graph-backed scene data
- `Camera`: orbit camera state and matrices

The main loop is intentionally simple:

```cpp
while (window.IsOpen())
{
    PollEvents();
    Update();
    Render();
    SwapBuffers();
}
```

OpenGL calls are restricted to renderer and geometry code. Scene, graph, neural, camera, and picking modules remain rendering-API independent.

## Graph Orientation

NeuroVis3D treats neural networks, computational graphs, ONNX graphs, Torch FX graphs, evolved neurons, dendritic trees, and signal propagation systems as graph data first.

The `graph` module provides the core node/edge data model. The `neural` module composes graph primitives instead of inheriting from them, which keeps biological or ML-specific concepts independent from rendering and layout concerns.

## Roadmap

- `v0.1.1`: orbital camera
- `v0.1.2`: procedural grid and XYZ axes
- `v0.1.3`: procedural sphere
- `v0.1.4`: Dear ImGui debug UI
- `v0.2.x`: graph nodes, edges, and graph renderer
- `v0.3.x`: MLP visualization
- `v0.4.x`: ONNX loading
- `v0.5.x`: signal propagation animation
- `v0.6.x`: dendritic visualization
- `v0.7.x`: operation trees
- `v1.0`: DendroNN visualization foundation
