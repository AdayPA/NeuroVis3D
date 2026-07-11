#include "renderer/GraphRenderer.h"

#include "camera/Camera.h"
#include "graph/Graph.h"
#include "renderer/Material.h"
#include "renderer/Shader.h"

#include <glm/gtc/matrix_transform.hpp>

#include <algorithm>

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
        material.color = node.color;
        if (node.hovered)
        {
            material.color = glm::min(material.color * 1.25F, glm::vec3{1.0F});
        }
        if (node.selected)
        {
            material.color = glm::vec3{1.0F, 0.92F, 0.22F};
        }

        glm::mat4 model = node.transform.ModelMatrix();
        if (node.selected)
        {
            model = glm::scale(model, glm::vec3{1.25F});
        }
        else if (node.hovered)
        {
            model = glm::scale(model, glm::vec3{1.12F});
        }

        PrimitiveRenderResult result = primitiveRenderer.RenderSphere(
            nodeMesh,
            nodeShader,
            camera,
            aspectRatio,
            model,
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
