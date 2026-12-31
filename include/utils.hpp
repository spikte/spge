#ifndef UTILS_HPP
#define UTILS_HPP

#include <fstream>
#include <sstream>
#include <string>
#include <glm/vec4.hpp>
#include <glm/vec3.hpp>
#include <glm/geometric.hpp>

std::string read_file(const std::string& path);
glm::vec4 rgb(int r, int g, int b, int a);
bool point_in_triangle(glm::vec3 A, glm::vec3 B, glm::vec3 C, glm::vec3 P);

#endif
