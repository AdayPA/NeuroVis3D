#include "geometry/AxisMesh.h"

#include <algorithm>
#include <vector>

namespace neurovis
{
std::unique_ptr<Mesh> AxisMesh::Create(const float length)
{
    const float axisLength = std::max(0.001F, length);
    const glm::vec3 normal{0.0F, 1.0F, 0.0F};

    std::vector<Vertex> vertices{
        Vertex{{0.0F, 0.01F, 0.0F}, normal, {1.0F, 0.12F, 0.10F}},
        Vertex{{axisLength, 0.01F, 0.0F}, normal, {1.0F, 0.12F, 0.10F}},

        Vertex{{0.0F, 0.01F, 0.0F}, normal, {0.2F, 0.9F, 0.25F}},
        Vertex{{0.0F, axisLength, 0.0F}, normal, {0.2F, 0.9F, 0.25F}},

        Vertex{{0.0F, 0.01F, 0.0F}, normal, {0.2F, 0.45F, 1.0F}},
        Vertex{{0.0F, 0.01F, axisLength}, normal, {0.2F, 0.45F, 1.0F}},
    };

    auto mesh = std::make_unique<Mesh>();
    mesh->UploadVertices(vertices, GL_LINES);
    return mesh;
}
}
