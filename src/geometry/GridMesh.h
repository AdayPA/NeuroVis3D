#pragma once

#include "geometry/Mesh.h"

#include <cstdint>
#include <memory>

namespace neurovis
{
class GridMesh final
{
public:
    [[nodiscard]] static std::unique_ptr<Mesh> Create(std::uint32_t cellsPerAxis, float spacing);

    GridMesh() = delete;
};
}
