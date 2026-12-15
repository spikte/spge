#include "../include/instance.hpp"

glm::mat4 InstanceObject::get_model_matrix() const {
    return anim_state.transform.get_matrix();
}

/* Instance */
Instance::Instance(Material* material) : material(material),
                                         tint(1.0),
                                         specular_strength(0.5),
                                         visible(true),
                                         wireframe(false) {
    glGenBuffers(1, &VBO_vertex);
    glGenBuffers(1, &VBO_transform);
    glGenVertexArrays(1, &VAO);
    glGenBuffers(1, &EBO);
}
Instance::Instance(Geometry3D& geometry, int n, Material* material) : Instance(material) {
    n_draw         = n;
    this->geometry = std::move(geometry);
    auto box       = this->geometry.bounding_box();
    std::vector<float> vertices;
    std::vector<unsigned int> indices;

    vertices = this->geometry.getGPU_vertices();
    indices  = this->geometry.getGPU_indices();
    instances.resize(n);
    std::vector<float> vertices_transform;
    for (auto const& instance : instances) {
        auto m = instance.get_model_matrix();
        vertices_transform.insert(vertices_transform.end(), &m[0][0], &m[0][0] + 16);
        vertices_transform.insert(vertices_transform.end(), &instance.anim_state.color[0], &instance.anim_state.color[0] + 4);
    }

    // Send data to the GPU
    glBindBuffer(GL_ARRAY_BUFFER, VBO_vertex);
    glBufferData(GL_ARRAY_BUFFER, sizeof(float) * vertices.size(), vertices.data(), GL_DYNAMIC_DRAW);
    glBindVertexArray(VAO);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 12 * sizeof(float), (void*) 0);                    // Position
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 12 * sizeof(float), (void*) (3 * sizeof(float)));  // Normals
    glVertexAttribPointer(2, 4, GL_FLOAT, GL_FALSE, 12 * sizeof(float), (void*) (6 * sizeof(float)));  // Color
    glVertexAttribPointer(3, 2, GL_FLOAT, GL_FALSE, 12 * sizeof(float), (void*) (10 * sizeof(float))); // TextCoords

    glBindBuffer(GL_ARRAY_BUFFER, VBO_transform);
    glBufferData(GL_ARRAY_BUFFER, sizeof(float) * vertices_transform.size(), vertices_transform.data(), GL_DYNAMIC_DRAW);
    glBindVertexArray(VAO);
    int stride = 5 * 4 * sizeof(float);
    glVertexAttribPointer(4, 4, GL_FLOAT, GL_FALSE, stride, (void*) 0);                    // 1st col
    glVertexAttribPointer(5, 4, GL_FLOAT, GL_FALSE, stride, (void*) (4 * sizeof(float)));  // 2nd col
    glVertexAttribPointer(6, 4, GL_FLOAT, GL_FALSE, stride, (void*) (8 * sizeof(float)));  // 3rd col
    glVertexAttribPointer(7, 4, GL_FLOAT, GL_FALSE, stride, (void*) (12 * sizeof(float))); // 4th col
    glVertexAttribPointer(8, 4, GL_FLOAT, GL_FALSE, stride, (void*) (16 * sizeof(float))); // Tint
    for (int loc = 4; loc <= 8; loc++)
        glVertexAttribDivisor(loc, 1);
    for (int loc = 0; loc <= 8; loc++)
        glEnableVertexAttribArray(loc);

    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(int) * indices.size(), indices.data(), GL_STATIC_DRAW);

    // Set mesh metadata
    n_vertices = this->geometry.points.size();
    n_indices  = indices.size();
}
Instance::Instance(Instance&& other) noexcept : geometry(std::move(other.geometry)),
                                                instances(std::move(other.instances)),
                                                material(other.material),
                                                tint(std::move(other.tint)),
                                                visible(other.visible),
                                                wireframe(other.wireframe),
                                                animations(std::move(other.animations)),
                                                VBO_vertex(other.VBO_vertex),
                                                VBO_transform(other.VBO_transform),
                                                VAO(other.VAO),
                                                EBO(other.EBO),
                                                n_vertices(other.n_vertices),
                                                n_indices(other.n_indices),
                                                n_draw(other.n_draw) {

    other.material      = nullptr;
    other.tint          = {};
    other.visible       = true;
    other.wireframe     = false;
    other.VBO_vertex    = 0;
    other.VBO_transform = 0;
    other.VAO           = 0;
    other.EBO           = 0;
    other.n_vertices    = 0;
    other.n_indices     = 0;
    other.n_draw        = 0;
}
Instance& Instance::operator=(Instance&& other) noexcept {
    if (this != &other) {
        if (VBO_vertex != 0)
            glDeleteBuffers(1, &VBO_vertex);
        if (VBO_transform != 0)
            glDeleteBuffers(1, &VBO_transform);
        if (VAO != 0)
            glDeleteVertexArrays(1, &VAO);
        if (EBO != 0)
            glDeleteBuffers(1, &EBO);

        geometry      = std::move(other.geometry);
        instances     = std::move(other.instances);
        material      = other.material;
        tint          = std::move(other.tint);
        visible       = other.visible;
        wireframe     = other.wireframe;
        animations    = std::move(other.animations);
        VBO_vertex    = other.VBO_vertex;
        VBO_transform = other.VBO_transform;
        VAO           = other.VAO;
        EBO           = other.EBO;
        n_vertices    = other.n_vertices;
        n_indices     = other.n_indices;
        n_draw        = other.n_draw;

        other.material      = nullptr;
        other.tint          = {};
        other.visible       = true;
        other.wireframe     = false;
        other.VBO_vertex    = 0;
        other.VBO_transform = 0;
        other.VAO           = 0;
        other.EBO           = 0;
        other.n_vertices    = 0;
        other.n_indices     = 0;
        other.n_draw        = 0;
    }
    return *this;
}

Instance::~Instance() {
    glDeleteBuffers(1, &VBO_vertex);
    glDeleteBuffers(1, &VBO_transform);
    glDeleteVertexArrays(1, &VAO);
    glDeleteBuffers(1, &EBO);
}

void Instance::update_buffer() {
    std::vector<float> vertices_transform;
    for (auto const& instance : instances) {
        auto m = instance.get_model_matrix();
        vertices_transform.insert(vertices_transform.end(), &m[0][0], &m[0][0] + 16);
        vertices_transform.insert(vertices_transform.end(), &instance.anim_state.color[0], &instance.anim_state.color[0] + 4);
    }
    glBindBuffer(GL_ARRAY_BUFFER, VBO_transform);
    glBufferSubData(GL_ARRAY_BUFFER, 0, sizeof(float) * vertices_transform.size(), vertices_transform.data());
}
void Instance::update_animation(const Clock& clock) {
    for (auto& instance : instances) {
        instance.anim_state.transform = instance.rest;
        for (auto& animation : animations)
            animation->apply(instance.anim_state, clock.total);
    }
}
void Instance::update(const Clock& clock) {
    update_animation(clock);
    update_buffer();
}
void Instance::draw() const {
    glBindVertexArray(VAO);
    glDrawElementsInstanced(GL_TRIANGLES, n_indices, GL_UNSIGNED_INT, 0, n_draw);
}
