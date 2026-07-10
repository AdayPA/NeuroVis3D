#pragma once

#include <glad/glad.h>

#include <glm/mat4x4.hpp>
#include <glm/vec3.hpp>

#include <filesystem>
#include <string>
#include <string_view>

namespace neurovis
{
class Shader final
{
public:
    Shader() = default;
    Shader(const std::filesystem::path& vertexPath, const std::filesystem::path& fragmentPath);
    ~Shader();

    Shader(const Shader&) = delete;
    Shader& operator=(const Shader&) = delete;
    Shader(Shader&& other) noexcept;
    Shader& operator=(Shader&& other) noexcept;

    void Load(const std::filesystem::path& vertexPath, const std::filesystem::path& fragmentPath);
    void Use() const;
    void Reset() noexcept;

    void SetMat4(std::string_view name, const glm::mat4& value) const;
    void SetVec3(std::string_view name, const glm::vec3& value) const;
    void SetFloat(std::string_view name, float value) const;
    void SetInt(std::string_view name, int value) const;

    [[nodiscard]] GLuint ProgramId() const;
    [[nodiscard]] bool IsValid() const;

private:
    [[nodiscard]] GLint UniformLocation(std::string_view name) const;

    GLuint programId_{0};
};
}
