#pragma once

namespace neurovis
{
class Graph;

class GraphLayout final
{
public:
    GraphLayout() = default;

    void Apply(Graph& graph) const;
};
}
