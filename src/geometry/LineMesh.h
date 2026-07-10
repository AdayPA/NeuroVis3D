#pragma once

#include "geometry/Mesh.h"

#include <glm/vec3.hpp>

#include <memory>

namespace neurovis
{
class LineMesh final
{
public:
    [[nodiscard]] static std::unique_ptr<Mesh> Create(const glm::vec3& start, const glm::vec3& end, const glm::vec3& color);

    LineMesh() = delete;
};
}
