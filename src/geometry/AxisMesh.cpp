#include "geometry/AxisMesh.h"

namespace neurovis
{
std::unique_ptr<Mesh> AxisMesh::Create(const float length)
{
    (void)length;
    return std::make_unique<Mesh>();
}
}
