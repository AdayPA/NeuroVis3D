#pragma once

#include <glm/vec3.hpp>

#include <cstdint>

namespace neurovis
{
enum class EdgeType
{
    Connection,
    TensorFlow,
    Dendritic,
    Internal
};

struct Edge final
{
    std::uint32_t id{0};
    EdgeType type{EdgeType::Connection};
    std::uint32_t sourceNodeId{0};
    std::uint32_t destinationNodeId{0};
    float weight{1.0F};
    glm::vec3 color{0.65F, 0.70F, 0.78F};
    bool visible{true};
};
}
