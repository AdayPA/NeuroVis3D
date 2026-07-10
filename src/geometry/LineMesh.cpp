#include "geometry/LineMesh.h"

#include <vector>

namespace neurovis
{
std::unique_ptr<Mesh> LineMesh::Create(const glm::vec3& start, const glm::vec3& end, const glm::vec3& color)
{
    const glm::vec3 normal{0.0F, 1.0F, 0.0F};
    const std::vector<Vertex> vertices{
        Vertex{start, normal, color},
        Vertex{end, normal, color}
    };

    auto mesh = std::make_unique<Mesh>();
    mesh->UploadVertices(vertices, GL_LINES);
    return mesh;
}
}
