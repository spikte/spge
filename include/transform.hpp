#ifndef TRANSFORM_HPP
#define TRANSFORM_HPP

#include <glm/vec3.hpp>
#include <glm/mat4x4.hpp>
#include <glm/gtc/quaternion.hpp>

struct Transform {
    glm::vec3 position;
    glm::quat rotation;
    glm::vec3 scale;

    Transform();
    glm::mat4 get_matrix() const;

    // Movement
    void translate(const glm::vec3& offset);
    void translate_local(const glm::vec3& offset);

    // Rotation (angle in radians)
    void rotate(float angle, const glm::vec3& axis);
    void rotate_local(float angle, const glm::vec3& axis);

    // Size
    void scale_by(const glm::vec3& factor);
    void scale_by(float factor);

    glm::vec3 right() const;
    glm::vec3 up() const;
    glm::vec3 forward() const;
};

#endif
