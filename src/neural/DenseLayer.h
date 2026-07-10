#pragma once

#include "neural/Layer.h"

namespace neurovis
{
class DenseLayer final : public Layer
{
public:
    explicit DenseLayer(std::size_t unitCount)
        : Layer(LayerKind::Dense, unitCount)
    {
    }

    [[nodiscard]] std::string_view Name() const override
    {
        return "Dense";
    }
};
}
