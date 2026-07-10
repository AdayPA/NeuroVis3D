#include "neural/Neuron.h"

namespace neurovis
{
Neuron::Neuron() = default;

Neuron::Neuron(const Node& node)
    : node_(node)
{
}

const Node& Neuron::GraphNode() const
{
    return node_;
}

Node& Neuron::GraphNode()
{
    return node_;
}
}
