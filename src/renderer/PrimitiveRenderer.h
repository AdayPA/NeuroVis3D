#pragma once

#include "camera/Camera.h"
#include "geometry/Mesh.h"
#include "renderer/Material.h"
#include "renderer/Shader.h"

#include <glm/mat4x4.hpp>
#include <glm/vec3.hpp>

#include <cstdint>

namespace neurovis
{
struct PrimitiveRenderResult final
{
    std::uint32_t drawCalls{0};
    std::uint32_t triangleCount{0};
};

class PrimitiveRenderer final
{
public:
    PrimitiveRenderer() = default;

    [[nodiscard]] PrimitiveRenderResult RenderSphere(const Mesh& mesh,
                                                     const Shader& shader,
                                                     const Camera& camera,
                                                     float aspectRatio,
                                                     const glm::mat4& model,
                                                     const Material& material) const
    {
        shader.Use();
        shader.SetMat4("uModel", model);
        shader.SetMat4("uView", camera.ViewMatrix());
        shader.SetMat4("uProjection", camera.ProjectionMatrix(aspectRatio));
        shader.SetVec3("uMaterialColor", material.color);
        shader.SetVec3("uLightDirection", glm::vec3{-0.35F, -1.0F, -0.45F});

        mesh.Draw();

        PrimitiveRenderResult result;
        result.drawCalls = 1;
        result.triangleCount = mesh.TriangleCount();
        return result;
    }
};
}
