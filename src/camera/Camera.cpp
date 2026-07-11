#include "camera/Camera.h"

#include <glm/common.hpp>
#include <glm/ext/scalar_constants.hpp>
#include <glm/exponential.hpp>
#include <glm/geometric.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/trigonometric.hpp>

#include <algorithm>

namespace neurovis
{
Camera::Camera()
{
    UpdatePosition();
}

void Camera::SetTarget(const glm::vec3& target)
{
    target_ = target;
    desiredTarget_ = target;
    UpdatePosition();
}

void Camera::SetDistance(const float distance)
{
    distance_ = std::max(0.05F, distance);
    desiredDistance_ = distance_;
    UpdatePosition();
}

void Camera::SetPerspective(const float verticalFovDegrees, const float nearPlane, const float farPlane)
{
    verticalFovDegrees_ = glm::clamp(verticalFovDegrees, 10.0F, 120.0F);
    nearPlane_ = std::max(0.001F, nearPlane);
    farPlane_ = std::max(nearPlane_ + 1.0F, farPlane);
}

void Camera::Orbit(const float deltaYawRadians, const float deltaPitchRadians)
{
    yaw_ += deltaYawRadians;
    desiredYaw_ = yaw_;

    constexpr float pitchLimit = glm::half_pi<float>() - 0.01F;
    pitch_ = glm::clamp(pitch_ + deltaPitchRadians, -pitchLimit, pitchLimit);
    desiredPitch_ = pitch_;

    UpdatePosition();
}

void Camera::Pan(const float deltaX, const float deltaY)
{
    const glm::vec3 forward = glm::normalize(target_ - position_);
    const glm::vec3 right = glm::normalize(glm::cross(forward, glm::vec3{0.0F, 1.0F, 0.0F}));
    const glm::vec3 up = glm::normalize(glm::cross(right, forward));
    const float panScale = distance_ * 0.0015F;

    target_ += (-right * deltaX + up * deltaY) * panScale;
    desiredTarget_ = target_;
    UpdatePosition();
}

void Camera::Zoom(const float amount)
{
    SetDistance(distance_ * std::max(0.05F, 1.0F - amount * 0.1F));
}

void Camera::Frame(const glm::vec3& target, const float radius)
{
    desiredTarget_ = target;
    desiredDistance_ = std::max(4.0F, radius * 1.65F);
    desiredYaw_ = -0.55F;
    desiredPitch_ = 0.38F;
    UpdatePosition();
}

void Camera::Update(const float deltaSeconds)
{
    const float alpha = 1.0F - glm::exp(-10.0F * std::max(0.0F, deltaSeconds));
    target_ = glm::mix(target_, desiredTarget_, alpha);
    distance_ = glm::mix(distance_, desiredDistance_, alpha);
    yaw_ = glm::mix(yaw_, desiredYaw_, alpha);
    pitch_ = glm::mix(pitch_, desiredPitch_, alpha);
    UpdatePosition();
}

glm::mat4 Camera::ViewMatrix() const
{
    return glm::lookAt(position_, target_, glm::vec3{0.0F, 1.0F, 0.0F});
}

glm::mat4 Camera::ProjectionMatrix(const float aspectRatio) const
{
    return glm::perspective(glm::radians(verticalFovDegrees_), std::max(0.001F, aspectRatio), nearPlane_, farPlane_);
}

const glm::vec3& Camera::Position() const
{
    return position_;
}

const glm::vec3& Camera::Target() const
{
    return target_;
}

float Camera::Distance() const
{
    return distance_;
}

float Camera::Yaw() const
{
    return yaw_;
}

float Camera::Pitch() const
{
    return pitch_;
}

void Camera::UpdatePosition()
{
    const float cosPitch = glm::cos(pitch_);
    const glm::vec3 offset{
        distance_ * cosPitch * glm::sin(yaw_),
        distance_ * glm::sin(pitch_),
        distance_ * cosPitch * glm::cos(yaw_)
    };

    position_ = target_ + offset;
}
}
