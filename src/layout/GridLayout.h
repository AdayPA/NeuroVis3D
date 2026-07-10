#pragma once

#include "layout/LayoutAlgorithm.h"

namespace neurovis
{
class GridLayout final : public LayoutAlgorithm
{
public:
    GridLayout() = default;

    void Apply(Graph& graph) override
    {
        (void)graph;
    }
};
}
