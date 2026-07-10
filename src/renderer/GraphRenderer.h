#pragma once

#include "renderer/PrimitiveRenderer.h"

#include <cstdint>

namespace neurovis
{
class Camera;
class Graph;
class Mesh;
class Shader;

struct GraphRenderStats final
{
    std::uint32_t drawCalls{0};
    std::uint32_t triangleCount{0};
    std::uint32_t renderedNodes{0};
    std::uint32_t renderedEdges{0};
};

class GraphRenderer final
{
public:
    GraphRenderer() = default;
    ~GraphRenderer() = default;

    GraphRenderer(const GraphRenderer&) = delete;
    GraphRenderer& operator=(const GraphRenderer&) = delete;
    GraphRenderer(GraphRenderer&&) = delete;
    GraphRenderer& operator=(GraphRenderer&&) = delete;

    [[nodiscard]] GraphRenderStats RenderGraph(const Graph& graph,
                                               const Camera& camera,
                                               float aspectRatio,
                                               const PrimitiveRenderer& primitiveRenderer,
                                               const Mesh& nodeMesh,
                                               const Shader& nodeShader,
                                               const Shader& edgeShader) const;

private:
    [[nodiscard]] GraphRenderStats RenderNodes(const Graph& graph,
                                               const Camera& camera,
                                               float aspectRatio,
                                               const PrimitiveRenderer& primitiveRenderer,
                                               const Mesh& nodeMesh,
                                               const Shader& nodeShader) const;

    [[nodiscard]] GraphRenderStats RenderEdges(const Graph& graph,
                                               const Camera& camera,
                                               float aspectRatio,
                                               const PrimitiveRenderer& primitiveRenderer,
                                               const Shader& edgeShader) const;
};
}
