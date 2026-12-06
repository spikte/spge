#include "../include/mesh.hpp"

// Mesh
GLMesh::GLMesh() {
    glGenBuffers(1, &VBO);
    glGenVertexArrays(1, &VAO);
    glGenBuffers(1, &EBO);
}
GLMesh::GLMesh(Geometry3D& geometry) : GLMesh() {
    std::vector<float> vertices;
    std::vector<unsigned int> indices;
    std::vector<glm::vec3> vertex_normals;

    bind();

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
    // Transform data to be suited for the GPU
    for (std::size_t i = 0; i < geometry.points.size(); i++) {
        const glm::vec3& point = geometry.points[i];
        const glm::vec4& color = colors[i];
        vertices.push_back(point.x);
        vertices.push_back(point.y);
        vertices.push_back(point.z);
        vertices.push_back(color.r);
        vertices.push_back(color.g);
        vertices.push_back(color.b);
        vertices.push_back(color.a);
        vertices.push_back(vertex_normals[i].x);
        vertices.push_back(vertex_normals[i].y);
        vertices.push_back(vertex_normals[i].z);
        vertices.push_back(uvs[i].s);
        vertices.push_back(uvs[i].t);
    }
    for (auto const& face : geometry.faces) {
        for (size_t i = 1; i < face.size() - 1; i++) {
            indices.push_back(face[0]);
            indices.push_back(face[i]);
            indices.push_back(face[i + 1]);
        }
    }

    // Send data to the GPU
    glBufferData(GL_ARRAY_BUFFER, sizeof(float) * vertices.size(), vertices.data(), GL_STATIC_DRAW);
    int nfloat = 12;
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, nfloat * sizeof(float), (void*) 0);
    glVertexAttribPointer(1, 4, GL_FLOAT, GL_FALSE, nfloat * sizeof(float), (void*) (3 * sizeof(float)));
    glVertexAttribPointer(2, 3, GL_FLOAT, GL_FALSE, nfloat * sizeof(float), (void*) (7 * sizeof(float)));
    glVertexAttribPointer(3, 2, GL_FLOAT, GL_FALSE, nfloat * sizeof(float), (void*) (10 * sizeof(float)));
    glEnableVertexAttribArray(0);
    glEnableVertexAttribArray(1);
    glEnableVertexAttribArray(2);
    glEnableVertexAttribArray(3);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(int) * indices.size(), indices.data(), GL_STATIC_DRAW);

    // Set mesh metadata
    n_vertices = geometry.points.size();
    n_indices  = indices.size();
}
GLMesh::GLMesh(GLMesh&& mesh) noexcept : VBO(mesh.VBO),
                                         VAO(mesh.VAO),
                                         EBO(mesh.EBO),
                                         n_vertices(mesh.n_vertices),
                                         n_indices(mesh.n_indices) {
    mesh.VBO        = 0;
    mesh.VAO        = 0;
    mesh.EBO        = 0;
    mesh.n_vertices = 0;
    mesh.n_indices  = 0;
}
GLMesh& GLMesh::operator=(GLMesh&& other) noexcept {
    if (this != &other) {
        if(VBO != 0)
            glDeleteBuffers(1, &EBO);
        if(VAO != 0)
            glDeleteVertexArrays(1, &VAO);
        if(EBO != 0)
            glDeleteBuffers(1, &VBO);
        VBO              = other.VBO;
        VAO              = other.VAO;
        EBO              = other.EBO;
        n_vertices       = other.n_vertices;
        n_indices        = other.n_indices;
        other.VBO        = 0;
        other.VAO        = 0;
        other.EBO        = 0;
        other.n_vertices = 0;
        other.n_indices  = 0;
    }
    return *this;
}

GLMesh::~GLMesh() {
    glDeleteBuffers(1, &EBO);
    glDeleteVertexArrays(1, &VAO);
    glDeleteBuffers(1, &VBO);
}

void GLMesh::bind() {
    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBindVertexArray(VAO);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);
}
void GLMesh::draw() {
    bind();
    glDrawElements(GL_TRIANGLES, n_indices, GL_UNSIGNED_INT, 0);
}
