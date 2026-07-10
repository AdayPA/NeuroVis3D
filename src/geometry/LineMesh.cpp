#include "geometry/LineMesh.h"

namespace neurovis
{
std::unique_ptr<Mesh> LineMesh::Create(const glm::vec3& start, const glm::vec3& end, const glm::vec3& color)
{
    (void)start;
    (void)end;
    (void)color;
    return std::make_unique<Mesh>();
}
}
