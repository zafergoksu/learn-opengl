#include "Texture.hpp"

#include <glad/glad.h>

#include <spdlog/spdlog.h>
#include <stb_image.h>

#include <expected>
#include <filesystem>
#include <format>
#include <memory>
#include <string>
#include <utility>

namespace learn_opengl {
namespace {

struct StbiDeleter {
    void operator()(stbi_uc* data) { stbi_image_free(data); }
};

}  // namespace

std::expected<Texture, std::string> Texture::fromFile(const std::filesystem::path& path) {
    stbi_set_flip_vertically_on_load(1);
    int width;
    int height;
    int numberOfChannels;
    const std::unique_ptr<stbi_uc, StbiDeleter> data{
        stbi_load(path.c_str(), &width, &height, &numberOfChannels, 0)};

    if (!data) {
        return std::unexpected{
            std::format("Failed to load texture {}: {}", path.string(), stbi_failure_reason())};
    }

    GLenum format = GL_RGB;
    switch (numberOfChannels) {
        case 1:
            format = GL_RED;
            break;
        case 2:
            format = GL_RG;
            break;
        case 3:
            format = GL_RGB;
            break;
        case 4:
            format = GL_RGBA;
            break;
        default:
            return std::unexpected{std::format("Unsupported channel count {} in texture {}",
                                               numberOfChannels, path.string())};
    }

    GLuint textureId;
    glGenTextures(1, &textureId);
    Texture texture{textureId};
    glBindTexture(GL_TEXTURE_2D, textureId);

    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

    glPixelStorei(GL_UNPACK_ALIGNMENT, 1);
    glTexImage2D(GL_TEXTURE_2D, 0, static_cast<GLint>(format), width, height, 0, format,
                 GL_UNSIGNED_BYTE, data.get());
    glGenerateMipmap(GL_TEXTURE_2D);

    SPDLOG_DEBUG("Loaded texture {}: {}x{}, {} channels", path.string(), width, height,
                 numberOfChannels);
    return texture;
}

Texture::Texture(unsigned int id) : id_{id} {}

Texture::~Texture() {
    glDeleteTextures(1, &id_);
}

Texture::Texture(Texture&& other) noexcept : id_{std::exchange(other.id_, 0)} {}

Texture& Texture::operator=(Texture&& other) noexcept {
    std::swap(id_, other.id_);
    return *this;
}

void Texture::bind(unsigned int unit) const {
    glActiveTexture(GL_TEXTURE0 + unit);
    glBindTexture(GL_TEXTURE_2D, id_);
}

}  // namespace learn_opengl
