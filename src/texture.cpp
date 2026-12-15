#include "../include/texture.hpp"
#define STB_IMAGE_IMPLEMENTATION
#include "../lib/stb_image.h"

static GLenum channels_to_glenum(int channels) {
    switch (channels) {
        case 1: return GL_RED;
        case 2: return GL_RG;
        case 3: return GL_RGB;
        case 4: return GL_RGBA;
    }
    return -1;
}

float pixel_to_unit(float p, float PPU) {
    return p / PPU;
}

Texture::Texture(): id(0), PPU(100.0) {
}
Texture::Texture(int width, int height, const void* pixels) : width(width), height(height), channels(4) {
    glGenTextures(1, &id);
    glBindTexture(GL_TEXTURE_2D, id);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, width, height, 0, GL_RGBA, GL_UNSIGNED_BYTE, pixels);
    glGenerateMipmap(GL_TEXTURE_2D);
}
Texture::Texture(const std::string& path) {
    glGenTextures(1, &id);
    glBindTexture(GL_TEXTURE_2D, id);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
    unsigned char* pixels = stbi_load(path.c_str(), &width, &height, &channels, 0);
    if(pixels) {
        GLenum format = channels_to_glenum(channels);
        glTexImage2D(GL_TEXTURE_2D, 0, format, width, height, 0, format, GL_UNSIGNED_BYTE, pixels);
        glGenerateMipmap(GL_TEXTURE_2D);
        stbi_image_free(pixels);
    }
    else {
        width = 0;
        height = 0;
        channels = 0;
        std::cout << "Error while loading texture path: " + path + "\n";
    }
}

Texture::Texture(Texture&& texture) noexcept : id(texture.id), width(texture.width), height(texture.height), channels(texture.channels) {
    texture.id = 0;
}
Texture& Texture::operator=(Texture&& other) noexcept {
    if (this != &other) {
        glDeleteTextures(1, &id);
        id       = other.id;
        width    = other.width;
        height   = other.height;
        channels = other.channels;
        other.id = 0;
    }
    return *this;
}

Texture::~Texture() {
    glDeleteTextures(1, &id);
}
void Texture::bind(int unit) {
    glActiveTexture(GL_TEXTURE0 + unit);
    glBindTexture(GL_TEXTURE_2D, id);
}
