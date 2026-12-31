#ifndef RAY_HPP
#define RAY_HPP

#include <glm/vec3.hpp>
#include <glm/glm.hpp>
#include "utils.hpp"

struct Ray {
    glm::vec3 origin;
    glm::vec3 direction;

    glm::vec3 operator()(float t) const;
    bool hit_sphere(glm::vec3 center, float radius) const;
    bool hit_triangle(glm::vec3 A, glm::vec3 B, glm::vec3 C, float& t) const;
};


#endif
