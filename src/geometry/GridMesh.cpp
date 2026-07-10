#include "geometry/GridMesh.h"

#include <algorithm>
#include <vector>

namespace neurovis
{
std::unique_ptr<Mesh> GridMesh::Create(const std::uint32_t cellsPerAxis, const float spacing)
{
    const std::uint32_t cells = std::max(1U, cellsPerAxis);
    const float step = std::max(0.001F, spacing);
    const float halfExtent = static_cast<float>(cells) * step * 0.5F;
    const glm::vec3 gridColor{0.22F, 0.23F, 0.25F};
    const glm::vec3 normal{0.0F, 1.0F, 0.0F};

    std::vector<Vertex> vertices;
    vertices.reserve(static_cast<std::size_t>((cells + 1U) * 4U));

    for (std::uint32_t i = 0; i <= cells; ++i)
    {
        const float offset = -halfExtent + static_cast<float>(i) * step;

        vertices.push_back(Vertex{{-halfExtent, 0.0F, offset}, normal, gridColor});
        vertices.push_back(Vertex{{halfExtent, 0.0F, offset}, normal, gridColor});

        vertices.push_back(Vertex{{offset, 0.0F, -halfExtent}, normal, gridColor});
        vertices.push_back(Vertex{{offset, 0.0F, halfExtent}, normal, gridColor});
    }

    auto mesh = std::make_unique<Mesh>();
    mesh->UploadVertices(vertices, GL_LINES);
    return mesh;
}
}
