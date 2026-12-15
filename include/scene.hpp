#ifndef SCENE_HPP
#define SCENE_HPP

#include "camera.hpp"
#include "debug_draw.hpp"
#include "instance.hpp"
#include "object.hpp"
#include "renderer.hpp"
#include "ressources.hpp"
#include "time.hpp"
#include <unordered_map>

struct Scene {
    Ressources* ressources;
    // Objects
    std::vector<Object> objects;
    std::vector<std::string> objects_label;
    std::unordered_map<std::string, int> objects_map;
    // Instance
    std::vector<Instance> instances;
    std::vector<std::string> instances_label;
    std::unordered_map<std::string, int> instances_map;
    // Background
    Object background;
    // Camera
    Camera camera;
    std::string camera_target;
    // Renderer
    Renderer renderer;
    glm::vec4 clear_color;
    // Lightning
    glm::vec3 ambient;
    glm::vec3 lightPosition;
    glm::vec3 lightColor;
    // Debug
    bool debug;
    DebugDrawer debug_drawer;

    Scene(Ressources* ressource, int width, int height);
    // Object
    void add_object(const std::string& label, Object&& object);
    Object* get_object(const std::string& label);
    void del_object(const std::string& label);
    // Instance
    void add_instance(const std::string& label, Instance&& instance);
    Instance* get_instance(const std::string& label);
    void del_instance(const std::string& label);
    int add_billboard(const std::string& label, const std::string& texture_label, int n, const std::string& shader_label = "instance_billboard");
    // Camear
    void set_camera_target(const std::string& label);
    void update_camera();
    // Highlight
    void unhighlight_all();
    void highlight_object(const std::string label);
    void highlight_mesh(const std::string label);
    // Update/draw
    void update(const Clock& clock);
    void draw();
};

#endif
