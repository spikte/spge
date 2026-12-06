#ifndef RENDERER_HPP
#define RENDERER_HPP

#include "camera.hpp"
#include "glad/glad.h"
#include "object.hpp"
#include <glm/vec4.hpp>
#include <vector>
#include <iostream>

struct Renderer {
    Material* prev_material;
    Renderer(int width, int height);
    void begin_frame(glm::vec4 clear_color);
    void draw_object(const Object& object, const Camera& camera);
    void draw(const std::vector<Object>& objects, const Camera& camera);
};

#endif
