#include "renderer/Shader.h"

#include <glm/gtc/type_ptr.hpp>

#include <array>
#include <fstream>
#include <sstream>
#include <stdexcept>
#include <utility>

namespace neurovis
{
namespace
{
std::string ReadTextFile(const std::filesystem::path& path)
{
    std::ifstream file(path);
    if (!file)
    {
        throw std::runtime_error("Failed to open shader file: " + path.string());
    }

    std::stringstream stream;
    stream << file.rdbuf();
    return stream.str();
}

GLuint CompileShader(const GLenum type, const std::string& source, const std::filesystem::path& path)
{
    const GLuint shader = glCreateShader(type);
    const char* sourceData = source.c_str();
    glShaderSource(shader, 1, &sourceData, nullptr);
    glCompileShader(shader);

    GLint success = GL_FALSE;
    glGetShaderiv(shader, GL_COMPILE_STATUS, &success);
    if (success == GL_TRUE)
    {
        return shader;
    }

    std::array<char, 2048> infoLog{};
    GLsizei logLength = 0;
    glGetShaderInfoLog(shader, static_cast<GLsizei>(infoLog.size()), &logLength, infoLog.data());
    glDeleteShader(shader);

    throw std::runtime_error("Shader compilation failed for " + path.string() + ": " + std::string(infoLog.data()));
}

void CheckProgramLink(const GLuint program)
{
    GLint success = GL_FALSE;
    glGetProgramiv(program, GL_LINK_STATUS, &success);
    if (success == GL_TRUE)
    {
        return;
    }

    std::array<char, 2048> infoLog{};
    GLsizei logLength = 0;
    glGetProgramInfoLog(program, static_cast<GLsizei>(infoLog.size()), &logLength, infoLog.data());
    throw std::runtime_error("Shader link failed: " + std::string(infoLog.data()));
}
}

Shader::Shader(const std::filesystem::path& vertexPath, const std::filesystem::path& fragmentPath)
{
    Load(vertexPath, fragmentPath);
}

Shader::~Shader()
{
    Reset();
}

Shader::Shader(Shader&& other) noexcept
    : programId_(std::exchange(other.programId_, 0))
{
}

Shader& Shader::operator=(Shader&& other) noexcept
{
    if (this != &other)
    {
        Reset();
        programId_ = std::exchange(other.programId_, 0);
    }

    return *this;
}

void Shader::Load(const std::filesystem::path& vertexPath, const std::filesystem::path& fragmentPath)
{
    Reset();

    const std::string vertexSource = ReadTextFile(vertexPath);
    const std::string fragmentSource = ReadTextFile(fragmentPath);

    const GLuint vertexShader = CompileShader(GL_VERTEX_SHADER, vertexSource, vertexPath);
    const GLuint fragmentShader = CompileShader(GL_FRAGMENT_SHADER, fragmentSource, fragmentPath);

    const GLuint program = glCreateProgram();
    glAttachShader(program, vertexShader);
    glAttachShader(program, fragmentShader);
    glLinkProgram(program);

    glDeleteShader(vertexShader);
    glDeleteShader(fragmentShader);

    try
    {
        CheckProgramLink(program);
    }
    catch (...)
    {
        glDeleteProgram(program);
        throw;
    }

    programId_ = program;
}

void Shader::Use() const
{
    glUseProgram(programId_);
}

void Shader::Reset() noexcept
{
    if (programId_ != 0)
    {
        glDeleteProgram(programId_);
        programId_ = 0;
    }
}

void Shader::SetMat4(const std::string_view name, const glm::mat4& value) const
{
    glUniformMatrix4fv(UniformLocation(name), 1, GL_FALSE, glm::value_ptr(value));
}

void Shader::SetVec3(const std::string_view name, const glm::vec3& value) const
{
    glUniform3fv(UniformLocation(name), 1, glm::value_ptr(value));
}

void Shader::SetFloat(const std::string_view name, const float value) const
{
    glUniform1f(UniformLocation(name), value);
}

void Shader::SetInt(const std::string_view name, const int value) const
{
    glUniform1i(UniformLocation(name), value);
}

GLuint Shader::ProgramId() const
{
    return programId_;
}

bool Shader::IsValid() const
{
    return programId_ != 0;
}

GLint Shader::UniformLocation(const std::string_view name) const
{
    const std::string uniformName{name};
    return glGetUniformLocation(programId_, uniformName.c_str());
}
}
