#ifndef OPENGL_HPP
#define OPENGL_HPP

#include "../lib/imgui/imgui.h"
#include "../lib/imgui/imgui_impl_glfw.h"
#include "../lib/imgui/imgui_impl_opengl3.h"
#include "glad/glad.h"
#include "utils.hpp"
#include <GLFW/glfw3.h>
#include <glm/geometric.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/quaternion.hpp>
#include <glm/mat4x4.hpp>
#include <string>

#define PI 3.1415926535897932384626433832795

GLFWwindow* opengl_init(int screen_width, int screen_height);
void imgui_init(GLFWwindow* window, int width, int height);
unsigned int shader_gen(const std::string& vertex_path, const std::string& fragment_path);

#endif
