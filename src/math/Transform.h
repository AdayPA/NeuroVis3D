#pragma once

#include <glm/mat4x4.hpp>
#include <glm/vec3.hpp>
#include <glm/gtc/matrix_transform.hpp>

namespace neurovis
{
struct Transform final
{
    glm::vec3 position{0.0F, 0.0F, 0.0F};
    glm::vec3 rotation{0.0F, 0.0F, 0.0F};
    glm::vec3 scale{1.0F, 1.0F, 1.0F};

    [[nodiscard]] glm::mat4 ModelMatrix() const
    {
        glm::mat4 model{1.0F};
        model = glm::translate(model, position);
        model = glm::rotate(model, rotation.x, glm::vec3{1.0F, 0.0F, 0.0F});
        model = glm::rotate(model, rotation.y, glm::vec3{0.0F, 1.0F, 0.0F});
        model = glm::rotate(model, rotation.z, glm::vec3{0.0F, 0.0F, 1.0F});
        model = glm::scale(model, scale);
        return model;
    }
};
}
