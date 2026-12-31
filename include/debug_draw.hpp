#ifndef DEBUG_DRAW_HPP
#define DEBUG_DRAW_HPP

#include "gl.hpp"
#include <glm/vec3.hpp>
#include <vector>
#include "shader.hpp"
#include "renderer.hpp"

struct DebugLine {
    glm::vec3 p1;
    glm::vec3 p2;
    glm::vec4 color;
};

struct DebugPoint {
    glm::vec3 p;
    glm::vec4 color;
};

struct DebugTriangle {
    DebugPoint p1;
    DebugPoint p2;
    DebugPoint p3;
};

struct DebugDrawer {
    unsigned int VBO;
    unsigned int VAO;
    bool on_top;
    Shader shader;
    std::vector<DebugLine> lines;
    std::vector<DebugPoint> points;
    std::vector<DebugTriangle> triangles;
    int triangle_vertices_count;
    int line_vertices_count;
    int point_vertices_count;

    DebugDrawer();
    ~DebugDrawer();
    DebugDrawer(const DebugDrawer& drawer) = delete;
    DebugDrawer& operator=(DebugDrawer& drawer) = delete;

    void line(glm::vec3 p1, glm::vec3 p2, glm::vec4 color);
    void point(glm::vec3 p, glm::vec4 color);
    void axes(const Transform& transform, float size);
    void box(glm::vec3 min, glm::vec3 max, glm::mat4 transform, glm::vec4 color);
    void triangle(glm::vec3 A, glm::vec3 B, glm::vec3 C, glm::vec4 color);
    void bind();
    void update();
    void draw(const RendererContext& ctx);
};

#endif
