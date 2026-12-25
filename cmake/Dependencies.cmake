include_guard(GLOBAL)

block()
    # Older vendored projects still declare compatibility with CMake < 3.10.
    set(CMAKE_POLICY_VERSION_MINIMUM 3.10)
    set(CMAKE_POLICY_DEFAULT_CMP0077 NEW)
    set(BUILD_SHARED_LIBS OFF)
    set(GLFW_BUILD_DOCS OFF)
    set(GLFW_BUILD_TESTS OFF)
    set(GLFW_BUILD_EXAMPLES OFF)
    set(GLFW_INSTALL OFF)
    add_subdirectory(External/glfw EXCLUDE_FROM_ALL SYSTEM)

    set(GLM_BUILD_TESTS OFF)
    set(GLM_BUILD_INSTALL OFF)
    add_subdirectory(External/glm EXCLUDE_FROM_ALL SYSTEM)

    set(ASSIMP_BUILD_TESTS OFF)
    set(ASSIMP_BUILD_ASSIMP_TOOLS OFF)
    set(ASSIMP_INSTALL OFF)
    set(ASSIMP_WARNINGS_AS_ERRORS OFF)
    set(ASSIMP_BUILD_ZLIB ON)
    set(ASSIMP_BUILD_ALL_IMPORTERS_BY_DEFAULT OFF)
    set(ASSIMP_BUILD_OBJ_IMPORTER ON)
    set(ASSIMP_BUILD_FBX_IMPORTER ON)
    set(ASSIMP_BUILD_GLTF_IMPORTER ON)
    set(ASSIMP_BUILD_ALL_EXPORTERS_BY_DEFAULT OFF)
    add_subdirectory(External/assimp EXCLUDE_FROM_ALL SYSTEM)
endblock()

add_library(glad STATIC External/glad/src/glad.c)
target_include_directories(glad SYSTEM PUBLIC External/glad/include)
target_link_libraries(glad PRIVATE ${CMAKE_DL_LIBS})

add_library(imgui STATIC
    External/imgui/imgui.cpp
    External/imgui/imgui_draw.cpp
    External/imgui/imgui_tables.cpp
    External/imgui/imgui_widgets.cpp
    External/imgui/imgui_demo.cpp
    External/imgui/ImGuizmo.cpp
    External/imgui/backends/imgui_impl_glfw.cpp
    External/imgui/backends/imgui_impl_opengl3.cpp
)
target_include_directories(imgui SYSTEM PUBLIC External/imgui External/imgui/backends)
target_link_libraries(imgui PUBLIC glfw glad PRIVATE OpenGL::GL ${CMAKE_DL_LIBS})

add_library(stbi STATIC External/stbi/std_image.cpp)
target_include_directories(stbi SYSTEM PUBLIC External/stbi)

# Keep third-party implementation warnings separate from Engine3D diagnostics.
foreach(dependency IN ITEMS assimp zlibstatic)
    if(TARGET ${dependency})
        get_target_property(kind ${dependency} TYPE)
        if(kind STREQUAL "INTERFACE_LIBRARY")
            continue()
        endif()
        if(CMAKE_CXX_COMPILER_FRONTEND_VARIANT STREQUAL "MSVC")
            target_compile_options(${dependency} PRIVATE /w)
        else()
            target_compile_options(${dependency} PRIVATE -w)
        endif()
    endif()
endforeach()
