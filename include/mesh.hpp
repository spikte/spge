#ifndef MESH_HPP
#define MESH_HPP

#include "geometry.hpp"
#include "gl.hpp"
#include "simplicial_complex.hpp"
#include <GLFW/glfw3.h>

struct GLMesh {
    Geometry3D geometry;
    SimplicialMesh simplicial_mesh;
    GPULayout layout;
    glm::vec3 bbox_min;
    glm::vec3 bbox_max;

    unsigned int VBO_dynamic;
    unsigned int VBO_static;
    unsigned int VAO;
    unsigned int EBO;
    unsigned int EBO_wireframe;
    std::size_t n_line_indices = 0;

    std::size_t n_vertices;
    std::size_t n_indices;

    GLMesh();
    GLMesh(Geometry3D& geometry);
    // Move construtor and = operator
    GLMesh(GLMesh&& mesh) noexcept;
    GLMesh& operator=(GLMesh&& other) noexcept;
    // No copy
    GLMesh(const GLMesh& mesh)       = delete;
    GLMesh& operator=(GLMesh& other) = delete;

    ~GLMesh();

    void bind_dynamic();
    void bind_static();
    void update(const std::vector<glm::vec3>& vertices, const std::vector<glm::vec3>& normals);
    void draw();
    void draw_wireframe();
};

#endif
