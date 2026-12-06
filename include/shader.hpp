#ifndef SHADER_HPP
#define SHADER_HPP

#include "glad/glad.h"
#include <glm/mat4x4.hpp>
#include <glm/vec4.hpp>
#include <string>
#include <unordered_map>
#include <vector>

struct Shader {
    unsigned int id = 0;
    std::unordered_map<std::string, int> locations;
    std::vector<std::string> samplers;

    Shader(const std::string& vertex_path = "", const std::string& fragment_path = "");
    ~Shader();

    Shader(const Shader&)            = delete;
    Shader& operator=(const Shader&) = delete;
    Shader(Shader&& other) noexcept;
    Shader& operator=(Shader&& other) noexcept;

    int location(const std::string& name);
    void use() const;
    void set_mat4(const std::string& name, const glm::mat4& value);
    void set_vec3(const std::string& name, const glm::vec3& value);
    void set_vec4(const std::string& name, const glm::vec4& value);
    void set_float(const std::string& name, float value);
    void set_int(const std::string& name, int value);
};

#endif
