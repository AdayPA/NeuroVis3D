#pragma once

#include <glm/vec3.hpp>

namespace neurovis
{
struct Ray final
{
    glm::vec3 origin{0.0F, 0.0F, 0.0F};
    glm::vec3 direction{0.0F, 0.0F, -1.0F};
};
}
