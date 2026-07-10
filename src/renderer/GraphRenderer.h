#pragma once

namespace neurovis
{
class Camera;
class Graph;

class GraphRenderer final
{
public:
    GraphRenderer() = default;
    ~GraphRenderer() = default;

    GraphRenderer(const GraphRenderer&) = delete;
    GraphRenderer& operator=(const GraphRenderer&) = delete;
    GraphRenderer(GraphRenderer&&) = delete;
    GraphRenderer& operator=(GraphRenderer&&) = delete;

    void RenderGraph(const Graph& graph, const Camera& camera);

private:
    void RenderNodes(const Graph& graph, const Camera& camera);
    void RenderEdges(const Graph& graph, const Camera& camera);
};
}
