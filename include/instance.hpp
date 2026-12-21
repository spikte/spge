#ifndef INSTANCE_HPP
#define INSTANCE_HPP

#include "animation.hpp"
#include "geometry.hpp"
#include "glad/glad.h"
#include "object.hpp"
#include <GLFW/glfw3.h>
#include <memory>

struct InstanceObject {
    Transform rest;
    AnimState anim_state;

    glm::mat4 get_model_matrix() const;
};
struct Instance {
    // CPU
    Geometry3D geometry;
    GPULayout layout;
    std::vector<InstanceObject> instances;
    Material* material;
    glm::vec4 tint;
    float specular_strength;
    bool visible;
    bool wireframe;
    std::vector<std::unique_ptr<Animation>> animations;

    // GPU
    // Vertex local positions + normals
    unsigned int VBO_vertex;
    // Translation
    // Rotation
    // Scale
    // Tint
    unsigned int VBO_transform;
    unsigned int VAO;
    unsigned int EBO;

    int n_vertices;
    int n_indices;
    int n_draw;

    Instance(Material* material = nullptr);
    Instance(Geometry3D& geometry, int n, Material* material = nullptr);
    ~Instance();

    Instance(Instance&& other) noexcept;
    Instance& operator=(Instance&& other) noexcept;
    // No copy
    Instance(const Instance& other)      = delete;
    Instance& operator=(Instance& other) = delete;

    void update_animation(const Clock& clock);
    void update_buffer();
    void update(const Clock& clock);
    void draw() const;
};

Instance get_instance_billboard(Texture& texture, int n, Material* material);

#endif
