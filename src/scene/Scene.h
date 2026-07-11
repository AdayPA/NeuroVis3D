#pragma once

#include "graph/Graph.h"
#include "view/GraphNavigator.h"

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
    bool SelectNodeAt(const Camera& camera, float aspectRatio, int viewportWidth, int viewportHeight, double mouseX, double mouseY);
    bool HoverNodeAt(const Camera& camera, float aspectRatio, int viewportWidth, int viewportHeight, double mouseX, double mouseY);
    bool SelectNodeById(std::uint32_t nodeId);
    bool EnterSelectedChild();
    bool NavigateBack();
    bool NavigateToDepth(std::size_t depth);
    bool FrameSelectedNode();
    void FrameCurrentGraph();
    void SetNodeTypeVisible(NodeType type, bool visible);

    [[nodiscard]] const Graph& GetGraph() const;
    [[nodiscard]] Graph& GetGraph();
    [[nodiscard]] DemoScene ActiveDemo() const;
    [[nodiscard]] glm::vec3 GraphCenter() const;
    [[nodiscard]] float GraphRadius() const;
    [[nodiscard]] bool ConsumeCameraFrameRequest();
    [[nodiscard]] bool CanNavigateBack() const;
    [[nodiscard]] const Node* SelectedNode() const;
    [[nodiscard]] GraphView CurrentView() const;

private:
    void Rebuild();
    void UpdateBounds();
    [[nodiscard]] static Graph BuildMLPDemo();
    [[nodiscard]] static Graph BuildCNNDemo();
    [[nodiscard]] static Graph BuildDendroNNDemo();
    void ApplyVisibility(Graph& graph, NodeType type, bool visible);

    Graph graph_;
    GraphNavigator navigator_;
    DemoScene activeDemo_{DemoScene::MLP};
    glm::vec3 graphCenter_{0.0F, 1.0F, 0.0F};
    float graphRadius_{6.0F};
    bool cameraFrameRequested_{true};
};
}
