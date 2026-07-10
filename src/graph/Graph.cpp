#include "graph/Graph.h"

#include <algorithm>

namespace neurovis
{
Node& Graph::AddNode(const glm::vec3& position, const glm::vec3& color, const float radius)
{
    Node node;
    node.id = nextNodeId_++;
    node.position = position;
    node.color = color;
    node.radius = radius;

    nodes_.push_back(node);
    return nodes_.back();
}

bool Graph::AddEdge(const std::uint32_t sourceNodeId,
                    const std::uint32_t destinationNodeId,
                    const float weight,
                    const glm::vec3& color)
{
    if (!ContainsNode(sourceNodeId) || !ContainsNode(destinationNodeId))
    {
        return false;
    }

    Edge edge;
    edge.sourceNodeId = sourceNodeId;
    edge.destinationNodeId = destinationNodeId;
    edge.weight = weight;
    edge.color = color;
    edges_.push_back(edge);
    return true;
}

void Graph::Clear()
{
    nodes_.clear();
    edges_.clear();
    nextNodeId_ = 1;
}

std::span<const Node> Graph::Nodes() const
{
    return nodes_;
}

std::span<const Edge> Graph::Edges() const
{
    return edges_;
}

bool Graph::ContainsNode(const std::uint32_t nodeId) const
{
    return std::ranges::any_of(nodes_, [nodeId](const Node& node) {
        return node.id == nodeId;
    });
}

bool Graph::Empty() const
{
    return nodes_.empty();
}
}
