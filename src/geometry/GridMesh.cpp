#include "geometry/GridMesh.h"

namespace neurovis
{
std::unique_ptr<Mesh> GridMesh::Create(const std::uint32_t cellsPerAxis, const float spacing)
{
    (void)cellsPerAxis;
    (void)spacing;
    return std::make_unique<Mesh>();
}
}
