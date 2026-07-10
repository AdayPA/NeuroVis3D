#include "renderer/GraphRenderer.h"

#include "camera/Camera.h"
#include "graph/Graph.h"

namespace neurovis
{
void GraphRenderer::RenderGraph(const Graph& graph, const Camera& camera)
{
    RenderNodes(graph, camera);
    RenderEdges(graph, camera);
}

void GraphRenderer::RenderNodes(const Graph& graph, const Camera& camera)
{
    (void)graph;
    (void)camera;
}

void GraphRenderer::RenderEdges(const Graph& graph, const Camera& camera)
{
    (void)graph;
    (void)camera;
}
}
