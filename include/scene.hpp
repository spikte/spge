#ifndef SCENE_HPP
#define SCENE_HPP

#include "object.hpp"
#include "camera.hpp"
#include "renderer.hpp"
#include "io.hpp"
#include <unordered_map>
#include <iostream>
#include "ressources.hpp"
#include "time.hpp"
#include "debug_draw.hpp"

struct Scene {
    Ressources* ressources;
    // Objects
    std::vector<Object> objects;
    std::vector<std::string> labels;
    std::unordered_map<std::string,int> objects_map;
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
    float specular_strength;
    // Debug
    bool debug;
    DebugDrawer debug_drawer;


    Scene(Ressources* ressource, int width, int height);
    void add_object(const std::string& label, Object&& object);
    Object* get_object(const std::string& label);
    void del_object(const std::string& label);
    void set_camera_target(const std::string& label);
    void update_camera();
    void unhighlight_all();
    void highlight_object(const std::string label);
    void highlight_mesh(const std::string label);
    void update(const Clock& clock);
    void draw();
};

#endif
