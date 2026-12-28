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
bool Ray::hit_triangle(glm::vec3 A, glm::vec3 B, glm::vec3 C) {
    glm::vec3 normal = glm::cross(B - A, C - A);
    float s = glm::dot(direction, normal);
    if(s == -1 || s == 1)
        return false;
}
