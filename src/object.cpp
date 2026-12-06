#include "../include/object.hpp"

Object::Object(GLMesh* mesh, Material* material) : mesh(mesh),
                                                   material(material),
                                                   visible(true),
                                                   wireframe(false),
                                                   outline(false),
                                                   outline_type(OutlineType::Mask2D) {}
glm::mat4 Object::get_model_matrix() const {
    return transform.get_matrix();
}
void Object::update(double elapsed_time) {
    for (auto& animation : animations)
        animation->apply(transform, elapsed_time);
}
