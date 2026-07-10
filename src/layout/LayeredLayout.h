#pragma once

#include "layout/LayoutAlgorithm.h"

namespace neurovis
{
class LayeredLayout final : public LayoutAlgorithm
{
public:
    LayeredLayout() = default;

    void Apply(Graph& graph) override
    {
        (void)graph;
    }
};
}
