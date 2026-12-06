#include "../include/ray.hpp"

glm::vec3 Ray::operator()(float t) {
    return origin + t * direction;
}
bool Ray::hit_sphere(glm::vec3 center, float radius) {
    glm::vec3 oc      = center - origin;
    auto a            = glm::dot(direction, direction);
    auto b            = -2.0 * dot(direction, oc);
    auto c            = glm::dot(oc, oc) - radius * radius;
    auto discriminant = b * b - 4 * a * c;
    return (discriminant >= 0);
}
