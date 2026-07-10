#include "scene/Scene.h"

namespace neurovis
{
Scene::Scene()
{
    graph_.Reserve(5, 6);

    Node& inputA = graph_.AddNode({-3.0F, 1.0F, -1.0F}, {0.20F, 0.55F, 1.0F}, 0.28F);
    Node& inputB = graph_.AddNode({-3.0F, 1.0F, 1.0F}, {0.20F, 0.55F, 1.0F}, 0.28F);
    Node& hiddenA = graph_.AddNode({0.0F, 1.2F, -1.2F}, {0.95F, 0.62F, 0.20F}, 0.34F);
    Node& hiddenB = graph_.AddNode({0.0F, 0.9F, 1.2F}, {0.95F, 0.62F, 0.20F}, 0.34F);
    Node& output = graph_.AddNode({3.0F, 1.0F, 0.0F}, {0.35F, 0.95F, 0.55F}, 0.32F);

    hiddenA.selected = true;

    graph_.AddEdge(inputA.id, hiddenA.id, 0.8F, {0.55F, 0.65F, 0.85F});
    graph_.AddEdge(inputA.id, hiddenB.id, 0.4F, {0.55F, 0.65F, 0.85F});
    graph_.AddEdge(inputB.id, hiddenA.id, 0.6F, {0.55F, 0.65F, 0.85F});
    graph_.AddEdge(inputB.id, hiddenB.id, 0.9F, {0.55F, 0.65F, 0.85F});
    graph_.AddEdge(hiddenA.id, output.id, 1.0F, {0.70F, 0.78F, 0.95F});
    graph_.AddEdge(hiddenB.id, output.id, 0.7F, {0.70F, 0.78F, 0.95F});
}

void Scene::Update(const float deltaSeconds)
{
    (void)deltaSeconds;
}

const Graph& Scene::GetGraph() const
{
    return graph_;
}

Graph& Scene::GetGraph()
{
    return graph_;
}
}
