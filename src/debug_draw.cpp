#include "../include/debug_draw.hpp"

DebugDrawer::DebugDrawer() : shader("./assets/shaders/vertex/debug.shader",
                                    "./assets/shaders/fragment/debug.shader"),
                             on_top(true) {
    glGenBuffers(1, &VBO);
    glGenVertexArrays(1, &VAO);
#ifndef __EMSCRIPTEN__
    glEnable(GL_PROGRAM_POINT_SIZE);
#endif
}
DebugDrawer::~DebugDrawer() {
    glDeleteBuffers(1, &VBO);
    glDeleteVertexArrays(1, &VAO);
}
void DebugDrawer::line(glm::vec3 p1, glm::vec3 p2, glm::vec4 color) {
    lines.push_back({p1, p2, color});
}
void DebugDrawer::point(glm::vec3 p1, glm::vec4 color) {
    points.push_back({p1, color});
}
void DebugDrawer::axes(const Transform& transform, float size) {
    glm::vec3 origin = transform.position;
    line(origin, origin + transform.rotation * glm::vec3(size, 0, 0), glm::vec4(1.0, 0.0, 0.0, 1.0));
    line(origin, origin + transform.rotation * glm::vec3(0, size, 0), glm::vec4(0.0, 1.0, 0.0, 1.0));
    line(origin, origin + transform.rotation * glm::vec3(0, 0, size), glm::vec4(0.0, 0.0, 1.0, 1.0));
}
void DebugDrawer::box(glm::vec3 min, glm::vec3 max, glm::mat4 transform, glm::vec4 color) {
    // A bit cumbersome but it work
    // I will definitely forget how it works the next time i come for this code
    glm::vec3 c[8];
    for (int i = 0; i < 8; i++) {
        glm::vec3 local(i & 1 ? max.x : min.x,
                        i & 2 ? max.y : min.y,
                        i & 4 ? max.z : min.z);
        c[i] = glm::vec3(transform * glm::vec4(local, 1.0f));
    }
    for (int i = 0; i < 8; i++)
        for (int bit = 1; bit <= 4; bit <<= 1)
            if (!(i & bit))
                line(c[i], c[i | bit], color);
}
void DebugDrawer::triangle(glm::vec3 p1, glm::vec3 p2, glm::vec3 p3, glm::vec4 color) {
    triangles.push_back({
        {p1, color},
        {p2, color},
        {p3, color},
    });
}
void DebugDrawer::bind() {
    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBindVertexArray(VAO);
}
void DebugDrawer::update() {
    std::vector<float> vertices;
    for (const auto& triangle : triangles) {
        vertices.push_back(triangle.p1.p.x);
        vertices.push_back(triangle.p1.p.y);
        vertices.push_back(triangle.p1.p.z);
        vertices.push_back(triangle.p1.color.r);
        vertices.push_back(triangle.p1.color.g);
        vertices.push_back(triangle.p1.color.b);
        vertices.push_back(triangle.p1.color.a);

        vertices.push_back(triangle.p2.p.x);
        vertices.push_back(triangle.p2.p.y);
        vertices.push_back(triangle.p2.p.z);
        vertices.push_back(triangle.p2.color.r);
        vertices.push_back(triangle.p2.color.g);
        vertices.push_back(triangle.p2.color.b);
        vertices.push_back(triangle.p2.color.a);

        vertices.push_back(triangle.p3.p.x);
        vertices.push_back(triangle.p3.p.y);
        vertices.push_back(triangle.p3.p.z);
        vertices.push_back(triangle.p3.color.r);
        vertices.push_back(triangle.p3.color.g);
        vertices.push_back(triangle.p3.color.b);
        vertices.push_back(triangle.p3.color.a);
    }
    triangle_vertices_count = triangles.size() * 3;
    for (const auto& line : lines) {
        vertices.push_back(line.p1.x);
        vertices.push_back(line.p1.y);
        vertices.push_back(line.p1.z);
        vertices.push_back(line.color.r);
        vertices.push_back(line.color.g);
        vertices.push_back(line.color.b);
        vertices.push_back(line.color.a);

        vertices.push_back(line.p2.x);
        vertices.push_back(line.p2.y);
        vertices.push_back(line.p2.z);
        vertices.push_back(line.color.r);
        vertices.push_back(line.color.g);
        vertices.push_back(line.color.b);
        vertices.push_back(line.color.a);
    }
    line_vertices_count = lines.size() * 2;
    for (const auto& p : points) {
        vertices.push_back(p.p.x);
        vertices.push_back(p.p.y);
        vertices.push_back(p.p.z);
        vertices.push_back(p.color.r);
        vertices.push_back(p.color.g);
        vertices.push_back(p.color.b);
        vertices.push_back(p.color.a);
    }
    point_vertices_count = points.size();
    bind();
    glBufferData(GL_ARRAY_BUFFER, sizeof(float) * vertices.size(), vertices.data(), GL_DYNAMIC_DRAW);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 7 * sizeof(float), (void*) 0);
    glVertexAttribPointer(2, 4, GL_FLOAT, GL_FALSE, 7 * sizeof(float), (void*) (3 * sizeof(float)));
    glEnableVertexAttribArray(0);
    glEnableVertexAttribArray(2);
}
void DebugDrawer::draw(const RendererContext& ctx) {
    shader.use();
    shader.set_mat4("uProjection", ctx.projection);
    shader.set_mat4("uView", ctx.view);
    bind();
    if (on_top)
        glDisable(GL_DEPTH_TEST);
    else
        glEnable(GL_DEPTH_TEST);
    glDepthMask(GL_FALSE);

    // Triangles
    glDisable(GL_CULL_FACE);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glEnable(GL_POLYGON_OFFSET_FILL);
    glPolygonOffset(-1.0f, -1.0f);
    glDrawArrays(GL_TRIANGLES, 0, triangle_vertices_count);
    glDisable(GL_POLYGON_OFFSET_FILL);
    glDisable(GL_BLEND);

    // Lines
    glLineWidth(5.0f);
    glDrawArrays(GL_LINES, triangle_vertices_count, line_vertices_count);
    glLineWidth(1.0f);

    // Points
    glDrawArrays(GL_POINTS, triangle_vertices_count + line_vertices_count, point_vertices_count);
    triangles.clear();
    lines.clear();
    points.clear();
}
