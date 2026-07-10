#include "neural/Network.h"

namespace neurovis
{
Neuron& Network::AddNeuron(const Neuron& neuron)
{
    neurons_.push_back(neuron);
    return neurons_.back();
}

Synapse& Network::AddSynapse(const Synapse& synapse)
{
    synapses_.push_back(synapse);
    return synapses_.back();
}

void Network::Clear()
{
    neurons_.clear();
    synapses_.clear();
}

std::span<const Neuron> Network::Neurons() const
{
    return neurons_;
}

std::span<const Synapse> Network::Synapses() const
{
    return synapses_;
}
}
