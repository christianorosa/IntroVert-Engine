# Blue Fruit Project

**Blue Fruit** is a custom C++ game engine developed from the ground up, focused on rendering, game systems, engine architecture, and editor tooling. The project aims to provide a dedicated foundation for building 2D and 3D games without relying on third-party game engine frameworks.

The engine is currently under active development, with an emphasis on understanding and implementing the core technologies behind a game engine.

## Overview

Blue Fruit is designed to evolve into a modular game engine with its own rendering pipeline, runtime systems, and development tools.

Current development focuses on:

- Core engine architecture and initialization.
- Native Windows window management.
- OpenGL rendering.
- Dear ImGui integration for editor tooling.
- Separation of engine systems into independent modules.

## Technologies

| Technology | Purpose |
|---|---|
| C++ | Core engine development |
| OpenGL 3.3 Core | Graphics rendering |
| GLAD | OpenGL function loading |
| Dear ImGui | Immediate-mode GUI and editor interface |
| Win32 API | Native Windows window and event management |
| Visual Studio | Development environment |

## Current Features

- Custom Win32 window creation and event handling.
- OpenGL 3.3 Core context initialization.
- Basic OpenGL rendering, including a test triangle.
- Dear ImGui initialization and interactive demo interface.
- Modular separation of core engine, graphics, input, timing, and window systems.

## Project Goals

The long-term goal is to develop a custom 2D and 3D game engine with:

- A modular and maintainable engine architecture.
- A dedicated editor interface.
- Scene management and entity organization.
- Rendering systems for 2D and 3D environments.
- Input, timing, and runtime game systems.
- Development tools integrated directly into the engine.

These are development goals, not a claim that all systems are currently implemented.

## Building

Blue Fruit is currently developed for Windows using Visual Studio.

To build the project:

1. Clone or download this repository.
2. Open `blue-fruit.slnx` in Visual Studio.
3. Select the `Debug` or `Release` configuration and the `x64` platform.
4. Build and run the `blue-fruit` project.

The project requires a compatible Windows development environment and the dependencies included or configured in the repository.

## Project Status

**Early development — experimental engine foundation.**

The current focus is establishing the engine's core systems and integrating the rendering and GUI foundations needed for future editor development.

Features and architecture may change as development progresses.

## License

The project's license has not yet been specified. Third-party dependencies remain subject to their respective licenses.
