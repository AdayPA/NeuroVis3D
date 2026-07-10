cmake_minimum_required(VERSION 3.22)

project(NeuroVis3D
    VERSION 0.1.0
    DESCRIPTION "Graph-oriented scientific 3D visualization framework for neural networks"
    LANGUAGES C CXX
)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_POLICY_VERSION_MINIMUM 3.5)

set(CPM_USE_LOCAL_PACKAGES OFF CACHE BOOL "Always use CPM-managed dependencies for NeuroVis3D" FORCE)
set(CPM_DOWNLOAD_ALL ON CACHE BOOL "Download all CPM dependencies during configure" FORCE)
include(cmake/CPM.cmake)

find_package(OpenGL REQUIRED)

CPMAddPackage(
    NAME glfw
    GITHUB_REPOSITORY glfw/glfw
    GIT_TAG 3.4
    OPTIONS
        "GLFW_BUILD_DOCS OFF"
        "GLFW_BUILD_TESTS OFF"
        "GLFW_BUILD_EXAMPLES OFF"
        "GLFW_INSTALL OFF"
        "BUILD_SHARED_LIBS OFF"
)

CPMAddPackage(
    NAME glm
    GITHUB_REPOSITORY g-truc/glm
    GIT_TAG 1.0.1
    DOWNLOAD_ONLY YES
)

if(glm_ADDED AND NOT TARGET glm)
    add_library(glm INTERFACE)
    target_include_directories(glm INTERFACE ${glm_SOURCE_DIR})
endif()

if(TARGET glm AND NOT TARGET glm::glm)
    add_library(glm::glm ALIAS glm)
endif()

CPMAddPackage(
    NAME glad
    GITHUB_REPOSITORY Dav1dde/glad
    GIT_TAG v0.1.36
    DOWNLOAD_ONLY YES
)

find_package(Python3 REQUIRED COMPONENTS Interpreter)

set(NEUROVIS_GLAD_OUTPUT_DIR ${CMAKE_BINARY_DIR}/generated/glad)
set(NEUROVIS_GLAD_GENERATED_INCLUDE ${NEUROVIS_GLAD_OUTPUT_DIR}/include)
set(NEUROVIS_GLAD_SOURCE ${NEUROVIS_GLAD_OUTPUT_DIR}/src/glad.c)
set(NEUROVIS_GLAD_HEADER ${NEUROVIS_GLAD_GENERATED_INCLUDE}/glad/glad.h)
set(NEUROVIS_GLAD_KHR_HEADER ${NEUROVIS_GLAD_GENERATED_INCLUDE}/KHR/khrplatform.h)

add_custom_command(
    OUTPUT
        ${NEUROVIS_GLAD_SOURCE}
        ${NEUROVIS_GLAD_HEADER}
        ${NEUROVIS_GLAD_KHR_HEADER}
    COMMAND
        ${CMAKE_COMMAND} -E env PYTHONWARNINGS=ignore::UserWarning
        ${Python3_EXECUTABLE} -m glad
            --profile=core
            --api=gl=4.6
            --generator=c
            --spec=gl
            --extensions=
            --out-path=${NEUROVIS_GLAD_OUTPUT_DIR}
            --reproducible
    WORKING_DIRECTORY ${glad_SOURCE_DIR}
    COMMENT "Generating GLAD OpenGL 4.6 Core loader"
    VERBATIM
)

set_source_files_properties(
    ${NEUROVIS_GLAD_SOURCE}
    ${NEUROVIS_GLAD_HEADER}
    ${NEUROVIS_GLAD_KHR_HEADER}
    PROPERTIES GENERATED TRUE
)

add_library(glad STATIC ${NEUROVIS_GLAD_SOURCE})
target_include_directories(glad PUBLIC ${NEUROVIS_GLAD_GENERATED_INCLUDE})
target_link_libraries(glad PUBLIC ${CMAKE_DL_LIBS})

CPMAddPackage(
    NAME imgui
    GITHUB_REPOSITORY ocornut/imgui
    GIT_TAG v1.91.9b
    DOWNLOAD_ONLY YES
)

if(imgui_ADDED AND NOT TARGET imgui)
    add_library(imgui STATIC
        ${imgui_SOURCE_DIR}/imgui.cpp
        ${imgui_SOURCE_DIR}/imgui_draw.cpp
        ${imgui_SOURCE_DIR}/imgui_widgets.cpp
        ${imgui_SOURCE_DIR}/imgui_tables.cpp
        ${imgui_SOURCE_DIR}/backends/imgui_impl_glfw.cpp
        ${imgui_SOURCE_DIR}/backends/imgui_impl_opengl3.cpp
    )

    target_include_directories(imgui
        PUBLIC
            ${imgui_SOURCE_DIR}
            ${imgui_SOURCE_DIR}/backends
    )

    target_compile_definitions(imgui
        PUBLIC
            IMGUI_IMPL_OPENGL_LOADER_GLAD
    )

    target_link_libraries(imgui
        PUBLIC
            glfw
            glad
    )

    add_dependencies(imgui glad)
endif()

if(TARGET imgui AND NOT TARGET imgui::imgui)
    add_library(imgui::imgui ALIAS imgui)
endif()

set(NEUROVIS_SOURCES
    src/main.cpp
    src/core/Application.cpp
    src/core/Window.cpp
    src/renderer/Renderer.cpp
    src/renderer/Shader.cpp
    src/renderer/GraphRenderer.cpp
    src/camera/Camera.cpp
    src/geometry/Mesh.cpp
    src/geometry/MeshFactory.cpp
    src/geometry/SphereMesh.cpp
    src/geometry/GridMesh.cpp
    src/geometry/AxisMesh.cpp
    src/geometry/LineMesh.cpp
    src/scene/Scene.cpp
    src/graph/Graph.cpp
    src/graph/GraphLayout.cpp
    src/neural/Network.cpp
    src/neural/Neuron.cpp
    src/neural/Synapse.cpp
    src/neural/Dendrite.cpp
    src/neural/OperationNode.cpp
    src/picking/Raycaster.cpp
    src/debug/FPSCounter.cpp
    src/debug/Profiler.cpp
)

add_executable(NeuroVis3D ${NEUROVIS_SOURCES})

target_include_directories(NeuroVis3D
    PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}/src
        ${CMAKE_CURRENT_SOURCE_DIR}/include
)

target_link_libraries(NeuroVis3D
    PRIVATE
        OpenGL::GL
        glfw
        glad
        glm::glm
        imgui::imgui
)

target_compile_definitions(NeuroVis3D PRIVATE GLFW_INCLUDE_NONE)

if(MSVC)
    target_compile_options(NeuroVis3D PRIVATE /W4 /permissive-)
else()
    target_compile_options(NeuroVis3D PRIVATE -Wall -Wextra -Wpedantic)
endif()

add_custom_command(TARGET NeuroVis3D POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
        ${CMAKE_CURRENT_SOURCE_DIR}/shaders
        $<TARGET_FILE_DIR:NeuroVis3D>/shaders
)
