#pragma once

#include "graph/Edge.h"
#include "graph/Node.h"

#include <cstdint>
#include <optional>
#include <span>
#include <string>
#include <vector>

namespace neurovis
{
class Graph final
{
public:
    Graph() = default;
    explicit Graph(std::string name, std::string type = "Graph");

    Node& AddNode(const glm::vec3& position, const glm::vec3& color, float radius);
    Node& AddNode(const glm::vec3& position, NodeType type, float radius);
    Edge* AddEdge(std::uint32_t sourceNodeId, std::uint32_t destinationNodeId, float weight, const glm::vec3& color);
    Edge* AddEdge(std::uint32_t sourceNodeId,
                  std::uint32_t destinationNodeId,
                  EdgeType type,
                  float weight,
                  const glm::vec3& color);
    bool RemoveNode(std::uint32_t nodeId);
    bool RemoveEdge(std::uint32_t edgeId);
    void Clear();
    void Reserve(std::size_t nodeCapacity, std::size_t edgeCapacity);
    void SetName(std::string name);
    void SetType(std::string type);

    [[nodiscard]] std::span<const Node> Nodes() const;
    [[nodiscard]] std::span<Node> MutableNodes();
    [[nodiscard]] std::span<const Edge> Edges() const;
    [[nodiscard]] std::span<Edge> MutableEdges();
    [[nodiscard]] Node* FindNode(std::uint32_t nodeId);
    [[nodiscard]] const Node* FindNode(std::uint32_t nodeId) const;
    [[nodiscard]] Edge* FindEdge(std::uint32_t edgeId);
    [[nodiscard]] const Edge* FindEdge(std::uint32_t edgeId) const;
    [[nodiscard]] bool ContainsNode(std::uint32_t nodeId) const;
    [[nodiscard]] bool Empty() const;
    [[nodiscard]] std::size_t NodeCount() const;
    [[nodiscard]] std::size_t EdgeCount() const;
    [[nodiscard]] std::optional<std::uint32_t> SelectedNodeId() const;
    [[nodiscard]] const std::string& Name() const;
    [[nodiscard]] const std::string& Type() const;

private:
    std::vector<Node> nodes_;
    std::vector<Edge> edges_;
    std::string name_{"Graph"};
    std::string type_{"Graph"};
    std::uint32_t nextNodeId_{1};
    std::uint32_t nextEdgeId_{1};
};
}
