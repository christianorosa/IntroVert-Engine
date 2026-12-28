# IntroVert Engine

IntroVert Engine (formerly Blue Fruit Project) is a custom game engine and editor written in C++17. It is an early development project focused on engine architecture, graphics programming, native Windows systems, and tools programming.

## Current milestone

- Win32 window creation and native event handling.
- OpenGL 3.3 Core context through WGL and GLAD.
- GPU-rendered test triangle (shader program, VAO and VBO).
- Dear ImGui editor integration with Win32 and OpenGL 3 backends.
- Input and timing systems, maths library, virtual file system, and an experimental scene loader.

The current renderer demonstrates a triangle and an ImGui demo window. Scene rendering, a full editor, and a complete 2D/3D engine remain work in progress.

## Architecture

| Directory | Responsibility |
| --- | --- |
| `src/engine/core` | Initialization, main loop, and shutdown |
| `src/engine/graphics` | OpenGL context and rendering |
| `src/engine/window` | Win32 windows and events |
| `src/engine/input`, `src/engine/time` | Input state and frame timing |
| `src/engine/maths`, `src/engine/data` | Vectors, matrices, transforms, archives, VFS, and scene loading |
| `src/editor` | Editor and Dear ImGui integration |
| `src/runtime/game` | Runtime entry point |
| `tests` | Portable maths and scene/VFS smoke test |

The legacy GDI GUI sources are retained for reference and are not linked into the active renderer.

## DevLogs

| Episode | Video |
| --- | --- |
| #01 | [Creating my own C++ Game Engine from scratch — OpenGL and ImGui](https://youtu.be/gsJ3Bk4by4w) |
| #02 | [From GDI to OpenGL and Dear ImGui](https://youtu.be/tkmsdBG31Ag) |
| #03 | [Engine architecture and C++ source code](https://youtu.be/LzU7h6Q0BmQ) |

[YouTube channel](https://www.youtube.com/@christian-orosa) · [LinkedIn](https://www.linkedin.com/in/christian-orosa-gonzalez-developer/)

## Build from a fresh clone

### Windows (full engine)

Prerequisites:

- Visual Studio with Desktop development with C++ (MSVC and Windows SDK).
- CMake 3.24 or newer, Git, and Python 3.12 with pip.
- Internet access for the first dependency download.
- A graphics driver supporting OpenGL 3.3 Core to run the graphical demo.

From a developer PowerShell in the repository:

```powershell
git clone https://github.com/christianorosa/IntroVert-Engine.git
cd IntroVert-Engine
python -m pip install -r requirements-build.txt
cmake -S . -B build -A x64
cmake --build build --config Release --parallel
ctest --test-dir build -C Release --output-on-failure
.\build\Release\blue-fruit.exe
```

With Visual Studio 2022, you can explicitly select the generator with `cmake -S . -B build -G "Visual Studio 17 2022" -A x64`. CMake generates the Visual Studio projects in `build/`; the old root solution was tied to the original local project layout and is not the supported build entry point. You can also open the repository folder in Visual Studio as a CMake project.

The graphical demo does not include game assets. Optional scene and archive files are not required to render the test triangle.

### Linux (portable modules only)

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --parallel
ctest --test-dir build --output-on-failure
```

The Win32/OpenGL application is not supported on Linux at this stage. The portable test exercises vector maths, VFS mounting, and basic scene parsing.

## Dependencies and licenses

The engine source is licensed under the [MIT License](LICENSE). CMake downloads pinned versions of the following libraries on Windows:

| Dependency | Pinned version | Purpose |
| --- | --- | --- |
| [GLAD](https://github.com/Dav1dde/glad/tree/v2.0.8) | 2.0.8 | OpenGL 3.3 function loader generation |
| [Dear ImGui](https://github.com/ocornut/imgui/tree/v1.91.9b) | 1.91.9b | Immediate-mode editor GUI |
| [Jinja2](https://pypi.org/project/Jinja2/3.1.6/) / [MarkupSafe](https://pypi.org/project/MarkupSafe/3.0.2/) | 3.1.6 / 3.0.2 | Build-time Python dependencies for GLAD |

See [third-party notices](THIRD_PARTY_NOTICES.md) for license details. The Windows SDK and system OpenGL library are provided by the development environment.

## Development branches

- `main`: stable foundation (v0.2.0).
- [`v0.3.0-introvert`](https://github.com/christianorosa/IntroVert-Engine/tree/v0.3.0-introvert): active development of the engine and editor.

## Status

Experimental foundation, actively developed. Build checks do not replace testing the rendered output on a physical GPU.
