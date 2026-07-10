#include "geometry/MeshFactory.h"

#include "geometry/AxisMesh.h"
#include "geometry/GridMesh.h"
#include "geometry/LineMesh.h"
#include "geometry/SphereMesh.h"

namespace neurovis
{
std::unique_ptr<Mesh> MeshFactory::CreateSphere(const std::uint32_t latitudeSegments, const std::uint32_t longitudeSegments)
{
    return SphereMesh::Create(latitudeSegments, longitudeSegments);
}

std::unique_ptr<Mesh> MeshFactory::CreateGrid(const std::uint32_t cellsPerAxis, const float spacing)
{
    return GridMesh::Create(cellsPerAxis, spacing);
}

std::unique_ptr<Mesh> MeshFactory::CreateAxis(const float length)
{
    return AxisMesh::Create(length);
}

std::unique_ptr<Mesh> MeshFactory::CreateLine(const glm::vec3& start, const glm::vec3& end, const glm::vec3& color)
{
    return LineMesh::Create(start, end, color);
}
}
