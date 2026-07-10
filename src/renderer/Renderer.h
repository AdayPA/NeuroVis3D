#pragma once

#include "renderer/GraphRenderer.h"

#include <glm/vec4.hpp>

#include <cstdint>

namespace neurovis
{
class Camera;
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
    void RenderScene(const Scene& scene, const Camera& camera);
    void EndFrame();

    [[nodiscard]] const RenderStats& Stats() const;

private:
    GraphRenderer graphRenderer_;
    RenderStats stats_;
    glm::vec4 clearColor_{0.025F, 0.027F, 0.032F, 1.0F};
};
}
