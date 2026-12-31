#include "../include/shader.hpp"
#include "../include/utils.hpp"
#include <stdexcept>
#include <utility>

#ifdef __EMSCRIPTEN__
static const char* SHADER_HEADER = "#version 300 es\n"
                                   "precision highp float;\n"
                                   "precision highp int;\n"
                                   "#line 1\n";
#else
static const char* SHADER_HEADER = "#version 330 core\n"
                                   "#line 1\n";
#endif

static unsigned int compile_shader(GLenum type, const std::string& path) {
    std::string code      = read_file(path);
    const char* sources[] = {SHADER_HEADER, code.c_str()};

    unsigned int shader = glCreateShader(type);
    glShaderSource(shader, 2, sources, NULL);
    glCompileShader(shader);

    int success;
    glGetShaderiv(shader, GL_COMPILE_STATUS, &success);
    if (!success) {
        char log[1024];
        glGetShaderInfoLog(shader, sizeof(log), NULL, log);
        glDeleteShader(shader);
        std::fprintf(stderr, "%s\n", log); // So the web can also get the error message
        throw std::runtime_error("Shader compile error (" + path + "):\n" + log);
    }
    return shader;
}

Shader::Shader(const std::string& vertex_path, const std::string& fragment_path) {
    if (vertex_path == "" || fragment_path == "")
        return;
    unsigned int vertex   = compile_shader(GL_VERTEX_SHADER, vertex_path);
    unsigned int fragment = compile_shader(GL_FRAGMENT_SHADER, fragment_path);

    id = glCreateProgram();
    glAttachShader(id, vertex);
    glAttachShader(id, fragment);
    glLinkProgram(id);

    glDeleteShader(vertex);
    glDeleteShader(fragment);

    int success;
    glGetProgramiv(id, GL_LINK_STATUS, &success);
    if (!success) {
        char log[1024];
        glGetProgramInfoLog(id, sizeof(log), NULL, log);
        glDeleteProgram(id);
        id = 0;
        throw std::runtime_error("Shader link error (" + vertex_path + ", " + fragment_path + "):\n" + log);
    }
    int count = 0;
    glGetProgramiv(id, GL_ACTIVE_UNIFORMS, &count);
    for (int i = 0; i < count; i++) {
        char name[128];
        GLsizei length;
        GLint size;
        GLenum type;
        glGetActiveUniform(id, i, sizeof(name), &length, &size, &type, name);
        if (type == GL_SAMPLER_2D)
            samplers.push_back(name);
    }
}

Shader::~Shader() {
    if (id != 0)
        glDeleteProgram(id);
}

Shader::Shader(Shader&& other) noexcept : id(other.id),
                                          locations(std::move(other.locations)),
                                          samplers(std::move(other.samplers)) {
    other.id = 0;
}

Shader& Shader::operator=(Shader&& other) noexcept {
    if (this != &other) {
        if (id != 0)
            glDeleteProgram(id);
        id        = other.id;
        locations = std::move(other.locations);
        samplers  = std::move(other.samplers);
        other.id  = 0;
    }
    return *this;
}

void Shader::use() const {
    glUseProgram(id);
}

int Shader::location(const std::string& name) {
    auto it = locations.find(name);
    if (it != locations.end())
        return it->second;
    int loc         = glGetUniformLocation(id, name.c_str());
    locations[name] = loc;
    return loc;
}

void Shader::set_mat4(const std::string& name, const glm::mat4& value) {
    glUniformMatrix4fv(location(name), 1, GL_FALSE, &value[0][0]);
}

void Shader::set_vec3(const std::string& name, const glm::vec3& value) {
    glUniform3fv(location(name), 1, &value[0]);
}
void Shader::set_vec4(const std::string& name, const glm::vec4& value) {
    glUniform4fv(location(name), 1, &value[0]);
}
void Shader::set_float(const std::string& name, float value) {
    glUniform1f(location(name), value);
}
void Shader::set_int(const std::string& name, int value) {
    glUniform1i(location(name), value);
}
