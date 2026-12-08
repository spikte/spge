#include "../include/scene.hpp"

Scene::Scene(Ressources* ressources, int width, int height) : ressources(ressources),
                                                              camera(width, height),
                                                              camera_target(""),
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
    labels.push_back(label);
    objects_map[label] = index;
}
Object* Scene::get_object(const std::string& label) {
    auto it = objects_map.find(label);
    if (it != objects_map.end())
        return &objects[it->second];
    return nullptr;
}
void Scene::del_object(const std::string& label) {
    auto it = objects_map.find(label);
    if(it == objects_map.end())
        return;
    int id_delete = it->second;
    int id_last = objects.size() - 1;
    if(id_delete < id_last) {
        objects[id_delete] = std::move(objects[id_last]);
        labels[id_delete] = std::move(labels[id_last]);
        objects_map[labels[id_delete]] = id_delete;
    }
    objects.pop_back();
    labels.pop_back();
    objects_map.erase(it);
    if(label == camera_target)
        camera_target = "";
}
void Scene::set_camera_target(const std::string& object) {
    camera_target = object;
}
void Scene::update_camera() {
    auto it = objects_map.find(camera_target);
    if (it != objects_map.end())
        camera.target = objects[it->second].transform.position;
    else
        camera.target = glm::vec3(0);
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
    update_camera();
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
