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

bool Scene::SelectNodeAt(const Camera& camera,
                         const float aspectRatio,
                         const int viewportWidth,
                         const int viewportHeight,
                         const double mouseX,
                         const double mouseY)
{
    return navigator_.SelectNodeAt(camera, aspectRatio, viewportWidth, viewportHeight, mouseX, mouseY);
}

bool Scene::HoverNodeAt(const Camera& camera,
                        const float aspectRatio,
                        const int viewportWidth,
                        const int viewportHeight,
                        const double mouseX,
                        const double mouseY)
{
    return navigator_.UpdateHoverAt(camera, aspectRatio, viewportWidth, viewportHeight, mouseX, mouseY);
}

bool Scene::SelectNodeById(const std::uint32_t nodeId)
{
    const bool selected = navigator_.SelectNodeById(nodeId);
    if (selected)
    {
        FrameSelectedNode();
    }
    return selected;
}

bool Scene::EnterSelectedChild()
{
    const bool entered = navigator_.EnterSelectedChild();
    if (entered)
    {
        UpdateBounds();
        cameraFrameRequested_ = true;
    }

    return entered;
}

bool Scene::NavigateToDepth(const std::size_t depth)
{
    const bool navigated = navigator_.NavigateToDepth(depth);
    if (navigated)
    {
        UpdateBounds();
        cameraFrameRequested_ = true;
    }
    return navigated;
}

bool Scene::FrameSelectedNode()
{
    const Node* node = navigator_.SelectedNode();
    if (node == nullptr)
    {
        return false;
    }

    graphCenter_ = node->transform.position;
    graphRadius_ = std::max(2.5F, node->radius * 6.0F);
    cameraFrameRequested_ = true;
    return true;
}

void Scene::FrameCurrentGraph()
{
    UpdateBounds();
    cameraFrameRequested_ = true;
}

void Scene::SetNodeTypeVisible(const NodeType type, const bool visible)
{
    Graph* graph = navigator_.CurrentView().MutableGraph();
    if (graph == nullptr)
    {
        return;
    }

    ApplyVisibility(*graph, type, visible);
}

bool Scene::NavigateBack()
{
    const bool navigated = navigator_.GoBack();
    if (navigated)
    {
        UpdateBounds();
        cameraFrameRequested_ = true;
    }

    return navigated;
}

const Graph& Scene::GetGraph() const
{
    const Graph* graph = navigator_.CurrentView().CurrentGraph();
    return graph != nullptr ? *graph : graph_;
}

