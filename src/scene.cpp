#include "../include/scene.hpp"

Scene::Scene(Ressources* ressources, int width, int height) : ressources(ressources),
                                                              camera(width, height),
                                                              renderer(width, height),
                                                              clear_color(glm::vec4(0.2f, 0.3f, 0.3f, 1.0f)) {
    // Add background
    background = Object(ressources->meshs.get("background"), ressources->materials.get("background"));

    // Add outline
    // Create outline mesh (just a quad)
    Geometry3D outline_geometry = get_geometry_rect({glm::vec3(-0.5, 0.5, 1.0),
                                                     glm::vec3(0.5, 0.5, 1.0),
                                                     glm::vec3(0.5, -0.5, 1.0),
                                                     glm::vec3(-0.5, 0.5, 1.0)});
}
void Scene::add_object(const std::string& label, Object&& object) {
    int index = objects.size();
    objects.push_back(std::move(object));
    objects_map[label] = index;
}
Object* Scene::get_object(const std::string& label) {
    auto it = objects_map.find(label);
    if(it != objects_map.end())
        return &objects[it->second];
    return nullptr;
}
void Scene::set_camera_target(const std::string& object) {
    auto it = objects_map.find(object);
    if (it != objects_map.end())
        camera.target = objects[it->second].transform.position;
}
void Scene::unhighlight_all() {
    for (Object& object : objects) {
        object.outline = false;
    }
}
void Scene::highlight_object(const std::string label) {
    unhighlight_all();
    objects[objects_map[label]].outline = true;
}
void Scene::highlight_mesh(const std::string label) {
    unhighlight_all();
    // TODO
}
void Scene::update(double elapted_time) {
    for (auto& object : objects)
        object.update(elapted_time);
}
void Scene::draw() {
    renderer.begin_frame(clear_color);
    renderer.draw_object(background, camera);
    renderer.draw(objects, camera);
}
