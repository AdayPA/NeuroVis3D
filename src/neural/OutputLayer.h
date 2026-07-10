#pragma once

#include "neural/Layer.h"

namespace neurovis
{
class OutputLayer final : public Layer
{
public:
    explicit OutputLayer(std::size_t unitCount)
        : Layer(LayerKind::Output, unitCount)
    {
    }

    [[nodiscard]] std::string_view Name() const override
    {
        return "Output";
    }
};
}
