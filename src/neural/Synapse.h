#pragma once

#include "graph/Edge.h"

namespace neurovis
{
class Synapse final
{
public:
    Synapse();
    explicit Synapse(const Edge& edge);

    [[nodiscard]] const Edge& GraphEdge() const;
    [[nodiscard]] Edge& GraphEdge();

private:
    Edge edge_;
};
}
