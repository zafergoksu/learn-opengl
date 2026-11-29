#pragma once

#include <expected>
#include <filesystem>
#include <glm/ext/matrix_float4x4.hpp>

namespace learn_opengl {

class ShaderProgram {
public:
    static std::expected<ShaderProgram, std::string> fromFiles(
        const std::filesystem::path& vertexPath, const std::filesystem::path& fragmentPath);

    ~ShaderProgram();
    ShaderProgram(const ShaderProgram&) = delete;
    ShaderProgram& operator=(const ShaderProgram&) = delete;
    ShaderProgram(ShaderProgram&& other) noexcept;
    ShaderProgram& operator=(ShaderProgram&& other) noexcept;

    void use() const;

    [[nodiscard]] unsigned int getId() const;

    void setUniform(const std::string& name, bool value) const;
    void setUniform(const std::string& name, int value) const;
    void setUniform(const std::string& name, float value) const;
    void setUniform(const std::string& name, float x, float y, float z) const;
    void setUniform(const std::string& name, float x, float y, float z, float w) const;
    void setUniform(const std::string& name, const glm::mat4& matrix) const;

private:
    explicit ShaderProgram(unsigned int id);

    [[nodiscard]] int getUniformLocation(const std::string& name) const;

    unsigned int id_;
};

}  // namespace learn_opengl
