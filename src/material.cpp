#include "../include/material.hpp"

Material::Material(Shader* shader, glm::vec4 tint, CullMode cull_mode, BlendMode blend_mode) : shader(shader),
                                                                                               tint(tint),
                                                                                               cull_mode(cull_mode),
                                                                                               blend_mode(blend_mode),
                                                                                               depth_test(true),
                                                                                               depth_mask(true),
                                                                                               default_texture(nullptr) {}
void Material::bind() {
    if (depth_test)
        glEnable(GL_DEPTH_TEST);
    else
        glDisable(GL_DEPTH_TEST);
    if (depth_mask)
        glDepthMask(GL_TRUE);
    else
        glDepthMask(GL_FALSE);
    switch (cull_mode) {
        case CullMode::None:
            glDisable(GL_CULL_FACE);
            break;
        case CullMode::Back:
            glEnable(GL_CULL_FACE);
            glCullFace(GL_BACK);
            break;
        case CullMode::Front:
            glEnable(GL_CULL_FACE);
            glCullFace(GL_FRONT);
            break;
    }
    switch (blend_mode) {
        case BlendMode::Opaque:
            glDisable(GL_BLEND);
            break;
        case BlendMode::Alpha:
            glEnable(GL_BLEND);
            glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
            break;
        case BlendMode::Additive:
            glEnable(GL_BLEND);
            glBlendFunc(GL_ONE, GL_ONE);
            break;
    }
    shader->use();
    shader->set_vec4("uTint", tint);
    int unit = 0;
    default_texture->bind(0);
    for (const auto& [name, texture] : uniform_to_texture) {
        Texture* text = texture ? texture : default_texture;
        text->bind(unit);
        shader->set_int(name, unit);
        unit++;
    }
}
