#include "../include/demo.hpp"
#include <format>
#include "../include/debug_draw.hpp"

void load_demo_scene(Scene& scene) {
    Ressources& ressources = *scene.ressources;
    Geometry3D cylinder = get_geometry_cylinder(1, 0.5, 10, 10);
    ressources.add_mesh("cylinder", cylinder);

    // Idea, a plateform (BOX) with a range of sphere going smaller and rotating around the main y axis
    // 0. Add some material
    // 0.1 Textures
    for(const std::string& color: {"Red", "Purple", "Orange", "Green", "Dark", "Light"}) {
        for(int i = 1; i < 14; i++) {
            std::string label = std::format("kenney_{}_{:02}", color, i);
            std::string path = std::format("./assets/textures/Kenney/PNG/{}/texture_{:02}.png", color, i);
            ressources.add_texture(label, path);
            ressources.add_material(label, "texture");
            Material* material = ressources.materials.get(label);
            material->uniform_to_texture["uTexture"] = ressources.textures.get(label);
        }
    }
    // 1. Ground (a box)
    Geometry3D geo_box = get_geometry_box({5.0, 0.01, 5.0}, {1, 1, 1});
    ressources.add_mesh("ground", geo_box);
    scene.add_object("ground", Object(ressources.meshs.get("ground"), ressources.materials.get("kenney_Dark_07")));

    // 1. Spheres
    float radius = 0.5f;
    float offset = 0;
    int i = 0;
    while(radius >= 0.01f) {
        Geometry3D geo_sphere = get_geometry_sphere(radius, 50, 50);
        std::string label = std::format("sphere_{}", radius);
        ressources.add_mesh(label, geo_sphere);
        scene.add_object(label, Object(ressources.meshs.get(label), ressources.materials.get("kenney_Red_07")));
        Object* object = scene.get_object(label);
        object->rest.translate(glm::vec3(offset, radius, 0.0));
        object->animations.push_back(std::make_unique<RotationAnim>(0.5, glm::vec3(0, i % 2 == 0 ? 1 : -1, 0), true));
        std::unique_ptr<SequenceAnim> seq_anim = std::make_unique<SequenceAnim>();
        seq_anim->add_animation(std::make_unique<TranslationAnim>(0.5, glm::vec3(0, 1, 0), true), 1);
        seq_anim->add_animation(std::make_unique<TranslationAnim>(0.5, glm::vec3(0, -1, 0), true), 1);
        object->animations.push_back(std::move(seq_anim));
        offset += 2 * radius;
        radius /= 2.f;
        i++;
    }
}
