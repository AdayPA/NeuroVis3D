#include "picking/Raycaster.h"

#include "graph/Graph.h"

namespace neurovis
{
PickingResult Raycaster::Cast(const Ray& ray, const Graph& graph) const
{
    (void)ray;
    (void)graph;
    return PickingResult{};
}
}
