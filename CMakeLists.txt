cmake_minimum_required(VERSION 3.24)
project(IntroVert VERSION 0.3.0 LANGUAGES C CXX)

include(CTest)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Platform-independent foundation; also builds and tests on Linux.
add_library(introvert_model STATIC
    src/engine/data/src/archive.cpp
    src/engine/data/src/endian.cpp
    src/engine/data/src/file.cpp
    src/engine/data/src/sceneLoader.cpp
    src/engine/data/src/virtualFileSystem.cpp
    src/engine/maths/src/BoundingBox.cpp
    src/engine/maths/src/BoundingSphere.cpp
    src/engine/maths/src/Camera.cpp
    src/engine/maths/src/Matrix.cpp
    src/engine/maths/src/OBB.cpp
    src/engine/maths/src/Plane.cpp
    src/engine/maths/src/Quaternion.cpp
    src/engine/maths/src/Ray.cpp
    src/engine/maths/src/Transform.cpp
    src/engine/maths/src/Vector3D.cpp
    src/editor/src/editorMain.cpp
    src/editor/src/editorCamera.cpp
)
target_include_directories(introvert_model PUBLIC src)
if(MSVC)
    target_compile_options(introvert_model PRIVATE /utf-8 /W3)
    target_compile_definitions(introvert_model PRIVATE _CRT_SECURE_NO_WARNINGS)
endif()

if(BUILD_TESTING)
    add_executable(introvert_smoke tests/portable_smoke.cpp)
    target_link_libraries(introvert_smoke PRIVATE introvert_model)
    add_test(NAME introvert_smoke COMMAND introvert_smoke)
endif()

# The renderer and native editor currently use Win32 and WGL.
if(WIN32)
    include(FetchContent)
    find_package(Python COMPONENTS Interpreter REQUIRED)
    FetchContent_Declare(glad
        GIT_REPOSITORY https://github.com/Dav1dde/glad.git
        GIT_TAG 73db193f853e2ee079bf3ca8a64aa2eaf6459043 # v2.0.8
        SOURCE_SUBDIR cmake
    )
    FetchContent_Declare(imgui
        GIT_REPOSITORY https://github.com/ocornut/imgui.git
        GIT_TAG 4806a1924ff6181180bf5e4b8b79ab4394118875 # v1.91.9b-docking
    )
    FetchContent_MakeAvailable(glad imgui)
    glad_add_library(introvert_glad STATIC REPRODUCIBLE API gl:core=3.3 EXTENSIONS NONE)

    add_library(introvert_imgui STATIC
        ${imgui_SOURCE_DIR}/imgui.cpp
        ${imgui_SOURCE_DIR}/imgui_draw.cpp
        ${imgui_SOURCE_DIR}/imgui_tables.cpp
        ${imgui_SOURCE_DIR}/imgui_widgets.cpp
        ${imgui_SOURCE_DIR}/imgui_demo.cpp
        ${imgui_SOURCE_DIR}/backends/imgui_impl_win32.cpp
        ${imgui_SOURCE_DIR}/backends/imgui_impl_opengl3.cpp
    )
    target_include_directories(introvert_imgui PUBLIC ${imgui_SOURCE_DIR})
    target_link_libraries(introvert_imgui PUBLIC user32 gdi32 dwmapi imm32 opengl32)
    target_compile_definitions(introvert_imgui PRIVATE WIN32_LEAN_AND_MEAN NOMINMAX)

    # Legacy GDI UI sources remain for reference; Dear ImGui is the active backend.
    add_executable(IntroVert
        src/editor/src/editorApp.cpp
        src/engine/core/src/core.cpp
        src/editor/src/editor.cpp
        src/editor/panels/src/sceneHierarchyPanel.cpp
        src/editor/panels/src/inspectorPanel.cpp
        src/editor/panels/src/viewportPanel.cpp
        src/engine/graphics/framebuffer.cpp
        src/engine/graphics/sceneRenderer.cpp
        src/engine/graphics/graphics.cpp
        src/engine/input/src/input.cpp
        src/engine/time/src/timeWin.cpp
        src/engine/window/src/thewindow.cpp
        src/editor/gui/src/imguiLayer.cpp
    )
    target_link_libraries(IntroVert PRIVATE introvert_model introvert_glad introvert_imgui opengl32 user32 gdi32)
    target_compile_definitions(IntroVert PRIVATE WIN32_LEAN_AND_MEAN NOMINMAX UNICODE _UNICODE)
    if(MSVC)
        target_compile_options(IntroVert PRIVATE /utf-8 /W3)
        set_property(DIRECTORY PROPERTY VS_STARTUP_PROJECT IntroVert)
    endif()
else()
    message(STATUS "Non-Windows build: only portable maths/data and smoke tests are available.")
endif()
