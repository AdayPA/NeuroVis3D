#pragma once

#include "graph/Edge.h"
#include "graph/Node.h"

#include <cstdint>
#include <span>
#include <vector>

namespace neurovis
{
class Graph final
{
public:
    Graph() = default;

    Node& AddNode(const glm::vec3& position, const glm::vec3& color, float radius);
    bool AddEdge(std::uint32_t sourceNodeId, std::uint32_t destinationNodeId, float weight, const glm::vec3& color);
    void Clear();

    [[nodiscard]] std::span<const Node> Nodes() const;
    [[nodiscard]] std::span<const Edge> Edges() const;
    [[nodiscard]] bool ContainsNode(std::uint32_t nodeId) const;
    [[nodiscard]] bool Empty() const;

private:
    std::vector<Node> nodes_;
    std::vector<Edge> edges_;
    std::uint32_t nextNodeId_{1};
};
}
