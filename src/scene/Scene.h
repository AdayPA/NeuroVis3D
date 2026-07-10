#pragma once

#include "graph/Graph.h"

namespace neurovis
{
class Scene final
{
public:
    Scene();

    void Update(float deltaSeconds);

    [[nodiscard]] const Graph& GetGraph() const;
    [[nodiscard]] Graph& GetGraph();

private:
    Graph graph_;
};
}
