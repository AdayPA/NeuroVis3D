#pragma once

#include <glm/vec3.hpp>

#include <cstdint>
#include <limits>

namespace neurovis
{
struct PickingResult final
{
    bool hit{false};
    std::uint32_t nodeId{0};
    float distance{std::numeric_limits<float>::max()};
    glm::vec3 worldPosition{0.0F, 0.0F, 0.0F};
};
}
