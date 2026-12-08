#include "../include/renderer.hpp"
#include "../include/scene.hpp"

Renderer::Renderer(int width, int height) : prev_material(nullptr) {}

void Renderer::begin_frame(glm::vec4 clear_color) {
    prev_material = nullptr;
    glDepthMask(GL_TRUE);
    glClearColor(clear_color.r, clear_color.g, clear_color.b, clear_color.a);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
}
void Renderer::draw_object(const Object& object, const RendererContext& ctx) {
    if (!object.visible)
        return;
    if (prev_material != object.material) {
        object.material->bind();
        prev_material = object.material;
    }
    object.material->shader->set_mat4("uProjection", ctx.projection);
    object.material->shader->set_mat4("uView", ctx.view);
    object.material->shader->set_mat4("uTransform", object.get_model_matrix());
    object.material->shader->set_vec4("uTint", object.tint);
    object.material->shader->set_vec3("uAmbientLight", ctx.ambient);
    object.material->shader->set_vec3("uLightPos", ctx.lightPosition);
    object.material->shader->set_vec3("uLightColor", ctx.lightColor);
    object.material->shader->set_vec3("uViewPos", ctx.cameraPosition);
    object.material->shader->set_float("uSpecularStrength", ctx.specularStrenght);
    glPolygonMode(GL_FRONT_AND_BACK, object.wireframe ? GL_LINE : GL_FILL);
    object.mesh->draw();
}

void Renderer::draw(const std::vector<Object>& objects, const RendererContext& ctx) {
    std::vector<const Object*> objects_visible;
    for (const Object& object : objects) {
        if (object.visible)
            objects_visible.push_back(&object);
    }
    std::sort(objects_visible.begin(), objects_visible.end(), [](const Object* a, const Object* b) {
        bool ta = a->material->blend_mode != BlendMode::Opaque;
        bool tb = b->material->blend_mode != BlendMode::Opaque;
        if (ta != tb)
            return !ta; // opaque first
        return a->material < b->material;
    });
    for (const Object* object : objects_visible) {
        draw_object(*object, ctx);
    }
}
