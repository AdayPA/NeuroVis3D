#pragma once

#include "graph/Graph.h"

#include <glm/vec3.hpp>

namespace neurovis
{
enum class DemoScene
{
    MLP,
    CNN,
    DendroNN
};

class Scene final
{
public:
    Scene();

    void Update(float deltaSeconds);
    void SetActiveDemo(DemoScene demo);

    [[nodiscard]] const Graph& GetGraph() const;
    [[nodiscard]] Graph& GetGraph();
    [[nodiscard]] DemoScene ActiveDemo() const;
    [[nodiscard]] glm::vec3 GraphCenter() const;
    [[nodiscard]] float GraphRadius() const;
    [[nodiscard]] bool ConsumeCameraFrameRequest();

private:
    void Rebuild();
    void UpdateBounds();
    [[nodiscard]] static Graph BuildMLPDemo();
    [[nodiscard]] static Graph BuildCNNDemo();
    [[nodiscard]] static Graph BuildDendroNNDemo();

    Graph graph_;
    DemoScene activeDemo_{DemoScene::MLP};
    glm::vec3 graphCenter_{0.0F, 1.0F, 0.0F};
    float graphRadius_{6.0F};
    bool cameraFrameRequested_{true};
};
}
