#include <glad/glad.h>

#include <GLFW/glfw3.h>

#include "renderer/Renderer.h"

#include "camera/Camera.h"
#include "core/Window.h"
#include "scene/Scene.h"

#include <algorithm>
#include <stdexcept>

namespace neurovis
{
Renderer::Renderer(Window& window)
{
    glfwMakeContextCurrent(window.NativeHandle());

    if (gladLoadGLLoader(reinterpret_cast<GLADloadproc>(glfwGetProcAddress)) == 0)
    {
        throw std::runtime_error("Failed to initialize GLAD");
    }

    glEnable(GL_DEPTH_TEST);
    glDepthFunc(GL_LESS);
    glClearColor(clearColor_.r, clearColor_.g, clearColor_.b, clearColor_.a);
}

Renderer::~Renderer() = default;

void Renderer::BeginFrame(const Window& window)
{
    stats_ = RenderStats{};

    const int width = std::max(1, window.FramebufferWidth());
    const int height = std::max(1, window.FramebufferHeight());

    glViewport(0, 0, width, height);
    glClearColor(clearColor_.r, clearColor_.g, clearColor_.b, clearColor_.a);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
}

void Renderer::RenderScene(const Scene& scene, const Camera& camera)
{
    graphRenderer_.RenderGraph(scene.GetGraph(), camera);
}

void Renderer::EndFrame()
{
}

const RenderStats& Renderer::Stats() const
{
    return stats_;
}
}
