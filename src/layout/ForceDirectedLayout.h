#pragma once

#include "layout/LayoutAlgorithm.h"

namespace neurovis
{
class ForceDirectedLayout final : public LayoutAlgorithm
{
public:
    ForceDirectedLayout() = default;

    void Apply(Graph& graph) override
    {
        (void)graph;
    }
};
}
