#include "graph/Graph.h"

#include <algorithm>

namespace neurovis
{
Node& Graph::AddNode(const glm::vec3& position, const glm::vec3& color, const float radius)
{
    Node node;
    node.id = nextNodeId_++;
    node.transform.position = position;
    node.transform.scale = glm::vec3{radius};
    node.color = color;
    node.radius = radius;

    nodes_.push_back(node);
    return nodes_.back();
}

Edge* Graph::AddEdge(const std::uint32_t sourceNodeId,
                     const std::uint32_t destinationNodeId,
                     const float weight,
                     const glm::vec3& color)
{
    if (!ContainsNode(sourceNodeId) || !ContainsNode(destinationNodeId))
    {
        return nullptr;
    }

    Edge edge;
    edge.id = nextEdgeId_++;
    edge.sourceNodeId = sourceNodeId;
    edge.destinationNodeId = destinationNodeId;
    edge.weight = weight;
    edge.color = color;
    edges_.push_back(edge);
    return &edges_.back();
}

bool Graph::RemoveNode(const std::uint32_t nodeId)
{
    const auto oldNodeCount = nodes_.size();
    std::erase_if(nodes_, [nodeId](const Node& node) {
        return node.id == nodeId;
    });

    if (nodes_.size() == oldNodeCount)
    {
        return false;
    }

    std::erase_if(edges_, [nodeId](const Edge& edge) {
        return edge.sourceNodeId == nodeId || edge.destinationNodeId == nodeId;
    });

    return true;
}

bool Graph::RemoveEdge(const std::uint32_t edgeId)
{
    const auto oldEdgeCount = edges_.size();
    std::erase_if(edges_, [edgeId](const Edge& edge) {
        return edge.id == edgeId;
    });
    return edges_.size() != oldEdgeCount;
}

void Graph::Clear()
{
    nodes_.clear();
    edges_.clear();
    nextNodeId_ = 1;
    nextEdgeId_ = 1;
}

void Graph::Reserve(const std::size_t nodeCapacity, const std::size_t edgeCapacity)
{
    nodes_.reserve(nodeCapacity);
    edges_.reserve(edgeCapacity);
}

std::span<const Node> Graph::Nodes() const
{
    return nodes_;
}

std::span<const Edge> Graph::Edges() const
{
    return edges_;
}

Node* Graph::FindNode(const std::uint32_t nodeId)
{
    const auto iterator = std::ranges::find_if(nodes_, [nodeId](const Node& node) {
        return node.id == nodeId;
    });

    return iterator == nodes_.end() ? nullptr : &*iterator;
}

const Node* Graph::FindNode(const std::uint32_t nodeId) const
{
    const auto iterator = std::ranges::find_if(nodes_, [nodeId](const Node& node) {
        return node.id == nodeId;
    });

    return iterator == nodes_.end() ? nullptr : &*iterator;
}

Edge* Graph::FindEdge(const std::uint32_t edgeId)
{
    const auto iterator = std::ranges::find_if(edges_, [edgeId](const Edge& edge) {
        return edge.id == edgeId;
    });

    return iterator == edges_.end() ? nullptr : &*iterator;
}

const Edge* Graph::FindEdge(const std::uint32_t edgeId) const
{
    const auto iterator = std::ranges::find_if(edges_, [edgeId](const Edge& edge) {
        return edge.id == edgeId;
    });

    return iterator == edges_.end() ? nullptr : &*iterator;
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

std::size_t Graph::NodeCount() const
{
    return nodes_.size();
}

std::size_t Graph::EdgeCount() const
{
    return edges_.size();
}

std::optional<std::uint32_t> Graph::SelectedNodeId() const
{
    const auto iterator = std::ranges::find_if(nodes_, [](const Node& node) {
        return node.selected;
    });

    if (iterator == nodes_.end())
    {
        return std::nullopt;
    }

    return iterator->id;
}
}
