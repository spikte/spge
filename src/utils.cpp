#include "../include/utils.hpp"

// Taken from: https://skia.googlesource.com/skia/+/3944a1d/experimental/Intersection/TriangleUtilities.cpp
bool point_in_triangle(glm::vec3 A, glm::vec3 B, glm::vec3 C, glm::vec3 P) {
    // Compute vectors
    glm::vec3 v0 = C - A;
    glm::vec3 v1 = B - A;
    glm::vec3 v2 = P - A;
    // Compute dot products
    double dot00 = glm::dot(v0, v0);
    double dot01 = glm::dot(v0, v1);
    double dot02 = glm::dot(v0, v2);
    double dot11 = glm::dot(v1, v1);
    double dot12 = glm::dot(v1, v2);
    // Compute barycentric coordinates
    double invDenom = 1 / (dot00 * dot11 - dot01 * dot01);
    double u        = (dot11 * dot02 - dot01 * dot12) * invDenom;
    double v        = (dot00 * dot12 - dot01 * dot02) * invDenom;
    // Check if point is in triangle
    return (u >= 0) && (v >= 0) && (u + v <= 1);
}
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
