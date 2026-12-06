#ifndef MATERIAL_HPP
#define MATERIAL_HPP

#include "shader.hpp"
#include "texture.hpp"
#include <string>
#include <unordered_map>

enum class CullMode: int {
    None = 0,
    Back,
    Front
};
enum class BlendMode: int {
    Opaque = 0,
    Alpha,
    Additive,
};

struct Material {
    Shader* shader;
    glm::vec4 tint;
    CullMode cull_mode;
    BlendMode blend_mode;
    bool depth_test;
    bool depth_mask;
    std::unordered_map<std::string, Texture*> uniform_to_texture;
    Texture* default_texture;

    Material(Shader* shader, glm::vec4 tint = glm::vec4(1.0), CullMode cull_mode = CullMode::Back, BlendMode blend_mode = BlendMode::Opaque);
    void bind();
};

#endif
