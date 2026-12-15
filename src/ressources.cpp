#include "../include/ressources.hpp"
#include "../include/io.hpp"
#include <memory>

Ressources::Ressources() {
    // Default shaders
    add_shader("default", "./assets/shaders/vertex/default.shader", "./assets/shaders/fragment/default.shader");
    add_shader("noproj", "./assets/shaders/vertex/noproj.shader", "./assets/shaders/fragment/default.shader");
    add_shader("normal", "./assets/shaders/vertex/default.shader", "./assets/shaders/fragment/normals.shader");
    add_shader("texture", "./assets/shaders/vertex/default.shader", "./assets/shaders/fragment/texture.shader");
    add_shader("texture_unlit", "./assets/shaders/vertex/default.shader", "./assets/shaders/fragment/texture_unlit.shader");
    add_shader("instance", "./assets/shaders/vertex/default_instance.shader", "./assets/shaders/fragment/texture.shader");
    add_shader("instance_normal", "./assets/shaders/vertex/default_instance.shader", "./assets/shaders/fragment/normals.shader");
    add_shader("instance_billboard", "./assets/shaders/vertex/instance_billboard.shader", "./assets/shaders/fragment/texture_unlit.shader");
    add_shader("instance_billboard_lit", "./assets/shaders/vertex/instance_billboard.shader", "./assets/shaders/fragment/texture.shader");

    // Default mesh
    std::vector<glm::vec4> colors = {{0.78, 0.87, 0.97, 1},
                                     {0.78, 0.87, 0.97, 1},
                                     {0.95, 0.97, 0.99, 1},
                                     {0.95, 0.97, 0.99, 1}};
    Geometry3D geometry           = get_geometry_background(colors);
    add_mesh("background", geometry);

    // Default texture
    unsigned char white[4] = {255, 255, 255, 255};
    textures.add("default", std::make_unique<Texture>(1, 1, white));

    // Default materials
    add_material("default", "default");
    add_material("default_alpha", "default");
    Material* m   = materials.get("default_alpha");
    m->blend_mode = BlendMode::Alpha;
    m->depth_mask = false;

    add_material("normal", "normal");
    add_material("background", "noproj");
    Material* material   = materials.get("background");
    material->depth_test = false;
    material->depth_mask = false;
    material->cull_mode  = CullMode::None;
    add_material("texture", "texture");
    add_material("instance", "instance");
    add_material("instance_normal", "instance_normal");
    add_material("instance_billboard", "instance_billoard");
    add_material("texture_unlit", "texture_unlit");
}
void Ressources::add_mesh(const std::string& label, Geometry3D& geometry) {
    meshs.add(label, std::make_unique<GLMesh>(geometry));
}
int Ressources::add_mesh_ply(const std::string& label, const std::string& path) {
    Geometry3D geometry;

    if (read_poly_ascii(path, geometry) == -1)
        return -1;
    std::string mesh = label;
    add_mesh(mesh, geometry);
    return 1;
}
int Ressources::add_mesh_obj(const std::string& label, const std::string& path) {
    Geometry3D geometry;

    if (read_obj(path, geometry) == -1)
        return -1;
    geometry.triangulate();
    std::string mesh = label;
    add_mesh(mesh, geometry);
    return 1;
}
int Ressources::add_shader(const std::string& label, const std::string& vertex_path, const std::string& fragment_path) {
    if (shaders.add(label, std::make_unique<Shader>(vertex_path, fragment_path)) != nullptr)
        return 0;
    return -1;
}
int Ressources::add_texture(const std::string& label, const std::string& texture_path) {
    if (textures.add(label, std::make_unique<Texture>(texture_path)) != nullptr)
        return 0;
    return -1;
}
int Ressources::add_material(const std::string& label, const std::string& shader) {
    Shader* sh = shaders.get(shader);
    if (sh == nullptr)
        return -1;
    if (materials.add(label, std::make_unique<Material>(sh)) == nullptr)
        return -1;
    Material* material = materials.get(label);
    // Should not happen in theory
    if (material == nullptr)
        return -1;
    material->default_texture = textures.get("default");
    for (const auto& name : sh->samplers) {
        material->uniform_to_texture[name] = nullptr;
    }
    return 0;
}
