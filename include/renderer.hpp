#ifndef RENDERER_HPP
#define RENDERER_HPP

#include "camera.hpp"
#include "glad/glad.h"
#include "instance.hpp"
#include "object.hpp"
#include <glm/vec4.hpp>
#include <iostream>
#include <vector>

struct RendererContext {
    glm::mat4 projection;
    glm::mat4 view;
    glm::vec3 ambient;
    glm::vec3 lightPosition;
    glm::vec3 lightColor;
    glm::vec3 cameraPosition;
};

struct Renderer {
    Material* prev_material;
    Renderer(int width, int height);
    void begin_frame(glm::vec4 clear_color);
    void draw_object(const Object& object, const RendererContext& ctx);
    void draw_objects(const std::vector<Object>& objects, const RendererContext& ctx);
    void draw_instance(const Instance& instance, const RendererContext& ctx);
    void draw_instances(const std::vector<Instance>& instances, const RendererContext& ctx);
};

#endif
