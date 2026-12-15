#ifndef OBJECT_HPP
#define OBJECT_HPP

#include "animation.hpp"
#include "material.hpp"
#include "mesh.hpp"
#include "time.hpp"
#include "transform.hpp"
#include <glm/mat4x4.hpp>
#include <glm/vec4.hpp>
#include <memory>

enum class OutlineType {
    Stencil,
    Mask2D,
};
struct Object {
    GLMesh* mesh;
    Material* material;
    glm::vec4 tint;
    Transform rest;
    AnimState anim_state;

    bool visible;
    bool wireframe;
    std::vector<std::unique_ptr<Animation>> animations;
    bool outline;
    OutlineType outline_type;
    bool display_bounding_box;

    Object(GLMesh* mesh = nullptr, Material* material = nullptr);

    glm::mat4 get_model_matrix() const;
    void update(const Clock& clock);
};

#endif
