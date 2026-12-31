#include "../include/ray.hpp"


glm::vec3 Ray::operator()(float t) const {
    return origin + t * direction;
}
bool Ray::hit_sphere(glm::vec3 center, float radius) const {
    glm::vec3 oc      = center - origin;
    auto a            = glm::dot(direction, direction);
    auto b            = -2.0 * dot(direction, oc);
    auto c            = glm::dot(oc, oc) - radius * radius;
    auto discriminant = b * b - 4 * a * c;
    return (discriminant >= 0);
}
bool Ray::hit_triangle(glm::vec3 A, glm::vec3 B, glm::vec3 C, float& t) const {
    glm::vec3 normal = glm::cross(B - A, C - A);
    // Check if the ray is perpendicular to the normal of the plane
    float s = glm::dot(direction, normal);
    if (s == 0)
        return false;
    // Get t
    float _t = glm::dot(normal, A - origin) / glm::dot(normal, direction);
    if (_t < 0)
        return false;
    if (!point_in_triangle(A, B, C, origin + _t * direction))
        return false;
    t = _t;
    return true;
}
