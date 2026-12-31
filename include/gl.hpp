#ifndef GL_INCLUDE_HPP
#define GL_INCLUDE_HPP
#ifdef __EMSCRIPTEN__
#include <GLES3/gl3.h>
#else
#include "glad/glad.h"
#endif
#define GLFW_INCLUDE_NONE
#include <GLFW/glfw3.h>
#endif
