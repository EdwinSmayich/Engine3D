cmake_minimum_required(VERSION 4.5)
project(Engine3D LANGUAGES C CXX)

if (NOT CMAKE_GENERATOR STREQUAL "Ninja")
    message(FATAL_ERROR "Use the single-config Ninja generator (cmake --preset debug).")
endif ()
if (NOT CMAKE_CXX_COMPILER_ID STREQUAL "Clang")
    message(FATAL_ERROR "Use LLVM Clang with a fresh build directory (cmake --preset debug).")
endif ()

list(PREPEND CMAKE_MODULE_PATH "${CMAKE_CURRENT_SOURCE_DIR}/cmake")
include(StrictCompileOptions)
include(Sanitizers)
include(QualityChecks)

# Keep the runtime consistent across Engine3D and every static dependency.
if (ENGINE_ENABLE_SANITIZERS AND CMAKE_CXX_COMPILER_FRONTEND_VARIANT STREQUAL "MSVC")
    set(CMAKE_MSVC_RUNTIME_LIBRARY MultiThreadedDLL)
    set(CMAKE_MSVC_RUNTIME_CHECKS "")
endif ()

find_package(OpenGL REQUIRED)
include(Dependencies)

set(ENGINE_SOURCES
        External/imgui/ImGuizmo.h

        Source/Main.cpp

        Source/Core/Application.h
        Source/Core/Application.cpp
        Source/Core/AppContext.h
        Source/Core/AppContext.cpp
        Source/Core/Window.h
        Source/Core/Window.cpp
        Source/Core/GlfwContext.h
        Source/Core/GlfwContext.cpp
        Source/Core/Light.h
        Source/Core/Materials.h
        Source/Core/SceneObject.h
        Source/Core/ImGuiLayer.h
        Source/Core/ImGuiLayer.cpp

        Source/Input/Input.h
        Source/Input/Input.cpp

        Source/Math/Math.h
        Source/Math/Math.cpp
        Source/Math/Transform.h
        Source/Math/Transform.cpp

        Source/Renderer/Renderer.h
        Source/Renderer/Renderer.cpp
        Source/Renderer/Shader/Shader.h
        Source/Renderer/Shader/Shader.cpp
        Source/Renderer/Texture/LoadTexture.h

        Source/Scene/Camera/Camera.h
        Source/Scene/Camera/Camera.cpp
        Source/Scene/Model/Mesh.h
        Source/Scene/Model/Mesh.cpp
        Source/Scene/Model/Model.h
        Source/Scene/Model/Model.cpp
)

add_executable(Engine3D ${ENGINE_SOURCES})
set_target_properties(Engine3D PROPERTIES
        CXX_STANDARD 23
        CXX_STANDARD_REQUIRED YES
        CXX_EXTENSIONS NO
        CXX_SCAN_FOR_MODULES OFF
        EXPORT_COMPILE_COMMANDS ON
        RUNTIME_OUTPUT_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/bin"
)
target_include_directories(Engine3D PRIVATE Source)
target_link_libraries(Engine3D PRIVATE glfw glad glm::glm imgui assimp stbi OpenGL::GL)
target_compile_definitions(Engine3D PRIVATE
        SHADER_DIR="Assets/Shaders/"
        TEXTURE_DIR="Assets/Textures/"
        MODEL_DIR="Assets/Models/"
        GLM_ENABLE_EXPERIMENTAL
)

engine_enable_strict_options(Engine3D)
engine_enable_sanitizers(Engine3D)
engine_add_quality_checks(Engine3D ${ENGINE_SOURCES})

# Run even when only GLSL or another asset changed.
add_custom_target(CopyAssets
        COMMAND "${CMAKE_COMMAND}" -E copy_directory_if_different
        "${CMAKE_CURRENT_SOURCE_DIR}/Assets" "$<TARGET_FILE_DIR:Engine3D>/Assets"
        COMMENT "Updating Engine3D assets"
        VERBATIM
)
add_dependencies(Engine3D CopyAssets)
