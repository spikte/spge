#ifndef TEXTURE_HPP
#define TEXTURE_HPP

#include <string>
#include "glad/glad.h"
#include <GLFW/glfw3.h>
#include <iostream>

struct Texture {
    unsigned int id;
    int width;
    int height;
    int channels;

    Texture();
    Texture(int width, int height, const void* pixels);
    Texture(const std::string& path);
    // Move constructor and = operator
    Texture(Texture&& texture) noexcept;
    Texture& operator=(Texture&& other) noexcept;
    // No copy
    Texture(const Texture& texture) = delete;
    Texture& operator=(Texture& other) = delete;

    ~Texture();

    void bind(int unit);
};

#endif