Graph& Scene::GetGraph()
{
    Graph* graph = navigator_.CurrentView().MutableGraph();
    return graph != nullptr ? *graph : graph_;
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

bool Scene::CanNavigateBack() const
{
    return navigator_.CanGoBack();
}

const Node* Scene::SelectedNode() const
{
    return navigator_.SelectedNode();
}

GraphView Scene::CurrentView() const
{
    return navigator_.CurrentView();
}

void Scene::ApplyVisibility(Graph& graph, const NodeType type, const bool visible)
{
    for (Node& node : graph.MutableNodes())
    {
        if (node.type == type)
        {
            node.visible = visible;
            if (!visible)
            {
                node.selected = false;
                node.hovered = false;
            }
        }
        if (node.childGraph)
        {
            ApplyVisibility(*node.childGraph, type, visible);
        }
    }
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

    navigator_.SetRoot(&graph_);
    UpdateBounds();
    cameraFrameRequested_ = true;
}

void Scene::UpdateBounds()
{
    const Graph& currentGraph = GetGraph();

    if (currentGraph.Empty())
    {
        graphCenter_ = {0.0F, 1.0F, 0.0F};
        graphRadius_ = 6.0F;
        return;
    }

    glm::vec3 minBounds{std::numeric_limits<float>::max()};
    glm::vec3 maxBounds{std::numeric_limits<float>::lowest()};
    bool hasVisibleNode = false;

    AccumulateBounds(currentGraph, minBounds, maxBounds, hasVisibleNode);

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
    Graph graph = builder.Input(4)
                         .Dense(5)
                         .Dense(4)
                         .Output(2)
                         .Build();
    graph.SetName("MLP");
    graph.SetType("Network");
    return graph;
}

Graph Scene::BuildCNNDemo()
{
    Graph graph;
    graph.SetName("Simple CNN");
    graph.SetType("Convolutional Network");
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
    graph.SetName("DendroNN");
    graph.SetType("Hierarchical Network");
    graph.Reserve(2, 1);

    Node& network = AddTypedNode(graph, {-4.2F, 1.0F, 0.0F}, NodeType::Input, 0.36F);
    Node& neuron = AddTypedNode(graph, {-2.4F, 1.0F, 0.0F}, NodeType::Dense, 0.46F);

    graph.AddEdge(network.id, neuron.id, EdgeType::Connection, 1.0F, {0.70F, 0.74F, 0.86F});
    neuron.childGraph = std::make_shared<Graph>();
    neuron.childGraph->SetName("Neuron Internal Graph");
    neuron.childGraph->SetType("Neuron");
    neuron.selected = true;

    Graph& neuronGraph = *neuron.childGraph;
    neuronGraph.Reserve(4, 3);
    Node& soma = AddTypedNode(neuronGraph, {-1.5F, 1.0F, 0.0F}, NodeType::Soma, 0.44F);

    constexpr std::array<float, 3> dendriteZ{-1.7F, 0.0F, 1.7F};
    for (std::size_t dendriteIndex = 0; dendriteIndex < dendriteZ.size(); ++dendriteIndex)
    {
        const float z = dendriteZ[dendriteIndex];
        Node& dendrite = AddTypedNode(neuronGraph, {0.8F, 1.0F, z}, NodeType::Dendrite, 0.36F);
        dendrite.childGraph = std::make_shared<Graph>();
        dendrite.childGraph->SetName("Operation Graph");
        dendrite.childGraph->SetType("Dendritic Operations");
        neuronGraph.AddEdge(soma.id, dendrite.id, EdgeType::Dendritic, 1.0F, {0.25F, 0.95F, 0.98F});

        dendrite.childGraph->Reserve(4, 3);
        Graph& operationGraph = *dendrite.childGraph;

        if (dendriteIndex == 0)
        {
            Node& add = AddTypedNode(operationGraph, {-2.4F, 1.0F, 0.0F}, NodeType::Operation, 0.30F);
            Node& multiply = AddTypedNode(operationGraph, {-0.8F, 1.0F, 0.0F}, NodeType::Operation, 0.30F);
            Node& sigmoid = AddTypedNode(operationGraph, {0.8F, 1.0F, 0.0F}, NodeType::Activation, 0.30F);
            operationGraph.AddEdge(add.id, multiply.id, EdgeType::Internal, 1.0F, {0.95F, 0.55F, 0.95F});
            operationGraph.AddEdge(multiply.id, sigmoid.id, EdgeType::Internal, 1.0F, {0.95F, 0.55F, 0.95F});
        }
        else if (dendriteIndex == 1)
        {
            Node& max = AddTypedNode(operationGraph, {-2.4F, 1.0F, 0.0F}, NodeType::Operation, 0.30F);
            Node& tanh = AddTypedNode(operationGraph, {-0.8F, 1.0F, 0.0F}, NodeType::Activation, 0.30F);
            Node& abs = AddTypedNode(operationGraph, {0.8F, 1.0F, 0.0F}, NodeType::Operation, 0.30F);
            operationGraph.AddEdge(max.id, tanh.id, EdgeType::Internal, 1.0F, {0.95F, 0.55F, 0.95F});
            operationGraph.AddEdge(tanh.id, abs.id, EdgeType::Internal, 1.0F, {0.95F, 0.55F, 0.95F});
        }
        else
        {
            Node& add = AddTypedNode(operationGraph, {-3.0F, 1.0F, 0.0F}, NodeType::Operation, 0.30F);
            Node& relu = AddTypedNode(operationGraph, {-1.5F, 1.0F, 0.0F}, NodeType::Activation, 0.30F);
            Node& multiply = AddTypedNode(operationGraph, {0.0F, 1.0F, 0.0F}, NodeType::Operation, 0.30F);
            Node& sigmoid = AddTypedNode(operationGraph, {1.5F, 1.0F, 0.0F}, NodeType::Activation, 0.30F);
            operationGraph.AddEdge(add.id, relu.id, EdgeType::Internal, 1.0F, {0.95F, 0.55F, 0.95F});
            operationGraph.AddEdge(relu.id, multiply.id, EdgeType::Internal, 1.0F, {0.95F, 0.55F, 0.95F});
            operationGraph.AddEdge(multiply.id, sigmoid.id, EdgeType::Internal, 1.0F, {0.95F, 0.55F, 0.95F});
        }
    }
    return graph;
}
}
