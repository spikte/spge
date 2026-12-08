#ifndef SPGE_GUI_HPP
#define SPGE_GUI_HPP

#include "../lib/imgui.h"
#include "scene.hpp"

/* Clock */
void gui_clock_editor(Clock& clock, bool* display);

/* Ressources */
template <typename T>
void gui_assets_editor(Assets<T>& assets, std::string name, bool* add) {
    ImGui::PushID(name.c_str());
    static std::string asset_selected = "";
    if (ImGui::CollapsingHeader(name.c_str())) {
        for (const auto& [label, mesh] : assets.assets) {
            const bool is_selected = label == asset_selected;
            if (ImGui::Selectable(label.c_str(), is_selected))
                asset_selected = label;
        }
        if (ImGui::Button("Add"))
            *add = true;
    }
    ImGui::PopID();
}
template <typename T>
void gui_select_asset(Assets<T>& assets, std::string name, std::string& selected) {
    if (ImGui::BeginListBox(name.c_str())) {
        for (const auto& [label, _] : assets.assets) {
            const bool is_selected = selected == label;
            if (ImGui::Selectable(label.c_str(), is_selected))
                selected = label;
        }
        ImGui::EndListBox();
    }
}
template <typename T>
void gui_pick_asset(Assets<T>& assets, const char* name, T*& current) {
    if (ImGui::BeginListBox(name)) {
        for (const auto& [label, ptr] : assets.assets) {
            if (ImGui::Selectable(label.c_str(), ptr.get() == current))
                current = ptr.get();
        }
        ImGui::EndListBox();
    }
}
void gui_ressources_editor(Ressources* ressources, bool* display);

/* Mesh */
struct AddMeshForm {
    char label[64]   = "";
    int mesh_current = 1;
    // Box
    float box_dims[3] = {0.0f, 0.0f, 0.0f};
    int box_divs[3]   = {1, 1, 1};
    // Sphere
    float sphere_radius = 0.1f;
    int sphere_stacks   = 50;
    int sphere_slices   = 50;
    // PLY
    char ply_path[64] = "";
};
void gui_add_mesh_box(Ressources* ressources, AddMeshForm& form, bool* display);
void gui_add_mesh_sphere(Ressources* ressources, AddMeshForm& form, bool* display);
void gui_add_mesh_ply(Ressources* ressources, AddMeshForm& form, bool* display);
void gui_add_mesh(Ressources* ressources, bool* display);
/* Shader */
struct AddShaderForm {
    char label[64]                = "";
    char vertex_shader_path[64]   = "";
    char fragment_shader_path[64] = "";
};
void gui_add_shader(Ressources* ressources, bool* display);
/* Texture */
struct AddTextureForm {
    char label[64] = "";
    char path[64]  = "";
};
void gui_add_texture(Ressources* ressources, bool* display);
/* Material */
struct AddMaterialForm {
    char label[64]     = "";
    std::string shader = "";
    float tint[4]      = {1.0, 1.0, 1.0, 1.0};
    int cull_mode      = 0;
    int blend_mode     = 0;
    bool depth_test    = true;
    bool depth_mask    = true;
    std::unordered_map<std::string, std::string> uniform_to_texture;
};
void gui_add_material(Ressources* ressources, bool* display);

/* Scene */
void gui_scene_editor(Scene* scene, bool* display);
struct AddObjectForm {
    char label[64]       = "";
    std::string mesh     = "";
    std::string material = "default";
    float center[3]      = {0.0f, 0.0f, 0.0f};
    bool visible         = true;
    bool wireframe       = false;
    bool outline         = false;
    bool bounding_box    = false;
};
void gui_add_object(Scene* scene, bool* display);
bool gui_edit_object(Scene* scene, Object& object);

#endif
