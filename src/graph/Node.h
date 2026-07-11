#pragma once

#include "math/Transform.h"

#include <glm/vec3.hpp>

#include <cstdint>
#include <memory>

namespace neurovis
{
class Graph;

enum class NodeType
{
    Input,
    Dense,
    Convolution,
    Pooling,
    Activation,
    BatchNorm,
    Flatten,
    Output,
    Soma,
    Dendrite,
    Operation
};

struct Node final
{
    std::uint32_t id{0};
    NodeType type{NodeType::Dense};
    Transform transform{};
    glm::vec3 color{0.25F, 0.55F, 1.0F};
    float radius{0.25F};
    bool selected{false};
    bool hovered{false};
    bool visible{true};
    std::shared_ptr<Graph> childGraph{};
};
}
