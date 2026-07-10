#pragma once

#include "geometry/Mesh.h"

#include <cstdint>
#include <memory>

namespace neurovis
{
class SphereMesh final
{
public:
    [[nodiscard]] static std::unique_ptr<Mesh> Create(std::uint32_t latitudeSegments, std::uint32_t longitudeSegments);

    SphereMesh() = delete;
};
}
