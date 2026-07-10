#include "geometry/SphereMesh.h"

namespace neurovis
{
std::unique_ptr<Mesh> SphereMesh::Create(const std::uint32_t latitudeSegments, const std::uint32_t longitudeSegments)
{
    (void)latitudeSegments;
    (void)longitudeSegments;
    return std::make_unique<Mesh>();
}
}
