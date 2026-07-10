#pragma once

#include "neural/Layer.h"

namespace neurovis
{
class InputLayer final : public Layer
{
public:
    explicit InputLayer(std::size_t unitCount)
        : Layer(LayerKind::Input, unitCount)
    {
    }

    [[nodiscard]] std::string_view Name() const override
    {
        return "Input";
    }
};
}
