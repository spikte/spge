#include "../include/mesh.hpp"

// Mesh
GLMesh::GLMesh() : bbox_min(0.0), bbox_max(0.0) {
    glGenBuffers(1, &VBO_dynamic);
    glGenBuffers(1, &VBO_static);
    glGenVertexArrays(1, &VAO);
    glGenBuffers(1, &EBO);
    glGenBuffers(1, &EBO_wireframe);
}
GLMesh::GLMesh(Geometry3D& geometry) : GLMesh() {
    simplicial_mesh = SimplicialMesh(geometry);
    this->geometry  = geometry;
    auto box        = geometry.bounding_box();
    bbox_min        = box[0];
    bbox_max        = box[1];
    std::vector<float> vertices_dynamic;
    std::vector<float> vertices_static;

    layout           = this->geometry.build_gpu_layout();
    vertices_dynamic = this->geometry.get_gpu_vertices(layout, GPUA_POSITION | GPUA_NORMAL);
    vertices_static  = this->geometry.get_gpu_vertices(layout, GPUA_COLOR | GPUA_UV);

    // Send data to the GPU
    glBindBuffer(GL_ARRAY_BUFFER, VBO_dynamic);
    glBufferData(GL_ARRAY_BUFFER, sizeof(float) * vertices_dynamic.size(), vertices_dynamic.data(), GL_DYNAMIC_DRAW);
    glBindVertexArray(VAO);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void*) 0);                   // Position
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void*) (3 * sizeof(float))); // Normals

    glBindBuffer(GL_ARRAY_BUFFER, VBO_static);
    glBufferData(GL_ARRAY_BUFFER, sizeof(float) * vertices_static.size(), vertices_static.data(), GL_STATIC_DRAW);
    glBindVertexArray(VAO);
    glVertexAttribPointer(2, 4, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void*) 0);                   // Color
    glVertexAttribPointer(3, 2, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void*) (4 * sizeof(float))); // Texture coord

    glEnableVertexAttribArray(0);
    glEnableVertexAttribArray(1);
    glEnableVertexAttribArray(2);
    glEnableVertexAttribArray(3);

    // Wireframe
    std::vector<unsigned int> lines;
    lines.reserve(layout.indices.size() * 2);
    for (std::size_t i = 0; i + 2 < layout.indices.size(); i += 3) {
        unsigned int a = layout.indices[i];
        unsigned int b = layout.indices[i + 1];
        unsigned int c = layout.indices[i + 2];
        lines.insert(lines.end(), {a, b, b, c, c, a});
    }
    n_line_indices = lines.size();
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO_wireframe);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(unsigned int) * lines.size(), lines.data(), GL_STATIC_DRAW);

    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(int) * layout.indices.size(), layout.indices.data(), GL_STATIC_DRAW);

    // Set mesh metadata
    n_vertices = this->geometry.vertices.size();
    n_indices  = layout.indices.size();
}
GLMesh::GLMesh(GLMesh&& mesh) noexcept : geometry(mesh.geometry),
                                         bbox_min(mesh.bbox_min),
                                         bbox_max(mesh.bbox_max),
                                         VBO_dynamic(mesh.VBO_dynamic),
                                         VBO_static(mesh.VBO_static),
                                         VAO(mesh.VAO),
                                         EBO(mesh.EBO),
                                         EBO_wireframe(mesh.EBO_wireframe),
                                         n_line_indices(mesh.n_line_indices),
                                         n_vertices(mesh.n_vertices),
                                         n_indices(mesh.n_indices) {
    mesh.geometry       = {};
    mesh.bbox_min       = {};
    mesh.bbox_max       = {};
    mesh.VBO_dynamic    = 0;
    mesh.VBO_static     = 0;
    mesh.VAO            = 0;
    mesh.EBO            = 0;
    mesh.EBO_wireframe  = 0;
    mesh.n_line_indices = 0;
    mesh.n_vertices     = 0;
    mesh.n_indices      = 0;
}
GLMesh& GLMesh::operator=(GLMesh&& other) noexcept {
    if (this != &other) {
        if (VBO_dynamic != 0)
            glDeleteBuffers(1, &VBO_dynamic);
        if (VBO_static != 0)
            glDeleteBuffers(1, &VBO_static);
        if (VAO != 0)
            glDeleteVertexArrays(1, &VAO);
        if (EBO != 0)
            glDeleteBuffers(1, &EBO);
        if (EBO_wireframe != 0)
            glDeleteBuffers(1, &EBO_wireframe);
        geometry          = std::move(other.geometry);
        bbox_min          = other.bbox_min;
        bbox_max          = other.bbox_max;
        VBO_dynamic       = other.VBO_dynamic;
        VBO_static        = other.VBO_static;
        VAO               = other.VAO;
        EBO               = other.EBO;
        EBO_wireframe     = other.EBO_wireframe;
        n_line_indices    = other.n_line_indices;
        n_vertices        = other.n_vertices;
        n_indices         = other.n_indices;
        other.geometry    = {};
        other.VBO_dynamic = 0;
        other.VBO_static  = 0;
        other.VAO         = 0;
        other.EBO         = 0;
        other.n_vertices  = 0;
        other.n_indices   = 0;
    }
    return *this;
}

GLMesh::~GLMesh() {
    glDeleteBuffers(1, &EBO);
    glDeleteBuffers(1, &EBO_wireframe);
    glDeleteVertexArrays(1, &VAO);
    glDeleteBuffers(1, &VBO_dynamic);
    glDeleteBuffers(1, &VBO_static);
}

void GLMesh::update(const std::vector<glm::vec3>& vertices, const std::vector<glm::vec3>& normals) {
    if (vertices.size() != geometry.vertices.size())
        return;
    geometry.vertices = vertices;
    auto box          = geometry.bounding_box();
    bbox_min          = box[0];
    bbox_max          = box[1];

    std::vector<float> gpu_vertices = geometry.get_gpu_vertices(layout, GPUA_POSITION | GPUA_NORMAL);
    // Send data to the GPU
    glBindBuffer(GL_ARRAY_BUFFER, VBO_dynamic);
    glBufferSubData(GL_ARRAY_BUFFER, 0, sizeof(float) * gpu_vertices.size(), gpu_vertices.data());
}
void GLMesh::draw() {
    glBindVertexArray(VAO);
    glDrawElements(GL_TRIANGLES, n_indices, GL_UNSIGNED_INT, 0);
}
void GLMesh::draw_wireframe() {
    glBindVertexArray(VAO);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO_wireframe);
    glDrawElements(GL_LINES, n_line_indices, GL_UNSIGNED_INT, 0);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);
}
