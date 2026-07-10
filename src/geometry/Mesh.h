#pragma once

#include <glad/glad.h>

#include <glm/vec3.hpp>

#include <cstdint>
#include <span>
#include <vector>

namespace neurovis
{
struct Vertex final
{
    glm::vec3 position{0.0F, 0.0F, 0.0F};
    glm::vec3 normal{0.0F, 1.0F, 0.0F};
    glm::vec3 color{1.0F, 1.0F, 1.0F};
};

class Mesh final
{
public:
    Mesh() = default;
    ~Mesh();

    Mesh(const Mesh&) = delete;
    Mesh& operator=(const Mesh&) = delete;
    Mesh(Mesh&& other) noexcept;
    Mesh& operator=(Mesh&& other) noexcept;

    void UploadIndexed(std::span<const Vertex> vertices, std::span<const std::uint32_t> indices, GLenum primitiveMode);
    void UploadVertices(std::span<const Vertex> vertices, GLenum primitiveMode);
    void Draw() const;
    void Reset() noexcept;

    [[nodiscard]] bool IsEmpty() const;
    [[nodiscard]] std::uint32_t TriangleCount() const;

private:
    GLuint vao_{0};
    GLuint vbo_{0};
    GLuint ebo_{0};
    GLsizei vertexCount_{0};
    GLsizei indexCount_{0};
    GLenum primitiveMode_{GL_TRIANGLES};
    bool indexed_{false};
};
}
