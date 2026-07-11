#include "scene/Scene.h"

#include "neural/NetworkBuilder.h"

#include <glm/common.hpp>
#include <glm/geometric.hpp>

#include <algorithm>
#include <array>
#include <cmath>
#include <limits>
#include <memory>
#include <vector>

namespace neurovis
{
namespace
{
void AddSequentialEdges(Graph& graph, const std::vector<std::uint32_t>& nodeIds, const EdgeType type, const glm::vec3& color)
{
    for (std::size_t index = 1; index < nodeIds.size(); ++index)
    {
        graph.AddEdge(nodeIds[index - 1U], nodeIds[index], type, 1.0F, color);
    }
}

Node& AddTypedNode(Graph& graph, const glm::vec3& position, const NodeType type, const float radius)
{
    return graph.AddNode(position, type, radius);
}

void AccumulateBounds(const Graph& graph, glm::vec3& minBounds, glm::vec3& maxBounds, bool& hasVisibleNode)
{
    for (const Node& node : graph.Nodes())
    {
        if (!node.visible)
        {
            continue;
        }

        minBounds = glm::min(minBounds, node.transform.position);
        maxBounds = glm::max(maxBounds, node.transform.position);
        hasVisibleNode = true;

        if (node.childGraph)
        {
            AccumulateBounds(*node.childGraph, minBounds, maxBounds, hasVisibleNode);
        }
    }
}
}

Scene::Scene()
{
    Rebuild();
}

void Scene::Update(const float deltaSeconds)
{
    (void)deltaSeconds;
}

void Scene::SetActiveDemo(const DemoScene demo)
{
    if (activeDemo_ == demo)
    {
        return;
    }

    activeDemo_ = demo;
    Rebuild();
}

const Graph& Scene::GetGraph() const
{
    return graph_;
}

Graph& Scene::GetGraph()
{
    return graph_;
}

DemoScene Scene::ActiveDemo() const
{
    return activeDemo_;
}

glm::vec3 Scene::GraphCenter() const
{
    return graphCenter_;
}

float Scene::GraphRadius() const
{
    return graphRadius_;
}

bool Scene::ConsumeCameraFrameRequest()
{
    const bool requested = cameraFrameRequested_;
    cameraFrameRequested_ = false;
    return requested;
}

void Scene::Rebuild()
{
    switch (activeDemo_)
    {
        case DemoScene::MLP:
            graph_ = BuildMLPDemo();
            break;
        case DemoScene::CNN:
            graph_ = BuildCNNDemo();
            break;
        case DemoScene::DendroNN:
            graph_ = BuildDendroNNDemo();
            break;
    }

    UpdateBounds();
    cameraFrameRequested_ = true;
}

void Scene::UpdateBounds()
{
    if (graph_.Empty())
    {
        graphCenter_ = {0.0F, 1.0F, 0.0F};
        graphRadius_ = 6.0F;
        return;
    }

    glm::vec3 minBounds{std::numeric_limits<float>::max()};
    glm::vec3 maxBounds{std::numeric_limits<float>::lowest()};
    bool hasVisibleNode = false;

    AccumulateBounds(graph_, minBounds, maxBounds, hasVisibleNode);

    if (!hasVisibleNode)
    {
        graphCenter_ = {0.0F, 1.0F, 0.0F};
        graphRadius_ = 6.0F;
        return;
    }

    graphCenter_ = (minBounds + maxBounds) * 0.5F;
    graphRadius_ = std::max(4.0F, glm::length(maxBounds - minBounds) * 0.65F);
}

Graph Scene::BuildMLPDemo()
{
    NetworkBuilder builder;
    return builder.Input(4)
                  .Dense(5)
                  .Dense(4)
                  .Output(2)
                  .Build();
}

Graph Scene::BuildCNNDemo()
{
    Graph graph;
    graph.Reserve(8, 7);

    std::vector<std::uint32_t> nodeIds;
    nodeIds.reserve(8);

    nodeIds.push_back(AddTypedNode(graph, {-5.25F, 1.0F, 0.0F}, NodeType::Input, 0.34F).id);
    nodeIds.push_back(AddTypedNode(graph, {-3.75F, 1.0F, 0.0F}, NodeType::Convolution, 0.38F).id);
    nodeIds.push_back(AddTypedNode(graph, {-2.25F, 1.0F, 0.0F}, NodeType::Activation, 0.34F).id);
    nodeIds.push_back(AddTypedNode(graph, {-0.75F, 1.0F, 0.0F}, NodeType::Pooling, 0.36F).id);
    nodeIds.push_back(AddTypedNode(graph, {0.75F, 1.0F, 0.0F}, NodeType::Convolution, 0.38F).id);
    nodeIds.push_back(AddTypedNode(graph, {2.25F, 1.0F, 0.0F}, NodeType::Flatten, 0.32F).id);
    nodeIds.push_back(AddTypedNode(graph, {3.75F, 1.0F, 0.0F}, NodeType::Dense, 0.36F).id);
    nodeIds.push_back(AddTypedNode(graph, {5.25F, 1.0F, 0.0F}, NodeType::Output, 0.36F).id);

    AddSequentialEdges(graph, nodeIds, EdgeType::TensorFlow, {0.65F, 0.72F, 0.88F});
    return graph;
}

Graph Scene::BuildDendroNNDemo()
{
    Graph graph;
    graph.Reserve(17, 16);

    Node& network = AddTypedNode(graph, {-4.2F, 1.0F, 0.0F}, NodeType::Input, 0.36F);
    Node& neuron = AddTypedNode(graph, {-2.8F, 1.0F, 0.0F}, NodeType::Dense, 0.38F);
    Node& soma = AddTypedNode(graph, {-1.2F, 1.0F, 0.0F}, NodeType::Soma, 0.44F);

    graph.AddEdge(network.id, neuron.id, EdgeType::Connection, 1.0F, {0.70F, 0.74F, 0.86F});
    graph.AddEdge(neuron.id, soma.id, EdgeType::Internal, 1.0F, {0.82F, 0.82F, 0.88F});

    neuron.childGraph = std::make_shared<Graph>();
    soma.childGraph = std::make_shared<Graph>();

    constexpr std::array<float, 3> dendriteZ{-1.7F, 0.0F, 1.7F};
    for (std::size_t dendriteIndex = 0; dendriteIndex < dendriteZ.size(); ++dendriteIndex)
    {
        const float z = dendriteZ[dendriteIndex];
        Node& dendrite = AddTypedNode(graph, {0.5F, 1.0F, z}, NodeType::Dendrite, 0.34F);
        dendrite.childGraph = std::make_shared<Graph>();
        graph.AddEdge(soma.id, dendrite.id, EdgeType::Dendritic, 1.0F, {0.25F, 0.95F, 0.98F});

        dendrite.childGraph->Reserve(4, 3);
        Node& add = AddTypedNode(*dendrite.childGraph, {2.0F, 1.0F, z - 0.45F}, NodeType::Operation, 0.28F);
        Node& relu = AddTypedNode(*dendrite.childGraph, {3.1F, 1.0F, z - 0.15F}, NodeType::Activation, 0.28F);
        Node& multiply = AddTypedNode(*dendrite.childGraph, {4.2F, 1.0F, z + 0.15F}, NodeType::Operation, 0.28F);
        Node& sigmoid = AddTypedNode(*dendrite.childGraph, {5.3F, 1.0F, z + 0.45F}, NodeType::Activation, 0.28F);

        dendrite.childGraph->AddEdge(add.id, relu.id, EdgeType::Internal, 1.0F, {0.95F, 0.55F, 0.95F});
        dendrite.childGraph->AddEdge(relu.id, multiply.id, EdgeType::Internal, 1.0F, {0.95F, 0.55F, 0.95F});
        dendrite.childGraph->AddEdge(multiply.id, sigmoid.id, EdgeType::Internal, 1.0F, {0.95F, 0.55F, 0.95F});
    }

    soma.selected = true;
    return graph;
}
}
