#pragma once

#include "graph/Graph.h"

#include <algorithm>
#include <cstdint>
#include <cstddef>
#include <queue>
#include <set>
#include <string>
#include <vector>

namespace neurovis
{
struct GraphStatistics final
{
    std::size_t connectedComponents{0};
    float averageFanIn{0.0F};
    float averageFanOut{0.0F};
    std::size_t maximumFanIn{0};
    std::size_t maximumFanOut{0};
    float averageDegree{0.0F};
    std::size_t maximumDegree{0};
    float density{0.0F};
    std::size_t hierarchyDepth{1};
};

struct NodeStatistics final
{
    std::size_t inputConnections{0};
    std::size_t outputConnections{0};
    std::size_t neighbourCount{0};
    std::size_t depthInsideGraph{0};
    std::size_t operationCount{0};
    std::size_t maximumOperationDepth{0};
    std::size_t leafOperations{0};
    std::set<NodeType> operationTypesUsed{};
    std::size_t connectedDendrites{0};
};

class GraphStatisticsCalculator final
{
public:
    [[nodiscard]] static GraphStatistics CalculateGraph(const Graph& graph)
    {
        GraphStatistics stats;
        const std::size_t nodeCount = graph.NodeCount();
        const std::size_t edgeCount = graph.EdgeCount();

        if (nodeCount == 0)
        {
            return stats;
        }

        std::vector<std::uint32_t> ids;
        ids.reserve(nodeCount);
        for (const Node& node : graph.Nodes())
        {
            ids.push_back(node.id);
        }

        std::vector<std::size_t> fanIn(nodeCount, 0);
        std::vector<std::size_t> fanOut(nodeCount, 0);

        for (const Edge& edge : graph.Edges())
        {
            const auto source = std::ranges::find(ids, edge.sourceNodeId);
            const auto destination = std::ranges::find(ids, edge.destinationNodeId);
            if (source != ids.end())
            {
                ++fanOut[static_cast<std::size_t>(std::distance(ids.begin(), source))];
            }
            if (destination != ids.end())
            {
                ++fanIn[static_cast<std::size_t>(std::distance(ids.begin(), destination))];
            }
        }

        std::size_t totalIn = 0;
        std::size_t totalOut = 0;
        std::size_t totalDegree = 0;
        for (std::size_t index = 0; index < nodeCount; ++index)
        {
            totalIn += fanIn[index];
            totalOut += fanOut[index];
            totalDegree += fanIn[index] + fanOut[index];
            stats.maximumFanIn = std::max(stats.maximumFanIn, fanIn[index]);
            stats.maximumFanOut = std::max(stats.maximumFanOut, fanOut[index]);
            stats.maximumDegree = std::max(stats.maximumDegree, fanIn[index] + fanOut[index]);
        }

        stats.averageFanIn = static_cast<float>(totalIn) / static_cast<float>(nodeCount);
        stats.averageFanOut = static_cast<float>(totalOut) / static_cast<float>(nodeCount);
        stats.averageDegree = static_cast<float>(totalDegree) / static_cast<float>(nodeCount);
        stats.density = nodeCount > 1 ? static_cast<float>(edgeCount) / static_cast<float>(nodeCount * (nodeCount - 1U)) : 0.0F;
        stats.connectedComponents = ConnectedComponents(graph, ids);
        stats.hierarchyDepth = HierarchyDepth(graph);
        return stats;
    }

    [[nodiscard]] static NodeStatistics CalculateNode(const Graph& graph, const Node& node)
    {
        NodeStatistics stats;
        std::set<std::uint32_t> neighbours;

        for (const Edge& edge : graph.Edges())
        {
            if (edge.destinationNodeId == node.id)
            {
                ++stats.inputConnections;
                neighbours.insert(edge.sourceNodeId);
            }
            if (edge.sourceNodeId == node.id)
            {
                ++stats.outputConnections;
                neighbours.insert(edge.destinationNodeId);
            }
        }

        stats.neighbourCount = neighbours.size();
        stats.depthInsideGraph = LongestInputDepth(graph, node.id);

        if (node.type == NodeType::Dendrite && node.childGraph)
        {
            AccumulateOperationInfo(*node.childGraph, 1, stats);
        }

        if (node.type == NodeType::Soma)
        {
            for (const Edge& edge : graph.Edges())
            {
                const Node* other = nullptr;
                if (edge.sourceNodeId == node.id)
                {
                    other = graph.FindNode(edge.destinationNodeId);
                }
                else if (edge.destinationNodeId == node.id)
                {
                    other = graph.FindNode(edge.sourceNodeId);
                }

                if (other != nullptr && other->type == NodeType::Dendrite)
                {
                    ++stats.connectedDendrites;
                }
            }
        }

        return stats;
    }

private:
    [[nodiscard]] static std::size_t ConnectedComponents(const Graph& graph, const std::vector<std::uint32_t>& ids)
    {
        std::set<std::uint32_t> unvisited(ids.begin(), ids.end());
        std::size_t components = 0;

        while (!unvisited.empty())
        {
            ++components;
            std::queue<std::uint32_t> queue;
            queue.push(*unvisited.begin());
            unvisited.erase(unvisited.begin());

            while (!queue.empty())
            {
                const std::uint32_t id = queue.front();
                queue.pop();

                for (const Edge& edge : graph.Edges())
                {
                    if (edge.sourceNodeId == id && unvisited.erase(edge.destinationNodeId) > 0)
                    {
                        queue.push(edge.destinationNodeId);
                    }
                    if (edge.destinationNodeId == id && unvisited.erase(edge.sourceNodeId) > 0)
                    {
                        queue.push(edge.sourceNodeId);
                    }
                }
            }
        }

        return components;
    }

    [[nodiscard]] static std::size_t HierarchyDepth(const Graph& graph)
    {
        std::size_t depth = 1;
        for (const Node& node : graph.Nodes())
        {
            if (node.childGraph)
            {
                depth = std::max(depth, static_cast<std::size_t>(1U) + HierarchyDepth(*node.childGraph));
            }
        }
        return depth;
    }

    [[nodiscard]] static std::size_t LongestInputDepth(const Graph& graph, const std::uint32_t nodeId)
    {
        std::size_t depth = 0;
        for (const Edge& edge : graph.Edges())
        {
            if (edge.destinationNodeId == nodeId)
            {
                depth = std::max(depth, static_cast<std::size_t>(1U) + LongestInputDepth(graph, edge.sourceNodeId));
            }
        }
        return depth;
    }

    static void AccumulateOperationInfo(const Graph& graph, const std::size_t depth, NodeStatistics& stats)
    {
        stats.maximumOperationDepth = std::max(stats.maximumOperationDepth, depth);
        for (const Node& node : graph.Nodes())
        {
            if (node.type == NodeType::Operation || node.type == NodeType::Activation)
            {
                ++stats.operationCount;
                stats.operationTypesUsed.insert(node.type);
                bool hasOutput = false;
                for (const Edge& edge : graph.Edges())
                {
                    hasOutput = hasOutput || edge.sourceNodeId == node.id;
                }
                if (!hasOutput)
                {
                    ++stats.leafOperations;
                }
            }
            if (node.childGraph)
            {
                AccumulateOperationInfo(*node.childGraph, depth + 1U, stats);
            }
        }
    }
};
}
