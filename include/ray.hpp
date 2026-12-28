#ifndef RAY_HPP
#define RAY_HPP

#include <glm/vec3.hpp>
#include <glm/glm.hpp>

struct Ray {
    glm::vec3 origin;
    glm::vec3 direction;

    glm::vec3 operator()(float t);
    bool hit_sphere(glm::vec3 center, float radius);
    bool hit_triangle(glm::vec3 A, glm::vec3 B, glm::vec3 C);
};


#endif
