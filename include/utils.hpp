#ifndef UTILS_HPP
#define UTILS_HPP

#include <fstream>
#include <sstream>
#include <string>
#include <glm/vec4.hpp>

std::string read_file(const std::string& path);
glm::vec4 rgb(int r, int g, int b, int a);

#endif
