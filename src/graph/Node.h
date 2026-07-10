#pragma once

#include <glm/vec3.hpp>

#include <cstdint>

namespace neurovis
{
struct Node final
{
    std::uint32_t id{0};
    glm::vec3 position{0.0F, 0.0F, 0.0F};
    glm::vec3 color{0.25F, 0.55F, 1.0F};
    float radius{0.25F};
};
}
