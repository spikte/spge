#include "../include/utils.hpp"

std::string read_file(const std::string& path) {
    std::ifstream file;
    std::stringstream buffer;

    file = std::ifstream(path);
    if (!file)
        throw std::runtime_error("Failed to read file: " + path);

    buffer << file.rdbuf();
    return buffer.str();
}
glm::vec4 rgb(int r, int g, int b, int a) {
    return glm::vec4(
        (float) r / 255.f,
        (float) g / 255.f,
        (float) b / 255.f,
        (float) a / 255.f);
}
