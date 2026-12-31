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
    if (prev_material != object.material) {
        object.material->bind();
        prev_material = object.material;
    }
    const glm::vec4 wireframe_color = glm::vec4(0.60f, 0.76f, 0.96f, 1.0f);
    object.material->shader->set_mat4("uProjection", ctx.projection);
    object.material->shader->set_mat4("uView", ctx.view);
    object.material->shader->set_mat4("uTransform", object.get_model_matrix());
    object.material->shader->set_vec3("uViewPos", ctx.cameraPosition);
    object.material->shader->set_vec3("uLightPos", ctx.lightPosition);

    if (object.wireframe) {
        object.material->shader->set_vec4("uTint", wireframe_color);
        object.material->shader->set_vec3("uAmbientLight", glm::vec3(1.0));
        object.material->shader->set_vec3("uLightColor", glm::vec3(0.0));
        object.material->shader->set_float("uSpecularStrength", 0.0f);
    } else {
        object.material->shader->set_vec4("uTint", object.tint);
        object.material->shader->set_vec3("uAmbientLight", ctx.ambient);
        object.material->shader->set_vec3("uLightColor", ctx.lightColor);
        object.material->shader->set_float("uSpecularStrength", object.anim_state.specular_strength);
    }

    if (object.wireframe) {
        glEnable(GL_POLYGON_OFFSET_FILL);
        glPolygonOffset(1.0f, 1.0f);
    }
    object.mesh->draw();
    glDisable(GL_POLYGON_OFFSET_FILL);
    if(object.wireframe) {
        object.material->shader->set_vec4("uTint", glm::vec4(0.0, 0.0, 0.0, 1.0));
        object.mesh->draw_wireframe();
    }

//#ifndef __EMSCRIPTEN__
//    // Line pass
//    if (object.wireframe) {
//        object.material->shader->set_vec4("uTint", glm::vec4(0.0, 0.0, 0.0, 1.0));
//        glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);
//        object.mesh->draw();
//        glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
//    }
//#endif
}
void Renderer::draw_objects(const std::vector<Object>& objects, const RendererContext& ctx) {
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
void Renderer::draw_instance(const Instance& instance, const RendererContext& ctx) {
    if (prev_material != instance.material) {
        instance.material->bind();
        prev_material = instance.material;
    }
    instance.material->shader->set_mat4("uProjection", ctx.projection);
    instance.material->shader->set_mat4("uView", ctx.view);
    instance.material->shader->set_vec4("uTint", instance.tint);
    instance.material->shader->set_vec3("uAmbientLight", ctx.ambient);
    instance.material->shader->set_vec3("uLightPos", ctx.lightPosition);
    instance.material->shader->set_vec3("uLightColor", ctx.lightColor);
    instance.material->shader->set_vec3("uViewPos", ctx.cameraPosition);
    instance.material->shader->set_float("uSpecularStrength", instance.specular_strength);
#ifndef __EMSCRIPTEN__
    glPolygonMode(GL_FRONT_AND_BACK, instance.wireframe ? GL_LINE : GL_FILL);
#endif
    instance.draw();
#ifndef __EMSCRIPTEN__
    glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
#endif
}
void Renderer::draw_instances(const std::vector<Instance>& instances, const RendererContext& ctx) {
    std::vector<const Instance*> instances_visible;
    for (const Instance& instance : instances) {
        if (instance.visible)
            instances_visible.push_back(&instance);
    }
    std::sort(instances_visible.begin(), instances_visible.end(), [](const Instance* a, const Instance* b) {
        bool ta = a->material->blend_mode != BlendMode::Opaque;
        bool tb = b->material->blend_mode != BlendMode::Opaque;
        if (ta != tb)
            return !ta; // opaque first
        return a->material < b->material;
    });
    for (const Instance* instance : instances_visible) {
        draw_instance(*instance, ctx);
    }
}
