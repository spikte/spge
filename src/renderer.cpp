#include "../include/renderer.hpp"
#include "../include/scene.hpp"

Renderer::Renderer(int width, int height): prev_material(nullptr) {}

void Renderer::begin_frame(glm::vec4 clear_color) {
    glDepthMask(GL_TRUE);
    glClearColor(clear_color.r, clear_color.g, clear_color.b, clear_color.a);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
}
void Renderer::draw_object(const Object& object, const Camera& camera) {
    if (!object.visible)
        return;
    if(prev_material != object.material) {
        object.material->bind();
        prev_material = object.material;
    }
    object.material->shader->set_mat4("uProjection", camera.get_projection());
    object.material->shader->set_mat4("uView", camera.get_view());
    object.material->shader->set_mat4("uTransform", object.get_model_matrix());
    glPolygonMode(GL_FRONT_AND_BACK, object.wireframe ? GL_LINE : GL_FILL);
    object.mesh->draw();
}

void Renderer::draw(const std::vector<Object>& objects, const Camera& camera) {
    std::vector<const Object*> objects_visible;
    for (const Object& object : objects) {
        if (object.visible)
            objects_visible.push_back(&object);
    }
    std::sort(objects_visible.begin(), objects_visible.end(), [](const Object* a, const Object* b) { return a->material < b->material; });
    prev_material = nullptr;
    for (const Object* object : objects_visible) {
        draw_object(*object, camera);
    }
}
