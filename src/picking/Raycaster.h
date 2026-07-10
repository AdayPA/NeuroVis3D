#pragma once

#include "picking/PickingResult.h"
#include "picking/Ray.h"

namespace neurovis
{
class Graph;

class Raycaster final
{
public:
    Raycaster() = default;

    [[nodiscard]] PickingResult Cast(const Ray& ray, const Graph& graph) const;
};
}
