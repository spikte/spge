#include "../include/callback.hpp"

void framebuffer_size_callback(GLFWwindow* window, int width, int height) {
    if (width == 0 || height == 0)
        return;
    glViewport(0, 0, width, height);
    Scene* scene         = static_cast<Scene*>(glfwGetWindowUserPointer(window));
    scene->camera.aspect = (float) width / (float) height;
}
void process_input(GLFWwindow* window) {
    if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
        glfwSetWindowShouldClose(window, true);
}
void scroll_callback(GLFWwindow* window, double xoffset, double yoffset) {
    if (ImGui::GetIO().WantCaptureMouse)
        return;
    Scene* scene;

    scene = static_cast<Scene*>(glfwGetWindowUserPointer(window));
    scene->camera.zoom((float) yoffset);
}
void mouse_callback(GLFWwindow* window, double xpos, double ypos) {
    if (ImGui::GetIO().WantCaptureMouse)
        return;
    Scene* scene;

    scene = static_cast<Scene*>(glfwGetWindowUserPointer(window));
    if (!scene->camera.rotating)
        return;
    double offset_x = scene->camera.last_mouse_pos.x - xpos;
    double offset_y = scene->camera.last_mouse_pos.y - ypos;
    scene->camera.rotate(0.01 * offset_x, 0.01 * offset_y);
    scene->camera.last_mouse_pos.x = xpos;
    scene->camera.last_mouse_pos.y = ypos;
}
void mouse_button_callback(GLFWwindow* window, int button, int action, int mods) {
    Scene* scene;

    scene = static_cast<Scene*>(glfwGetWindowUserPointer(window));
    if (button == GLFW_MOUSE_BUTTON_RIGHT) {
        if (action == GLFW_PRESS) {
            scene->camera.rotating = true;
            double xpos, ypos;
            glfwGetCursorPos(window, &xpos, &ypos);
            scene->camera.last_mouse_pos = {xpos, ypos};
        } else if (action == GLFW_RELEASE)
            scene->camera.rotating = false;
    } else if (button == GLFW_MOUSE_BUTTON_LEFT) {
        if (action == GLFW_PRESS && !ImGui::GetIO().WantCaptureMouse) {
            scene->pick(window);
        }
    }
}
