#include "../include/callback.hpp"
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

void iter(UserData* data) {
    GLFWwindow* window  = data->window;
    Scene& scene        = *data->scene;
    Clock& global_clock = *data->global_clock;
    bool* display_imgui = &data->display_imgui;

    ImGui_ImplOpenGL3_NewFrame();
    ImGui_ImplGlfw_NewFrame();
    ImGui::NewFrame();
    //gui_ressources_editor(scene.ressources, display_imgui);
    gui_scene_editor(&scene, display_imgui);
    gui_clock_editor(global_clock, display_imgui);
    gui_demo_select(data);
    process_input(window);
    data->demo->update(scene, global_clock);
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
    data->demo             = new BunnyDemo();
    data->demo->load(*data->scene);

    // Set callback
    glfwSetWindowUserPointer(window, scene);
    glfwSetFramebufferSizeCallback(window, framebuffer_size_callback);
    glfwSetCursorPosCallback(window, mouse_callback);
    glfwSetScrollCallback(window, scroll_callback);
    glfwSetMouseButtonCallback(window, mouse_button_callback);
    imgui_init(window, width, height);

    data->last_time = glfwGetTime();
#ifdef __EMSCRIPTEN__
    emscripten_request_animation_frame_loop(web_iter, data);
#else
    while (!glfwWindowShouldClose(window))
        one_iter(data);
#endif

    return 0;
}
