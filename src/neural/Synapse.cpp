#include "neural/Synapse.h"

namespace neurovis
{
Synapse::Synapse() = default;

Synapse::Synapse(const Edge& edge)
    : edge_(edge)
{
}

const Edge& Synapse::GraphEdge() const
{
    return edge_;
}

Edge& Synapse::GraphEdge()
{
    return edge_;
}
}
