#pragma once

#include "camera/Camera.h"
#include "graph/Graph.h"
#include "view/GraphView.h"

#include <glm/mat4x4.hpp>
#include <glm/vec4.hpp>

#include <algorithm>
#include <cmath>
#include <cstdint>
#include <limits>
#include <optional>
#include <sstream>
#include <string>
#include <vector>

namespace neurovis
{
class GraphNavigator final
{
public:
    void SetRoot(Graph* graph)
    {
        root_ = graph;
        stack_.clear();
        ClearSelection();
    }

    [[nodiscard]] GraphView CurrentView() const
    {
        return GraphView{CurrentGraph(), BuildPath()};
    }

    [[nodiscard]] Graph* CurrentGraph() const
    {
        Graph* graph = root_;
        for (const std::uint32_t nodeId : stack_)
        {
            if (graph == nullptr)
            {
                return nullptr;
            }

            Node* node = graph->FindNode(nodeId);
            if (node == nullptr || !node->childGraph)
            {
                return nullptr;
            }

            graph = node->childGraph.get();
        }

        return graph;
    }

    [[nodiscard]] bool CanGoBack() const
    {
        return !stack_.empty();
    }

    bool GoBack()
    {
        if (stack_.empty())
        {
            return false;
        }

        stack_.pop_back();
        ClearSelection();
        return true;
    }

    bool NavigateToDepth(const std::size_t depth)
    {
        if (depth == 0)
        {
            stack_.clear();
            ClearSelection();
            return true;
        }

        if (depth > stack_.size())
        {
            return false;
        }

        stack_.resize(depth);
        ClearSelection();
        return true;
    }

    bool EnterSelectedChild()
    {
        Graph* graph = CurrentGraph();
        if (graph == nullptr || !selectedNodeId_.has_value())
        {
            return false;
        }

        Node* node = graph->FindNode(*selectedNodeId_);
        if (node == nullptr || !node->childGraph)
        {
            return false;
        }

        stack_.push_back(node->id);
        ClearSelection();
        return true;
    }

    [[nodiscard]] const Node* SelectedNode() const
    {
        const Graph* graph = CurrentGraph();
        if (graph == nullptr || !selectedNodeId_.has_value())
        {
            return nullptr;
        }

        return graph->FindNode(*selectedNodeId_);
    }

    [[nodiscard]] std::optional<std::uint32_t> SelectedNodeId() const
    {
        return selectedNodeId_;
    }

    bool SelectNodeById(const std::uint32_t nodeId)
    {
        Graph* graph = CurrentGraph();
        if (graph == nullptr)
        {
            return false;
        }

        Node* node = graph->FindNode(nodeId);
        if (node == nullptr || !node->visible)
        {
            return false;
        }

        ClearSelection();
        node->selected = true;
        selectedNodeId_ = node->id;
        return true;
    }

    bool UpdateHoverAt(const Camera& camera,
                       float aspectRatio,
                       int viewportWidth,
                       int viewportHeight,
                       double mouseX,
                       double mouseY)
    {
        Graph* graph = CurrentGraph();
        if (graph == nullptr)
        {
            return false;
        }

        for (Node& node : graph->MutableNodes())
        {
            node.hovered = false;
        }

        Node* node = PickNode(camera, aspectRatio, viewportWidth, viewportHeight, mouseX, mouseY);
        if (node == nullptr)
        {
            return false;
        }

        node->hovered = true;
        return true;
    }

    bool SelectNodeAt(const Camera& camera,
                      float aspectRatio,
                      int viewportWidth,
                      int viewportHeight,
                      double mouseX,
                      double mouseY)
    {
        Node* nearestNode = PickNode(camera, aspectRatio, viewportWidth, viewportHeight, mouseX, mouseY);
        ClearSelection();
        if (nearestNode == nullptr)
        {
            return false;
        }

        nearestNode->selected = true;
        selectedNodeId_ = nearestNode->id;
        return true;
    }

private:
    [[nodiscard]] std::vector<GraphPathEntry> BuildPath() const
    {
        std::vector<GraphPathEntry> path;
        path.push_back({0, root_ != nullptr ? root_->Name() : "Network"});

        Graph* graph = root_;
        for (const std::uint32_t nodeId : stack_)
        {
            if (graph == nullptr)
            {
                break;
            }

            Node* node = graph->FindNode(nodeId);
            if (node == nullptr)
            {
                break;
            }

            path.push_back({node->id, LabelForNode(*node)});
            graph = node->childGraph ? node->childGraph.get() : nullptr;
        }

        return path;
    }

    void ClearSelection()
    {
        Graph* graph = CurrentGraph();
        if (graph != nullptr)
        {
            for (Node& node : graph->MutableNodes())
            {
                node.selected = false;
            }
        }

        selectedNodeId_.reset();
    }

    [[nodiscard]] static std::string LabelForNode(const Node& node)
    {
        std::ostringstream stream;
        stream << NodeTypeName(node.type) << ' ' << node.id;
        return stream.str();
    }

    [[nodiscard]] static const char* NodeTypeName(const NodeType type)
    {
        switch (type)
        {
            case NodeType::Input:
                return "Input";
            case NodeType::Dense:
                return "Neuron";
            case NodeType::Convolution:
                return "Convolution";
            case NodeType::Pooling:
                return "Pooling";
            case NodeType::Activation:
                return "Activation";
            case NodeType::BatchNorm:
                return "BatchNorm";
            case NodeType::Flatten:
                return "Flatten";
            case NodeType::Output:
                return "Output";
            case NodeType::Soma:
                return "Soma";
            case NodeType::Dendrite:
                return "Dendrite";
            case NodeType::Operation:
                return "Operation";
        }

        return "Node";
    }

    Graph* root_{nullptr};
    std::vector<std::uint32_t> stack_{};
    std::optional<std::uint32_t> selectedNodeId_{};

    Node* PickNode(const Camera& camera,
                   const float aspectRatio,
                   const int viewportWidth,
                   const int viewportHeight,
                   const double mouseX,
                   const double mouseY) const
    {
        Graph* graph = CurrentGraph();
        if (graph == nullptr || viewportWidth <= 0 || viewportHeight <= 0)
        {
            return nullptr;
        }

        const glm::mat4 viewProjection = camera.ProjectionMatrix(aspectRatio) * camera.ViewMatrix();
        const float flippedY = static_cast<float>(viewportHeight) - static_cast<float>(mouseY);

        Node* nearestNode = nullptr;
        float nearestDistance = std::numeric_limits<float>::max();

        for (Node& node : graph->MutableNodes())
        {
            if (!node.visible)
            {
                continue;
            }

            const glm::vec4 clip = viewProjection * glm::vec4{node.transform.position, 1.0F};
            if (clip.w <= 0.0F)
            {
                continue;
            }

            const glm::vec3 ndc = glm::vec3{clip} / clip.w;
            if (ndc.z < -1.0F || ndc.z > 1.0F)
            {
                continue;
            }

            const float screenX = (ndc.x * 0.5F + 0.5F) * static_cast<float>(viewportWidth);
            const float screenY = (ndc.y * 0.5F + 0.5F) * static_cast<float>(viewportHeight);
            const float dx = screenX - static_cast<float>(mouseX);
            const float dy = screenY - flippedY;
            const float distance = std::sqrt(dx * dx + dy * dy);
            const float threshold = std::max(18.0F, node.radius * 105.0F);

            if (distance <= threshold && distance < nearestDistance)
            {
                nearestNode = &node;
                nearestDistance = distance;
            }
        }

        return nearestNode;
    }
};
}
