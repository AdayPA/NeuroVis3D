#include "renderer/GraphRenderer.h"

#include "camera/Camera.h"
#include "graph/Graph.h"
#include "renderer/Material.h"
#include "renderer/Shader.h"

#include <glm/gtc/matrix_transform.hpp>

namespace neurovis
{
GraphRenderStats GraphRenderer::RenderGraph(const Graph& graph,
                                            const Camera& camera,
                                            const float aspectRatio,
                                            const PrimitiveRenderer& primitiveRenderer,
                                            const Mesh& nodeMesh,
                                            const Shader& nodeShader,
                                            const Shader& edgeShader) const
{
    GraphRenderStats stats;

    const GraphRenderStats edgeStats = RenderEdges(graph, camera, aspectRatio, primitiveRenderer, edgeShader);
    const GraphRenderStats nodeStats = RenderNodes(graph, camera, aspectRatio, primitiveRenderer, nodeMesh, nodeShader);

    stats.drawCalls = edgeStats.drawCalls + nodeStats.drawCalls;
    stats.triangleCount = edgeStats.triangleCount + nodeStats.triangleCount;
    stats.renderedEdges = edgeStats.renderedEdges;
    stats.renderedNodes = nodeStats.renderedNodes;

    for (const Node& node : graph.Nodes())
    {
        if (!node.visible || !node.childGraph)
        {
            continue;
        }

        const GraphRenderStats childStats = RenderGraph(
            *node.childGraph,
            camera,
            aspectRatio,
            primitiveRenderer,
            nodeMesh,
            nodeShader,
            edgeShader);

        stats.drawCalls += childStats.drawCalls;
        stats.triangleCount += childStats.triangleCount;
        stats.renderedEdges += childStats.renderedEdges;
        stats.renderedNodes += childStats.renderedNodes;
    }

    return stats;
}

GraphRenderStats GraphRenderer::RenderNodes(const Graph& graph,
                                            const Camera& camera,
                                            const float aspectRatio,
                                            const PrimitiveRenderer& primitiveRenderer,
                                            const Mesh& nodeMesh,
                                            const Shader& nodeShader) const
{
    GraphRenderStats stats;

    for (const Node& node : graph.Nodes())
    {
        if (!node.visible)
        {
            continue;
        }

        Material material;
        material.color = node.selected ? glm::vec3{1.0F, 0.92F, 0.28F} : node.color;

        PrimitiveRenderResult result = primitiveRenderer.RenderSphere(
            nodeMesh,
            nodeShader,
            camera,
            aspectRatio,
            node.transform.ModelMatrix(),
            material);

        stats.drawCalls += result.drawCalls;
        stats.triangleCount += result.triangleCount;
        ++stats.renderedNodes;
    }

    return stats;
}

GraphRenderStats GraphRenderer::RenderEdges(const Graph& graph,
                                            const Camera& camera,
                                            const float aspectRatio,
                                            const PrimitiveRenderer& primitiveRenderer,
                                            const Shader& edgeShader) const
{
    GraphRenderStats stats;

    for (const Edge& edge : graph.Edges())
    {
        if (!edge.visible)
        {
            continue;
        }

        const Node* source = graph.FindNode(edge.sourceNodeId);
        const Node* destination = graph.FindNode(edge.destinationNodeId);
        if (source == nullptr || destination == nullptr || !source->visible || !destination->visible)
        {
            continue;
        }

        PrimitiveRenderResult result = primitiveRenderer.RenderLine(
            edgeShader,
            camera,
            aspectRatio,
            source->transform.position,
            destination->transform.position,
            edge.color);

        stats.drawCalls += result.drawCalls;
        ++stats.renderedEdges;
    }

    return stats;
}
}
