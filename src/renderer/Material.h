#pragma once

#include <glm/vec3.hpp>

namespace neurovis
{
struct Material final
{
    glm::vec3 color{0.8F, 0.85F, 1.0F};
    glm::vec3 emissive{0.0F, 0.0F, 0.0F};
    float roughness{1.0F};
    float metallic{0.0F};
};
}
