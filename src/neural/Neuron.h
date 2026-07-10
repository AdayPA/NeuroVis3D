#pragma once

#include "graph/Node.h"

namespace neurovis
{
class Neuron final
{
public:
    Neuron();
    explicit Neuron(const Node& node);

    [[nodiscard]] const Node& GraphNode() const;
    [[nodiscard]] Node& GraphNode();

private:
    Node node_;
};
}
