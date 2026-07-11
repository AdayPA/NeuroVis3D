#pragma once

#include "geometry/Mesh.h"
#include "renderer/GraphRenderer.h"
#include "renderer/Material.h"
#include "renderer/PrimitiveRenderer.h"
#include "renderer/Shader.h"

#include <glm/vec4.hpp>

#include <chrono>
#include <cstdint>
#include <memory>

namespace neurovis
{
class Camera;
class Graph;
class Scene;
class Window;

struct RenderStats final
{
    std::uint32_t drawCalls{0};
    std::uint32_t triangleCount{0};
};

class Renderer final
{
public:
    explicit Renderer(Window& window);
    ~Renderer();

    Renderer(const Renderer&) = delete;
    Renderer& operator=(const Renderer&) = delete;
    Renderer(Renderer&&) = delete;
    Renderer& operator=(Renderer&&) = delete;

    void BeginFrame(const Window& window);
    void RenderScene(Scene& scene, const Camera& camera);
    void EndFrame();

    [[nodiscard]] const RenderStats& Stats() const;

private:
    void RenderGrid(const Camera& camera, float aspectRatio);
    void RenderAxis(const Camera& camera, float aspectRatio);
    void RenderGraphCenterGizmo(const glm::vec3& center, const Camera& camera, float aspectRatio);
    void RenderPrimitives(const Graph& graph, const Camera& camera, float aspectRatio);
    void RenderDebugUI(const Camera& camera, Scene& scene, const Graph& graph);
    void ProcessGraphInteraction(Scene& scene, const Camera& camera);
    void ApplyFilters(Scene& scene);
    void UpdateFrameTiming();

    GraphRenderer graphRenderer_;
    PrimitiveRenderer primitiveRenderer_;
    Shader gridShader_;
    Shader axisShader_;
    Shader sphereShader_;
    std::unique_ptr<Mesh> gridMesh_;
    std::unique_ptr<Mesh> axisMesh_;
    std::unique_ptr<Mesh> sphereMesh_;
    Material sphereMaterial_;
    GraphRenderStats graphStats_;
    RenderStats stats_;
    glm::vec4 clearColor_{0.025F, 0.027F, 0.032F, 1.0F};
    std::chrono::steady_clock::time_point lastFrameTime_{};
    float fps_{0.0F};
    float frameTimeMs_{0.0F};
    float currentAspectRatio_{1.0F};
    char searchBuffer_[64]{};
    bool showInspector_{true};
    bool showInputs_{true};
    bool showDense_{true};
    bool showConv_{true};
    bool showPool_{true};
    bool showSoma_{true};
    bool showDendrites_{true};
    bool showOperations_{true};
};
}
