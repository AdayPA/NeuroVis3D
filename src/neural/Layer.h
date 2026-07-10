#pragma once

#include <cstddef>
#include <string_view>

namespace neurovis
{
enum class LayerKind
{
    Input,
    Dense,
    Output
};

class Layer
{
public:
    Layer(LayerKind kind, std::size_t unitCount)
        : kind_(kind),
          unitCount_(unitCount)
    {
    }

    virtual ~Layer() = default;

    Layer(const Layer&) = default;
    Layer& operator=(const Layer&) = default;
    Layer(Layer&&) noexcept = default;
    Layer& operator=(Layer&&) noexcept = default;

    [[nodiscard]] LayerKind Kind() const
    {
        return kind_;
    }

    [[nodiscard]] std::size_t UnitCount() const
    {
        return unitCount_;
    }

    [[nodiscard]] virtual std::string_view Name() const = 0;

private:
    LayerKind kind_{LayerKind::Dense};
    std::size_t unitCount_{0};
};
}
