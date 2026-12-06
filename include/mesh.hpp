#ifndef MESH_HPP
#define MESH_HPP

#include "geometry.hpp"
#include "glad/glad.h"
#include <GLFW/glfw3.h>

struct GLMesh {
    unsigned int VBO;
    unsigned int VAO;
    unsigned int EBO;

    std::size_t n_vertices;
    std::size_t n_indices;

    GLMesh();
    GLMesh(Geometry3D& geometry);
    // Move construtor and = operator
    GLMesh(GLMesh&& mesh) noexcept;
    GLMesh& operator=(GLMesh&& other) noexcept;
    // No copy
    GLMesh(const GLMesh& mesh) = delete;
    GLMesh& operator=(GLMesh& other) = delete;

    ~GLMesh();

    void bind();
    void draw();
};

#endif
