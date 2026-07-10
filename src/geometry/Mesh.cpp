#include "geometry/Mesh.h"

#include <cstddef>
#include <limits>
#include <stdexcept>
#include <utility>

namespace neurovis
{
namespace
{
GLsizei CheckedCount(const std::size_t count)
{
    if (count > static_cast<std::size_t>(std::numeric_limits<GLsizei>::max()))
    {
        throw std::runtime_error("Mesh buffer exceeds GLsizei capacity");
    }

    return static_cast<GLsizei>(count);
}

GLsizeiptr CheckedSize(const std::size_t bytes)
{
    if (bytes > static_cast<std::size_t>(std::numeric_limits<GLsizeiptr>::max()))
    {
        throw std::runtime_error("Mesh buffer exceeds GLsizeiptr capacity");
    }

    return static_cast<GLsizeiptr>(bytes);
}

void ConfigureVertexAttributes()
{
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex), reinterpret_cast<void*>(offsetof(Vertex, position)));

    glEnableVertexAttribArray(1);
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex), reinterpret_cast<void*>(offsetof(Vertex, normal)));

    glEnableVertexAttribArray(2);
    glVertexAttribPointer(2, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex), reinterpret_cast<void*>(offsetof(Vertex, color)));
}
}

Mesh::~Mesh()
{
    Reset();
}

Mesh::Mesh(Mesh&& other) noexcept
    : vao_(std::exchange(other.vao_, 0)),
      vbo_(std::exchange(other.vbo_, 0)),
      ebo_(std::exchange(other.ebo_, 0)),
      vertexCount_(std::exchange(other.vertexCount_, 0)),
      indexCount_(std::exchange(other.indexCount_, 0)),
      primitiveMode_(std::exchange(other.primitiveMode_, GL_TRIANGLES)),
      indexed_(std::exchange(other.indexed_, false))
{
}

Mesh& Mesh::operator=(Mesh&& other) noexcept
{
    if (this != &other)
    {
        Reset();
        vao_ = std::exchange(other.vao_, 0);
        vbo_ = std::exchange(other.vbo_, 0);
        ebo_ = std::exchange(other.ebo_, 0);
        vertexCount_ = std::exchange(other.vertexCount_, 0);
        indexCount_ = std::exchange(other.indexCount_, 0);
        primitiveMode_ = std::exchange(other.primitiveMode_, GL_TRIANGLES);
        indexed_ = std::exchange(other.indexed_, false);
    }

    return *this;
}

void Mesh::UploadIndexed(std::span<const Vertex> vertices, std::span<const std::uint32_t> indices, const GLenum primitiveMode)
{
    Reset();

    if (vertices.empty() || indices.empty())
    {
        return;
    }

    vertexCount_ = CheckedCount(vertices.size());
    indexCount_ = CheckedCount(indices.size());
    primitiveMode_ = primitiveMode;
    indexed_ = true;

    glGenVertexArrays(1, &vao_);
    glGenBuffers(1, &vbo_);
    glGenBuffers(1, &ebo_);

    glBindVertexArray(vao_);

    glBindBuffer(GL_ARRAY_BUFFER, vbo_);
    glBufferData(GL_ARRAY_BUFFER, CheckedSize(vertices.size_bytes()), vertices.data(), GL_STATIC_DRAW);

    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, ebo_);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, CheckedSize(indices.size_bytes()), indices.data(), GL_STATIC_DRAW);

    ConfigureVertexAttributes();

    glBindVertexArray(0);
}

void Mesh::UploadVertices(std::span<const Vertex> vertices, const GLenum primitiveMode)
{
    Reset();

    if (vertices.empty())
    {
        return;
    }

    vertexCount_ = CheckedCount(vertices.size());
    indexCount_ = 0;
    primitiveMode_ = primitiveMode;
    indexed_ = false;

    glGenVertexArrays(1, &vao_);
    glGenBuffers(1, &vbo_);

    glBindVertexArray(vao_);

    glBindBuffer(GL_ARRAY_BUFFER, vbo_);
    glBufferData(GL_ARRAY_BUFFER, CheckedSize(vertices.size_bytes()), vertices.data(), GL_STATIC_DRAW);

    ConfigureVertexAttributes();

    glBindVertexArray(0);
}

void Mesh::Draw() const
{
    if (IsEmpty())
    {
        return;
    }

    glBindVertexArray(vao_);

    if (indexed_)
    {
        glDrawElements(primitiveMode_, indexCount_, GL_UNSIGNED_INT, nullptr);
    }
    else
    {
        glDrawArrays(primitiveMode_, 0, vertexCount_);
    }

    glBindVertexArray(0);
}

void Mesh::Reset() noexcept
{
    if (ebo_ != 0)
    {
        glDeleteBuffers(1, &ebo_);
        ebo_ = 0;
    }

    if (vbo_ != 0)
    {
        glDeleteBuffers(1, &vbo_);
        vbo_ = 0;
    }

    if (vao_ != 0)
    {
        glDeleteVertexArrays(1, &vao_);
        vao_ = 0;
    }

    vertexCount_ = 0;
    indexCount_ = 0;
    indexed_ = false;
}

bool Mesh::IsEmpty() const
{
    return vao_ == 0 || (indexed_ ? indexCount_ == 0 : vertexCount_ == 0);
}

std::uint32_t Mesh::TriangleCount() const
{
    if (primitiveMode_ != GL_TRIANGLES)
    {
        return 0;
    }

    const GLsizei count = indexed_ ? indexCount_ : vertexCount_;
    return static_cast<std::uint32_t>(count / 3);
}
}
