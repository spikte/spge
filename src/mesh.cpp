#include "../include/mesh.hpp"

// Mesh
GLMesh::GLMesh() : bbox_min(0.0), bbox_max(0.0) {
    glGenBuffers(1, &VBO_dynamic);
    glGenBuffers(1, &VBO_static);
    glGenVertexArrays(1, &VAO);
    glGenBuffers(1, &EBO);
}
GLMesh::GLMesh(Geometry3D& geometry) : GLMesh() {
    this->geometry = geometry;
    auto box       = geometry.bounding_box();
    bbox_min       = box[0];
    bbox_max       = box[1];
    std::vector<float> vertices_dynamic;
    std::vector<float> vertices_static;
    std::vector<unsigned int> indices;
    std::vector<glm::vec3> vertex_normals;

    // Fill missing colors
    auto colors = geometry.colors;
    while (colors.size() < geometry.points.size())
        colors.push_back(glm::vec4(1.0f, 1.0f, 1.0f, 1.0f));
    // Fil missing UV
    auto uvs = geometry.uvs;
    while (uvs.size() < geometry.points.size())
        uvs.push_back(glm::vec2(0.0));
    // Get normals
    vertex_normals = geometry.get_vertex_normals();

    // Build dynamic
    for (std::size_t i = 0; i < geometry.points.size(); i++) {
        const glm::vec3& point = geometry.points[i];
        const glm::vec4& color = colors[i];
        vertices_dynamic.push_back(point.x);
        vertices_dynamic.push_back(point.y);
        vertices_dynamic.push_back(point.z);
        vertices_dynamic.push_back(vertex_normals[i].x);
        vertices_dynamic.push_back(vertex_normals[i].y);
        vertices_dynamic.push_back(vertex_normals[i].z);
    }
    // Build static
    for (std::size_t i = 0; i < geometry.points.size(); i++) {
        const glm::vec3& point = geometry.points[i];
        const glm::vec4& color = colors[i];
        vertices_static.push_back(color.r);
        vertices_static.push_back(color.g);
        vertices_static.push_back(color.b);
        vertices_static.push_back(color.a);
        vertices_static.push_back(uvs[i].s);
        vertices_static.push_back(uvs[i].t);
    }

    // Transform data to be suited for the GPU
    for (auto const& face : geometry.faces) {
        for (size_t i = 1; i < face.size() - 1; i++) {
            indices.push_back(face[0]);
            indices.push_back(face[i]);
            indices.push_back(face[i + 1]);
        }
    }

    // Send data to the GPU
    glBindBuffer(GL_ARRAY_BUFFER, VBO_dynamic);
    glBufferData(GL_ARRAY_BUFFER, sizeof(float) * vertices_dynamic.size(), vertices_dynamic.data(), GL_DYNAMIC_DRAW);
    glBindVertexArray(VAO);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void*) 0);                   // Position
    glVertexAttribPointer(2, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void*) (3 * sizeof(float))); // Normals

    glBindBuffer(GL_ARRAY_BUFFER, VBO_static);
    glBufferData(GL_ARRAY_BUFFER, sizeof(float) * vertices_static.size(), vertices_static.data(), GL_STATIC_DRAW);
    glBindVertexArray(VAO);
    glVertexAttribPointer(1, 4, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void*) 0);                   // Color
    glVertexAttribPointer(3, 2, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void*) (4 * sizeof(float))); // Texture coord

    glEnableVertexAttribArray(0);
    glEnableVertexAttribArray(1);
    glEnableVertexAttribArray(2);
    glEnableVertexAttribArray(3);

    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(int) * indices.size(), indices.data(), GL_STATIC_DRAW);

    // Set mesh metadata
    n_vertices = geometry.points.size();
    n_indices  = indices.size();
}
GLMesh::GLMesh(GLMesh&& mesh) noexcept : geometry(mesh.geometry),
                                         bbox_min(mesh.bbox_min),
                                         bbox_max(mesh.bbox_max),
                                         VBO_dynamic(mesh.VBO_dynamic),
                                         VBO_static(mesh.VBO_static),
                                         VAO(mesh.VAO),
                                         EBO(mesh.EBO),
                                         n_vertices(mesh.n_vertices),
                                         n_indices(mesh.n_indices) {
    mesh.geometry    = {};
    mesh.bbox_min    = {};
    mesh.bbox_max    = {};
    mesh.VBO_dynamic = 0;
    mesh.VBO_static  = 0;
    mesh.VAO         = 0;
    mesh.EBO         = 0;
    mesh.n_vertices  = 0;
    mesh.n_indices   = 0;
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
        geometry          = std::move(other.geometry);
        bbox_min          = other.bbox_min;
        bbox_max          = other.bbox_max;
        VBO_dynamic       = other.VBO_dynamic;
        VBO_static        = other.VBO_static;
        VAO               = other.VAO;
        EBO               = other.EBO;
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
    glDeleteVertexArrays(1, &VAO);
    glDeleteBuffers(1, &VBO_dynamic);
    glDeleteBuffers(1, &VBO_static);
}

void GLMesh::update(const std::vector<glm::vec3>& points) {
    if (points.size() != this->geometry.points.size())
        return;
    this->geometry.points = points;
    auto box       = geometry.bounding_box();
    bbox_min       = box[0];
    bbox_max       = box[1];
    std::vector<float> vertices_dynamic;
    std::vector<glm::vec3> vertex_normals;

    // Get normals
    vertex_normals = this->geometry.get_vertex_normals();

    // Build dynamic
    for (std::size_t i = 0; i < geometry.points.size(); i++) {
        const glm::vec3& point = geometry.points[i];
        vertices_dynamic.push_back(point.x);
        vertices_dynamic.push_back(point.y);
        vertices_dynamic.push_back(point.z);
        vertices_dynamic.push_back(vertex_normals[i].x);
        vertices_dynamic.push_back(vertex_normals[i].y);
        vertices_dynamic.push_back(vertex_normals[i].z);
    }
    // Send data to the GPU
    glBindBuffer(GL_ARRAY_BUFFER, VBO_dynamic);
    glBufferSubData(GL_ARRAY_BUFFER, 0, sizeof(float) * vertices_dynamic.size(), vertices_dynamic.data());
}
void GLMesh::draw() {
    glBindVertexArray(VAO);
    glDrawElements(GL_TRIANGLES, n_indices, GL_UNSIGNED_INT, 0);
}
