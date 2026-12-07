#include "../include/scene.hpp"

Scene::Scene(Ressources* ressources, int width, int height) : ressources(ressources),
                                                              camera(width, height),
                                                              renderer(width, height),
                                                              clear_color(glm::vec4(0.2f, 0.3f, 0.3f, 1.0f)),
                                                              ambient(glm::vec4(1.0)),
                                                              lightPosition(0.0, 10.0, 0.0),
                                                              lightColor(1.0),
                                                              specular_strength(0.5),
                                                              debug(false) {
    // Add background
    background = Object(ressources->meshs.get("background"), ressources->materials.get("background"));
}
void Scene::add_object(const std::string& label, Object&& object) {
    int index = objects.size();
    objects.push_back(std::move(object));
    objects_map[label] = index;
}
Object* Scene::get_object(const std::string& label) {
    auto it = objects_map.find(label);
    if (it != objects_map.end())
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
void Scene::update(const Clock& clock) {
    for (auto& object : objects)
        object.update(clock);
}
void Scene::draw() {
    RendererContext ctx{
        .projection    = camera.get_projection(),
        .view          = camera.get_view(),
        .ambient       = ambient,
        .lightPosition = lightPosition,
        .lightColor    = lightColor,
        .cameraPosition = camera.get_position(),
        .specularStrenght = specular_strength
    };
    renderer.begin_frame(clear_color);
    renderer.draw_object(background, ctx);
    renderer.draw(objects, ctx);
    if(debug) {
        debug_drawer.axes({}, 1);
        for(const auto& object: objects) {
            if(object.display_bounding_box) {
                glm::vec3 bbox_min = object.mesh->bbox_min;
                glm::vec3 bbox_max = object.mesh->bbox_max;
                debug_drawer.box(bbox_min, bbox_max, object.get_model_matrix(), glm::vec4(1, 0, 0, 1));
            }
        }
        debug_drawer.update();
        debug_drawer.draw(ctx);
    }
}
