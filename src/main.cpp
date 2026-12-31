#include "../include/demo.hpp"
#include "../include/gui.hpp"
#include "../include/scene.hpp"
#include "../include/time.hpp"

#include "../include/gl.hpp"
#ifdef __EMSCRIPTEN__
#include <emscripten/html5.h>
#endif

#include <GLFW/glfw3.h>

#include <fstream>
#include <glm/geometric.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/mat4x4.hpp>
#include <sstream>
#include <string>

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

struct UserData {
    GLFWwindow* window;
    Scene* scene;
    Clock* global_clock;
    bool display_imgui = true;
    double last_time   = 0;
};
void iter(UserData* data) {
    GLFWwindow* window  = data->window;
    Scene& scene        = *data->scene;
    Clock& global_clock = *data->global_clock;
    bool* display_imgui = &data->display_imgui;

    ImGui_ImplOpenGL3_NewFrame();
    ImGui_ImplGlfw_NewFrame();
    ImGui::NewFrame();
    gui_ressources_editor(scene.ressources, display_imgui);
    gui_scene_editor(&scene, display_imgui);
    gui_clock_editor(global_clock, display_imgui);
    process_input(window);
    scene.update(global_clock);
    scene.draw();
    ImGui::Render();
    ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());
    glfwSwapBuffers(window);
    glfwPollEvents();
}
void one_iter(UserData* data) {
    double now = glfwGetTime();
    data->global_clock->tick(now - data->last_time);
    data->last_time = now;
    iter(data);
}
#ifdef __EMSCRIPTEN__
bool web_iter(double time, void* user_data) {
    one_iter((UserData*) user_data);
    return true;
}
#endif

int main(void) {
    int width  = 1600;
    int height = 900;
    //int width  = 800;
    //int height = 600;
    GLFWwindow* window;
    // Create window
    window = opengl_init(width, height);
    if (!window)
        return -1;

    Ressources* ressources = new Ressources;
    Scene* scene           = new Scene(ressources, width, height);
    Clock* global_clock    = new Clock();
    UserData* data         = new UserData();
    data->window           = window;
    data->scene            = scene;
    data->global_clock     = global_clock;

    // Set callback
    glfwSetWindowUserPointer(window, scene);
    glfwSetFramebufferSizeCallback(window, framebuffer_size_callback);
    glfwSetCursorPosCallback(window, mouse_callback);
    glfwSetScrollCallback(window, scroll_callback);
    glfwSetMouseButtonCallback(window, mouse_button_callback);
    imgui_init(window, width, height);

    scene->ressources->add_mesh_obj("bunny", "./assets/mesh/bunny.obj");
    data->last_time = glfwGetTime();
#ifdef __EMSCRIPTEN__
    emscripten_request_animation_frame_loop(web_iter, data);
#else
    while (!glfwWindowShouldClose(window))
        one_iter(data);
#endif

    return 0;
}
