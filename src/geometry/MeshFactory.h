#pragma once

#include "geometry/Mesh.h"

#include <glm/vec3.hpp>

#include <memory>
#include <utility>

namespace neurovis
{
class MeshFactory final
{
public:
    [[nodiscard]] static std::unique_ptr<Mesh> CreateSphere(std::uint32_t latitudeSegments, std::uint32_t longitudeSegments);
    [[nodiscard]] static std::unique_ptr<Mesh> CreateGrid(std::uint32_t cellsPerAxis, float spacing);
    [[nodiscard]] static std::unique_ptr<Mesh> CreateAxis(float length);
    [[nodiscard]] static std::unique_ptr<Mesh> CreateLine(const glm::vec3& start, const glm::vec3& end, const glm::vec3& color);

    MeshFactory() = delete;
};
}
