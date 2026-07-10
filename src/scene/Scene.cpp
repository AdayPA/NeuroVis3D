#include "scene/Scene.h"

namespace neurovis
{
Scene::Scene() = default;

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
