#include "geometry/SphereMesh.h"

#include <glm/geometric.hpp>

#include <algorithm>
#include <cmath>
#include <numbers>
#include <vector>

namespace neurovis
{
std::unique_ptr<Mesh> SphereMesh::Create(const std::uint32_t latitudeSegments, const std::uint32_t longitudeSegments)
{
    const std::uint32_t latitudes = std::max(3U, latitudeSegments);
    const std::uint32_t longitudes = std::max(3U, longitudeSegments);

    std::vector<Vertex> vertices;
    vertices.reserve(static_cast<std::size_t>((latitudes + 1U) * (longitudes + 1U)));

    constexpr float radius = 1.0F;
    constexpr glm::vec3 vertexColor{1.0F, 1.0F, 1.0F};

    for (std::uint32_t lat = 0; lat <= latitudes; ++lat)
    {
        const float v = static_cast<float>(lat) / static_cast<float>(latitudes);
        const float theta = v * std::numbers::pi_v<float>;
        const float sinTheta = std::sin(theta);
        const float cosTheta = std::cos(theta);

        for (std::uint32_t lon = 0; lon <= longitudes; ++lon)
        {
            const float u = static_cast<float>(lon) / static_cast<float>(longitudes);
            const float phi = u * std::numbers::pi_v<float> * 2.0F;
            const float sinPhi = std::sin(phi);
            const float cosPhi = std::cos(phi);

            glm::vec3 normal{
                sinTheta * cosPhi,
                cosTheta,
                sinTheta * sinPhi
            };

            vertices.push_back(Vertex{
                normal * radius,
                glm::normalize(normal),
                vertexColor
            });
        }
    }

    std::vector<std::uint32_t> indices;
    indices.reserve(static_cast<std::size_t>(latitudes * longitudes * 6U));

    const std::uint32_t rowStride = longitudes + 1U;
    for (std::uint32_t lat = 0; lat < latitudes; ++lat)
    {
        for (std::uint32_t lon = 0; lon < longitudes; ++lon)
        {
            const std::uint32_t current = lat * rowStride + lon;
            const std::uint32_t next = current + rowStride;

            indices.push_back(current);
            indices.push_back(next);
            indices.push_back(current + 1U);

            indices.push_back(current + 1U);
            indices.push_back(next);
            indices.push_back(next + 1U);
        }
    }

    auto mesh = std::make_unique<Mesh>();
    mesh->UploadIndexed(vertices, indices, GL_TRIANGLES);
    return mesh;
}
}
