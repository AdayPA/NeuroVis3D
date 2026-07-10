#pragma once

#include "neural/Neuron.h"
#include "neural/Synapse.h"

#include <span>
#include <vector>

namespace neurovis
{
class Network final
{
public:
    Network() = default;

    Neuron& AddNeuron(const Neuron& neuron);
    Synapse& AddSynapse(const Synapse& synapse);
    void Clear();

    [[nodiscard]] std::span<const Neuron> Neurons() const;
    [[nodiscard]] std::span<const Synapse> Synapses() const;

private:
    std::vector<Neuron> neurons_;
    std::vector<Synapse> synapses_;
};
}
