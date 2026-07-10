#pragma once

#include "graph/Graph.h"
#include "layout/LayoutAlgorithm.h"

#include <algorithm>
#include <cmath>
#include <cstdint>
#include <span>
#include <vector>

namespace neurovis
{
class LayeredLayout final : public LayoutAlgorithm
{
public:
    LayeredLayout() = default;

    void Apply(Graph& graph) override
    {
        std::vector<std::vector<std::uint32_t>> layers;
        layers.reserve(graph.NodeCount());

        for (const Node& node : graph.Nodes())
        {
            layers.push_back({node.id});
        }

        Apply(graph, layers);
    }

    void Apply(Graph& graph, std::span<const std::vector<std::uint32_t>> layers) const
    {
        if (layers.empty())
        {
            return;
        }

        const float layerSpacing = 2.2F;
        const float nodeSpacing = 0.95F;
        const float xOrigin = -0.5F * static_cast<float>(layers.size() - 1U) * layerSpacing;

        for (std::size_t layerIndex = 0; layerIndex < layers.size(); ++layerIndex)
        {
            const auto& layer = layers[layerIndex];
            const float zOrigin = -0.5F * static_cast<float>(layer.size() - 1U) * nodeSpacing;

            for (std::size_t nodeIndex = 0; nodeIndex < layer.size(); ++nodeIndex)
            {
                Node* node = graph.FindNode(layer[nodeIndex]);
                if (node == nullptr)
                {
                    continue;
                }

                node->transform.position = {
                    xOrigin + static_cast<float>(layerIndex) * layerSpacing,
                    1.0F,
                    zOrigin + static_cast<float>(nodeIndex) * nodeSpacing
                };
            }
        }
    }
};
}
