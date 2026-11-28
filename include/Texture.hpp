#pragma once

#include <expected>
#include <filesystem>

namespace learn_opengl {

class Texture {
public:
    static std::expected<Texture, std::string> fromFile(const std::filesystem::path& path);

    ~Texture();
    Texture(const Texture&) = delete;
    Texture& operator=(const Texture&) = delete;
    Texture(Texture&& other) noexcept;
    Texture& operator=(Texture&& other) noexcept;

    void bind(unsigned int unit = 0) const;

private:
    explicit Texture(unsigned int id);

    unsigned int id_;
};

}  // namespace learn_opengl
