#include "../include/object.hpp"

Object::Object(GLMesh* mesh, Material* material) : mesh(mesh),
                                                   material(material),
                                                   tint(1.0),
                                                   visible(true),
                                                   wireframe(false),
                                                   outline(false),
                                                   outline_type(OutlineType::Mask2D),
                                                   display_bounding_box(false) {}
glm::mat4 Object::get_model_matrix() const {
    return transform.get_matrix();
}
void Object::update(const Clock& clock) {
    transform = rest;
    for (auto& animation : animations)
        animation->apply(transform, clock.total);
}
