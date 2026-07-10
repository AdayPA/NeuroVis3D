#pragma once

#include "geometry/Mesh.h"

#include <memory>

namespace neurovis
{
class AxisMesh final
{
public:
    [[nodiscard]] static std::unique_ptr<Mesh> Create(float length);

    AxisMesh() = delete;
};
}
