#ifndef RESSOURCES_HPP
#define RESSOURCES_HPP

#include "shader.hpp"
#include "mesh.hpp"
#include "assets.hpp"
#include "texture.hpp"
#include "material.hpp"
#include "io.hpp"

struct Ressources {
    Assets<GLMesh> meshs;
    Assets<Shader> shaders;
    Assets<Texture> textures;
    Assets<Material> materials;

    Ressources();
    void add_mesh(const std::string& label, Geometry3D& geometry);
    void add_mesh_ply(const std::string& label, const std::string& path);
    void add_shader(const std::string& label, const std::string& vertex_path, const std::string& fragment_path);
    void add_texture(const std::string& label, const std::string& texture_path);
    void add_material(const std::string& label, const std::string& shader);
};

#endif
