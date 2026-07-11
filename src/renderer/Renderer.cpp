#include <glad/glad.h>

#include <GLFW/glfw3.h>

#include "renderer/Renderer.h"

#include "camera/Camera.h"
#include "core/Window.h"
#include "geometry/MeshFactory.h"
#include "scene/Scene.h"

#include <imgui.h>
#include <backends/imgui_impl_glfw.h>
#include <backends/imgui_impl_opengl3.h>

#include <algorithm>
#include <chrono>
#include <filesystem>
#include <optional>
#include <stdexcept>

namespace neurovis
{
Renderer::Renderer(Window& window)
    : lastFrameTime_(std::chrono::steady_clock::now())
{
    glfwMakeContextCurrent(window.NativeHandle());

    if (gladLoadGLLoader(reinterpret_cast<GLADloadproc>(glfwGetProcAddress)) == 0)
    {
        throw std::runtime_error("Failed to initialize GLAD");
    }

    glEnable(GL_DEPTH_TEST);
    glDepthFunc(GL_LESS);
    glEnable(GL_MULTISAMPLE);
    glClearColor(clearColor_.r, clearColor_.g, clearColor_.b, clearColor_.a);

    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    ImGui::StyleColorsDark();
    ImGui_ImplGlfw_InitForOpenGL(window.NativeHandle(), true);
    ImGui_ImplOpenGL3_Init("#version 460 core");

    const std::filesystem::path shaderDirectory{"shaders"};
    gridShader_.Load(shaderDirectory / "grid.vert", shaderDirectory / "grid.frag");
    axisShader_.Load(shaderDirectory / "axis.vert", shaderDirectory / "axis.frag");
    sphereShader_.Load(shaderDirectory / "sphere.vert", shaderDirectory / "sphere.frag");

    gridMesh_ = MeshFactory::CreateGrid(100U, 1.0F);
    axisMesh_ = MeshFactory::CreateAxis(6.0F);
    sphereMesh_ = MeshFactory::CreateSphere(32U, 32U);

    sphereMaterial_.color = glm::vec3{0.35F, 0.58F, 1.0F};
}

Renderer::~Renderer()
{
    ImGui_ImplOpenGL3_Shutdown();
    ImGui_ImplGlfw_Shutdown();
    ImGui::DestroyContext();
}

void Renderer::BeginFrame(const Window& window)
{
    UpdateFrameTiming();
    stats_ = RenderStats{};

    const int width = std::max(1, window.FramebufferWidth());
    const int height = std::max(1, window.FramebufferHeight());
    currentAspectRatio_ = window.AspectRatio();

    glViewport(0, 0, width, height);
    glClearColor(clearColor_.r, clearColor_.g, clearColor_.b, clearColor_.a);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    ImGui_ImplOpenGL3_NewFrame();
    ImGui_ImplGlfw_NewFrame();
    ImGui::NewFrame();
}

void Renderer::RenderScene(Scene& scene, const Camera& camera)
{
    const Graph& graph = scene.GetGraph();
    RenderGrid(camera, currentAspectRatio_);
    RenderAxis(camera, currentAspectRatio_);
    RenderPrimitives(graph, camera, currentAspectRatio_);
    RenderDebugUI(camera, scene, graph);
}

void Renderer::EndFrame()
{
    ImGui::Render();
    ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());
}

const RenderStats& Renderer::Stats() const
{
    return stats_;
}

void Renderer::RenderGrid(const Camera& camera, const float aspectRatio)
{
    if (!gridMesh_ || gridMesh_->IsEmpty())
    {
        return;
    }

    gridShader_.Use();
    gridShader_.SetMat4("uView", camera.ViewMatrix());
    gridShader_.SetMat4("uProjection", camera.ProjectionMatrix(aspectRatio));

    glLineWidth(1.0F);
    gridMesh_->Draw();
    ++stats_.drawCalls;
}

void Renderer::RenderAxis(const Camera& camera, const float aspectRatio)
{
    if (!axisMesh_ || axisMesh_->IsEmpty())
    {
        return;
    }

    axisShader_.Use();
    axisShader_.SetMat4("uView", camera.ViewMatrix());
    axisShader_.SetMat4("uProjection", camera.ProjectionMatrix(aspectRatio));

    glLineWidth(2.0F);
    axisMesh_->Draw();
    ++stats_.drawCalls;
    glLineWidth(1.0F);
}

void Renderer::RenderPrimitives(const Graph& graph, const Camera& camera, const float aspectRatio)
{
    if (!sphereMesh_ || sphereMesh_->IsEmpty())
    {
        return;
    }

    graphStats_ = graphRenderer_.RenderGraph(
        graph,
        camera,
        aspectRatio,
        primitiveRenderer_,
        *sphereMesh_,
        sphereShader_,
        gridShader_);

    stats_.drawCalls += graphStats_.drawCalls;
    stats_.triangleCount += graphStats_.triangleCount;
}

void Renderer::RenderDebugUI(const Camera& camera, Scene& scene, const Graph& graph)
{
    ImGui::Begin("NeuroVis3D Debug");
    const char* demoNames[] = {"MLP", "CNN", "DendroNN"};
    int activeDemo = static_cast<int>(scene.ActiveDemo());
    if (ImGui::Combo("Scene", &activeDemo, demoNames, IM_ARRAYSIZE(demoNames)))
    {
        scene.SetActiveDemo(static_cast<DemoScene>(activeDemo));
    }
    ImGui::Separator();
    ImGui::Text("FPS: %.1f", fps_);
    ImGui::Text("Frame Time: %.3f ms", frameTimeMs_);
    ImGui::Separator();
    ImGui::Text("Draw Calls: %u", stats_.drawCalls);
    ImGui::Text("Triangle Count: %u", stats_.triangleCount);
    ImGui::Separator();
    ImGui::Text("Node Count: %zu", graph.NodeCount());
    ImGui::Text("Edge Count: %zu", graph.EdgeCount());
    ImGui::Text("Rendered Nodes: %u", graphStats_.renderedNodes);
    ImGui::Text("Rendered Edges: %u", graphStats_.renderedEdges);
    const std::optional<std::uint32_t> selectedNode = graph.SelectedNodeId();
    if (selectedNode.has_value())
    {
        ImGui::Text("Selected Node: %u", *selectedNode);
    }
    else
    {
        ImGui::TextUnformatted("Selected Node: none");
    }
    ImGui::Separator();
    const glm::vec3& position = camera.Position();
    const glm::vec3& target = camera.Target();
    ImGui::Text("Camera Position: %.2f, %.2f, %.2f", position.x, position.y, position.z);
    ImGui::Text("Camera Target: %.2f, %.2f, %.2f", target.x, target.y, target.z);
    ImGui::Text("Camera Distance: %.2f", camera.Distance());
    ImGui::End();
}

void Renderer::UpdateFrameTiming()
{
    const auto now = std::chrono::steady_clock::now();
    const std::chrono::duration<float> delta = now - lastFrameTime_;
    lastFrameTime_ = now;

    const float deltaSeconds = std::max(delta.count(), 0.000001F);
    frameTimeMs_ = deltaSeconds * 1000.0F;
    fps_ = 1.0F / deltaSeconds;
}
}
