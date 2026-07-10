#include "scene/Scene.h"

#include "neural/NetworkBuilder.h"

namespace neurovis
{
Scene::Scene()
{
    NetworkBuilder builder;
    graph_ = builder.Input(4)
                    .Dense(5)
                    .Dense(4)
                    .Output(2)
                    .Build();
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
