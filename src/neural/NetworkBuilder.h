#pragma once

#include "graph/Graph.h"
#include "layout/LayeredLayout.h"
#include "neural/DenseLayer.h"
#include "neural/InputLayer.h"
#include "neural/Layer.h"
#include "neural/OutputLayer.h"

#include <glm/vec3.hpp>

#include <cstdint>
#include <memory>
#include <stdexcept>
#include <vector>

namespace neurovis
{
class NetworkBuilder final
{
public:
    NetworkBuilder& Input(std::size_t unitCount)
    {
        if (!layers_.empty())
        {
            throw std::logic_error("Input layer must be the first network layer");
        }

        AddLayer(std::make_unique<InputLayer>(unitCount));
        return *this;
    }

    NetworkBuilder& Dense(std::size_t unitCount)
    {
        if (layers_.empty())
        {
            throw std::logic_error("Dense layer requires an input layer first");
        }

        AddLayer(std::make_unique<DenseLayer>(unitCount));
        return *this;
    }

    NetworkBuilder& Output(std::size_t unitCount)
    {
        if (layers_.empty())
        {
            throw std::logic_error("Output layer requires an input layer first");
        }

        AddLayer(std::make_unique<OutputLayer>(unitCount));
        return *this;
    }

    [[nodiscard]] Graph Build() const
    {
        Validate();

        Graph graph;
        graph.Reserve(TotalNodeCount(), TotalEdgeCount());

        std::vector<std::vector<std::uint32_t>> layerNodeIds;
        layerNodeIds.reserve(layers_.size());

        for (const std::unique_ptr<Layer>& layer : layers_)
        {
            std::vector<std::uint32_t> nodeIds;
            nodeIds.reserve(layer->UnitCount());

            for (std::size_t unitIndex = 0; unitIndex < layer->UnitCount(); ++unitIndex)
            {
                Node& node = graph.AddNode({0.0F, 1.0F, 0.0F}, ColorForLayer(layer->Kind()), RadiusForLayer(layer->Kind()));
                nodeIds.push_back(node.id);
            }

            layerNodeIds.push_back(std::move(nodeIds));
        }

        for (std::size_t layerIndex = 1; layerIndex < layerNodeIds.size(); ++layerIndex)
        {
            const auto& previousLayer = layerNodeIds[layerIndex - 1U];
            const auto& currentLayer = layerNodeIds[layerIndex];

            for (const std::uint32_t sourceId : previousLayer)
            {
                for (const std::uint32_t destinationId : currentLayer)
                {
                    graph.AddEdge(sourceId, destinationId, 1.0F, {0.55F, 0.63F, 0.78F});
                }
            }
        }

        LayeredLayout layout;
        layout.Apply(graph, layerNodeIds);
        SelectRepresentativeNode(graph, layerNodeIds);
        return graph;
    }

private:
    void AddLayer(std::unique_ptr<Layer> layer)
    {
        if (layer->UnitCount() == 0)
        {
            throw std::invalid_argument("Layer unit count must be greater than zero");
        }

        layers_.push_back(std::move(layer));
    }

    void Validate() const
    {
        if (layers_.size() < 2)
        {
            throw std::logic_error("Network requires at least input and output layers");
        }

        if (layers_.front()->Kind() != LayerKind::Input)
        {
            throw std::logic_error("Network must start with an input layer");
        }

        if (layers_.back()->Kind() != LayerKind::Output)
        {
            throw std::logic_error("Network must end with an output layer");
        }
    }

    [[nodiscard]] std::size_t TotalNodeCount() const
    {
        std::size_t count = 0;
        for (const std::unique_ptr<Layer>& layer : layers_)
        {
            count += layer->UnitCount();
        }
        return count;
    }

    [[nodiscard]] std::size_t TotalEdgeCount() const
    {
        std::size_t count = 0;
        for (std::size_t layerIndex = 1; layerIndex < layers_.size(); ++layerIndex)
        {
            count += layers_[layerIndex - 1U]->UnitCount() * layers_[layerIndex]->UnitCount();
        }
        return count;
    }

    [[nodiscard]] static glm::vec3 ColorForLayer(const LayerKind kind)
    {
        switch (kind)
        {
            case LayerKind::Input:
                return {0.22F, 0.58F, 1.0F};
            case LayerKind::Dense:
                return {0.96F, 0.62F, 0.22F};
            case LayerKind::Output:
                return {0.35F, 0.95F, 0.56F};
        }

        return {0.8F, 0.8F, 0.8F};
    }

    [[nodiscard]] static float RadiusForLayer(const LayerKind kind)
    {
        switch (kind)
        {
            case LayerKind::Input:
                return 0.22F;
            case LayerKind::Dense:
                return 0.26F;
            case LayerKind::Output:
                return 0.28F;
        }

        return 0.24F;
    }

    static void SelectRepresentativeNode(Graph& graph, const std::vector<std::vector<std::uint32_t>>& layerNodeIds)
    {
        if (layerNodeIds.size() < 2 || layerNodeIds[1].empty())
        {
            return;
        }

        Node* selected = graph.FindNode(layerNodeIds[1][layerNodeIds[1].size() / 2U]);
        if (selected != nullptr)
        {
            selected->selected = true;
        }
    }

    std::vector<std::unique_ptr<Layer>> layers_;
};
}
