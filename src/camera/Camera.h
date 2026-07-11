#pragma once

#include <glm/mat4x4.hpp>
#include <glm/vec3.hpp>

namespace neurovis
{
class Camera final
{
public:
    Camera();

    void SetTarget(const glm::vec3& target);
    void SetDistance(float distance);
    void SetPerspective(float verticalFovDegrees, float nearPlane, float farPlane);

    void Orbit(float deltaYawRadians, float deltaPitchRadians);
    void Pan(float deltaX, float deltaY);
    void Zoom(float amount);
    void Frame(const glm::vec3& target, float radius);
    void Update(float deltaSeconds);

    [[nodiscard]] glm::mat4 ViewMatrix() const;
    [[nodiscard]] glm::mat4 ProjectionMatrix(float aspectRatio) const;
    [[nodiscard]] const glm::vec3& Position() const;
    [[nodiscard]] const glm::vec3& Target() const;
    [[nodiscard]] float Distance() const;
    [[nodiscard]] float Yaw() const;
    [[nodiscard]] float Pitch() const;

private:
    void UpdatePosition();

    glm::vec3 target_{0.0F, 1.0F, 0.0F};
    glm::vec3 desiredTarget_{0.0F, 1.0F, 0.0F};
    glm::vec3 position_{0.0F, 0.0F, 9.5F};
    float distance_{9.5F};
    float desiredDistance_{9.5F};
    float yaw_{-0.55F};
    float desiredYaw_{-0.55F};
    float pitch_{0.38F};
    float desiredPitch_{0.38F};
    float verticalFovDegrees_{45.0F};
    float nearPlane_{0.1F};
    float farPlane_{1000.0F};
};
}
