#include "../include/transform.hpp"
#include <glm/geometric.hpp>
#include <glm/gtc/matrix_transform.hpp>

Transform::Transform() : position(glm::vec3(0.0f)),
                         rotation(glm::quat(1, 0, 0, 0)),
                         scale(glm::vec3(1.0f)) {}
glm::mat4 Transform::get_matrix() const {
    glm::mat4 t = glm::translate(glm::mat4(1.0f), position);
    glm::mat4 r = glm::mat4_cast(rotation);
    glm::mat4 s = glm::scale(glm::mat4(1.0f), scale);
    return t * r * s;
}

void Transform::translate(const glm::vec3& offset) {
    position += offset;
}
void Transform::translate_local(const glm::vec3& offset) {
    position += rotation * offset;
}

// I have to admit i don't get it yet this quaternion rotation thingy
void Transform::rotate(float angle, const glm::vec3& axis) {
    rotation = glm::normalize(glm::angleAxis(angle, glm::normalize(axis)) * rotation);
}
void Transform::rotate_local(float angle, const glm::vec3& axis) {
    rotation = glm::normalize(rotation * glm::angleAxis(angle, glm::normalize(axis)));
}

void Transform::scale_by(const glm::vec3& factor) {
    scale *= factor;
}
void Transform::scale_by(float factor) {
    scale *= factor;
}

glm::vec3 Transform::right() const {
    return rotation * glm::vec3(1.0f, 0.0f, 0.0f);
}
glm::vec3 Transform::up() const {
    return rotation * glm::vec3(0.0f, 1.0f, 0.0f);
}
glm::vec3 Transform::forward() const {
    return rotation * glm::vec3(0.0f, 0.0f, -1.0f);
}
