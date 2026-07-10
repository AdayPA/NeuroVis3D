#pragma once

namespace neurovis
{
class Graph;

class LayoutAlgorithm
{
public:
    virtual ~LayoutAlgorithm() = default;

    LayoutAlgorithm(const LayoutAlgorithm&) = delete;
    LayoutAlgorithm& operator=(const LayoutAlgorithm&) = delete;
    LayoutAlgorithm(LayoutAlgorithm&&) = delete;
    LayoutAlgorithm& operator=(LayoutAlgorithm&&) = delete;

    virtual void Apply(Graph& graph) = 0;

protected:
    LayoutAlgorithm() = default;
};
}
