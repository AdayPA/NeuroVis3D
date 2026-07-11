#include "graph/Graph.h"

#include <algorithm>
#include <utility>

namespace neurovis
{
namespace
{
glm::vec3 ColorForNodeType(const NodeType type)
{
    switch (type)
    {
        case NodeType::Input:
            return {0.12F, 0.52F, 1.0F};
        case NodeType::Dense:
            return {0.15F, 0.82F, 0.35F};
        case NodeType::Convolution:
            return {1.0F, 0.55F, 0.12F};
        case NodeType::Pooling:
            return {0.62F, 0.30F, 0.95F};
        case NodeType::Activation:
            return {1.0F, 0.88F, 0.18F};
        case NodeType::BatchNorm:
            return {0.30F, 0.72F, 0.92F};
        case NodeType::Flatten:
            return {0.62F, 0.65F, 0.70F};
        case NodeType::Output:
            return {1.0F, 0.20F, 0.18F};
        case NodeType::Soma:
            return {0.96F, 0.96F, 0.92F};
        case NodeType::Dendrite:
            return {0.12F, 0.92F, 0.95F};
        case NodeType::Operation:
            return {1.0F, 0.22F, 0.92F};
    }

    return {0.8F, 0.8F, 0.8F};
}
}

Graph::Graph(std::string name, std::string type)
    : name_(std::move(name)),
      type_(std::move(type))
{
}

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

Node& Graph::AddNode(const glm::vec3& position, const NodeType type, const float radius)
{
    Node& node = AddNode(position, ColorForNodeType(type), radius);
    node.type = type;
    return node;
}

Edge* Graph::AddEdge(const std::uint32_t sourceNodeId,
                     const std::uint32_t destinationNodeId,
                     const float weight,
                     const glm::vec3& color)
{
    return AddEdge(sourceNodeId, destinationNodeId, EdgeType::Connection, weight, color);
}

Edge* Graph::AddEdge(const std::uint32_t sourceNodeId,
                     const std::uint32_t destinationNodeId,
                     const EdgeType type,
                     const float weight,
                     const glm::vec3& color)
{
    if (!ContainsNode(sourceNodeId) || !ContainsNode(destinationNodeId))
    {
        return nullptr;
    }

    Edge edge;
    edge.id = nextEdgeId_++;
    edge.type = type;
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

void Graph::SetName(std::string name)
{
    name_ = std::move(name);
}

void Graph::SetType(std::string type)
{
    type_ = std::move(type);
}

std::span<const Node> Graph::Nodes() const
{
    return nodes_;
}

std::span<Node> Graph::MutableNodes()
{
    return nodes_;
}

std::span<const Edge> Graph::Edges() const
{
    return edges_;
}

std::span<Edge> Graph::MutableEdges()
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

const std::string& Graph::Name() const
{
    return name_;
}

const std::string& Graph::Type() const
{
    return type_;
}
}
