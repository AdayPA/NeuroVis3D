#pragma once

#include "graph/Graph.h"

#include <cstdint>
#include <string>
#include <utility>
#include <vector>

namespace neurovis
{
struct GraphPathEntry final
{
    std::uint32_t nodeId{0};
    std::string label{};
};

class GraphView final
{
public:
    GraphView() = default;
    GraphView(Graph* graph, std::vector<GraphPathEntry> path)
        : graph_(graph),
          path_(std::move(path))
    {
    }

    [[nodiscard]] Graph* MutableGraph() const
    {
        return graph_;
    }

    [[nodiscard]] const Graph* CurrentGraph() const
    {
        return graph_;
    }

    [[nodiscard]] bool IsValid() const
    {
        return graph_ != nullptr;
    }

    [[nodiscard]] const std::vector<GraphPathEntry>& Path() const
    {
        return path_;
    }

private:
    Graph* graph_{nullptr};
    std::vector<GraphPathEntry> path_{};
};
}
