#include "../include/scene.hpp"
#include <filesystem>
#include <limits>

Scene::Scene(Ressources* ressources, int width, int height) : ressources(ressources),
                                                              camera(width, height),
                                                              camera_target(""),
                                                              renderer(width, height),
                                                              clear_color(glm::vec4(0.2f, 0.3f, 0.3f, 1.0f)),
                                                              ambient(glm::vec4(1.0)),
                                                              lightPosition(0.0, 10.0, 0.0),
                                                              lightColor(1.0),
                                                              debug(false),
                                                              debug_axes(true),
                                                              pick_mode(PickMode::Face),
                                                              object_picked("") {
    // Add background
    background = Object(ressources->meshs.get("background"), ressources->materials.get("background"));
}
// Object
void Scene::add_object(const std::string& label, Object&& object) {
    int index = objects.size();
    objects.push_back(std::move(object));
    objects_label.push_back(label);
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
    if (it == objects_map.end())
        return;
    int id_delete = it->second;
    int id_last   = objects.size() - 1;
    if (id_delete < id_last) {
        objects[id_delete]                    = std::move(objects[id_last]);
        objects_label[id_delete]              = std::move(objects_label[id_last]);
        objects_map[objects_label[id_delete]] = id_delete;
    }
    objects.pop_back();
    objects_label.pop_back();
    objects_map.erase(it);
    if (label == camera_target)
        camera_target = "";
}
// Instance
void Scene::add_instance(const std::string& label, Instance&& instance) {
    int index = instances.size();
    instances.push_back(std::move(instance));
    instances_label.push_back(label);
    instances_map[label] = index;
}
Instance* Scene::get_instance(const std::string& label) {
    auto it = instances_map.find(label);
    if (it == instances_map.end())
        return nullptr;
    return &instances[it->second];
}
void Scene::del_instance(const std::string& label) {
    auto it = instances_map.find(label);
    if (it == instances_map.end())
        return;
    int id_delete = it->second;
    int id_last   = instances.size() - 1;
    if (id_delete < id_last) {
        instances[id_delete]                      = std::move(instances[id_last]);
        instances_label[id_delete]                = std::move(instances_label[id_last]);
        instances_map[instances_label[id_delete]] = id_delete;
    }
    instances.pop_back();
    instances_label.pop_back();
    instances_map.erase(it);
}
int Scene::add_billboard(const std::string& label, const std::string& texture_label, int n, const std::string& shader_label) {
    if (instances_map.contains(label))
        return -1;
    /* Create the material */
    // Get the texture
    Texture* texture = ressources->textures.get(texture_label);
    if (!texture)
        return -1;
    // Create the material
    if (ressources->add_material(label, shader_label) == -1)
        return -1;
    Material* material = ressources->materials.get(label);
    if (!material) {
        ressources->materials.remove(label);
        return -1;
    }
    material->blend_mode = BlendMode::Alpha;
    material->depth_mask = false;
    material->cull_mode  = CullMode::None;
    auto it              = material->uniform_to_texture.find("uTexture");
    if (it == material->uniform_to_texture.end()) {
        ressources->materials.remove(label);
        return -1;
    }
    it->second = texture;

    // Create the instance
    glm::vec2 unit_dims(
        pixel_to_unit(texture->width),
        pixel_to_unit(texture->height));
    Geometry3D geometry = get_geometry_rect(unit_dims, {1, 1});
    Instance instance(geometry, n, material);
    add_instance(label, std::move(instance));
    return 0;
}
// Camera
void Scene::set_camera_target(const std::string& object) {
    camera_target = object;
}
void Scene::update_camera() {
    auto it = objects_map.find(camera_target);
    if (it != objects_map.end())
        camera.target = objects[it->second].anim_state.transform.position;
    else
        camera.target = glm::vec3(0);
}
// Highlight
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
// Pick
void Scene::pick(GLFWwindow* window) {
    double xpos, ypos;
    int width, height;
    glfwGetCursorPos(window, &xpos, &ypos);
    glfwGetWindowSize(window, &width, &height);

    double xpos_world = 2 * (xpos / (double) (width)) - 1;
    double ypos_world = 1 - 2 * (ypos / (double) (height));

    glm::vec3 near(xpos_world, ypos_world, -1);
    glm::vec3 far(xpos_world, ypos_world, 1);
    glm::mat4 proj      = camera.get_projection();
    glm::mat4 view      = camera.get_view();
    glm::mat4 unproj    = glm::inverse(proj * view);
    glm::vec4 near_hom  = unproj * glm::vec4(near, 1.0);
    glm::vec4 far_hom   = glm::inverse(proj * view) * glm::vec4(far, 1.0);
    near                = glm::vec3(near_hom) / near_hom.w;
    far                 = glm::vec3(far_hom) / far_hom.w;
    glm::vec3 direction = far - near;
    Ray ray{near, direction};

    int best_object = -1;
    int best_face   = -1;
    int best_edge   = -1;
    int best_vertex = -1;
    float best_t    = std::numeric_limits<float>::max();
    Ray ray_projected;
    for (std::size_t i = 0; i < objects.size(); i++) {
        const Object& object = objects[i];
        int face;
        int edge;
        int vertex;
        float t;
        glm::mat4 model_inverse = glm::inverse(object.get_model_matrix());
        ray_projected.origin    = model_inverse * glm::vec4(ray.origin, 1.0);
        ray_projected.direction = model_inverse * glm::vec4(ray.direction, 0.0);
        if (object.mesh->geometry.get_face_hit(ray_projected, face, edge, vertex, t)) {
            if (t < best_t) {
                best_t      = t;
                best_face   = face;
                best_edge   = edge;
                best_vertex = vertex;
                best_object = i;
            }
        }
    }
    if (best_object != -1) {
        if (object_picked != objects_label[best_object]) {
            object_picked = objects_label[best_object];
            subset_picked.faces.clear();
            subset_picked.edges.clear();
            subset_picked.vertices.clear();
        }
        const SimplicialMesh smesh = objects[best_object].mesh->simplicial_mesh;
        switch (pick_mode) {
            case PickMode::Face: {
                auto it = subset_picked.faces.find(best_face);
                if (it == subset_picked.faces.end())
                    subset_picked.faces.insert(best_face);
                else
                    subset_picked.faces.erase(it);
                break;
            }
            case PickMode::Edge: {
                int e   = smesh.face_edges[best_face][best_edge];
                auto it = subset_picked.edges.find(e);
                if (it == subset_picked.edges.end())
                    subset_picked.edges.insert(e);
                else
                    subset_picked.edges.erase(it);
                break;
            }
            case PickMode::Vertex: {
                int v   = smesh.face_vertices[best_face][best_vertex];
                auto it = subset_picked.vertices.find(v);
                if (it == subset_picked.vertices.end())
                    subset_picked.vertices.insert(v);
                else
                    subset_picked.vertices.erase(it);
                break;
            }
        }
    }
}
// Update/draw
void Scene::update(const Clock& clock) {
    for (auto& object : objects)
        object.update(clock);
    for (auto& instance : instances)
        instance.update(clock);
    update_camera();
}
void Scene::draw() {
    RendererContext ctx{
        .projection     = camera.get_projection(),
        .view           = camera.get_view(),
        .ambient        = ambient,
        .lightPosition  = lightPosition,
        .lightColor     = lightColor,
        .cameraPosition = camera.get_position()};
    renderer.begin_frame(clear_color);
    renderer.draw_object(background, ctx);
    renderer.draw_objects(objects, ctx);
    renderer.draw_instances(instances, ctx);

    if (debug) {
        if (debug_axes)
            debug_drawer.axes({}, 1);
        for (const auto& object : objects) {
            if (object.display_bounding_box) {
                glm::vec3 bbox_min = object.mesh->bbox_min;
                glm::vec3 bbox_max = object.mesh->bbox_max;
                debug_drawer.box(bbox_min, bbox_max, object.get_model_matrix(), glm::vec4(1, 0, 0, 1));
            }
        }
        if (object_picked != "") {
            Object* object             = get_object(object_picked);
            const Geometry3D& geo      = object->mesh->geometry;
            const SimplicialMesh smesh = object->mesh->simplicial_mesh;
            const glm::mat4 model_mat  = object->get_model_matrix();
            for (int face : subset_picked.faces) {
                glm::vec3 A = geo.vertices[smesh.face_vertices[face][0]];
                glm::vec3 B = geo.vertices[smesh.face_vertices[face][1]];
                glm::vec3 C = geo.vertices[smesh.face_vertices[face][2]];
                A           = model_mat * glm::vec4(A, 1.0);
                B           = model_mat * glm::vec4(B, 1.0);
                C           = model_mat * glm::vec4(C, 1.0);
                debug_drawer.triangle(A, B, C, glm::vec4(0.95, 0.35, 0.30, 0.40));
            }
            for (int edge : subset_picked.edges) {
                glm::vec3 A = geo.vertices[smesh.edges[edge][0]];
                glm::vec3 B = geo.vertices[smesh.edges[edge][1]];
                A           = model_mat * glm::vec4(A, 1.0);
                B           = model_mat * glm::vec4(B, 1.0);
                debug_drawer.line(A, B, glm::vec4(0.10, 0.60, 0.35, 1.0));
            }
            for (int vertex : subset_picked.vertices) {
                glm::vec3 A = geo.vertices[vertex];
                A           = model_mat * glm::vec4(A, 1.0);
                debug_drawer.point(A, glm::vec4(0.10, 0.25, 0.75, 1.0));
            }
        }
        debug_drawer.update();
        debug_drawer.draw(ctx);
    }
}
