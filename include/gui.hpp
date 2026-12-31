#ifndef SPGE_GUI_HPP
#define SPGE_GUI_HPP

#include "../lib/imgui/imgui.h"
#include "../lib/imgui/imgui_stdlib.h"
#include "scene.hpp"
#include "callback.hpp"
#include <format>

/* Form */
struct Form {
    std::vector<std::string> error_msg;
};
void gui_form_display_error(const Form& form);

/* AssetForm */
template <typename T>
struct AssetForm : Form {
    std::string type;
    std::string label;
    virtual void form(Assets<T>& assets, Ressources& ressources) = 0;
    virtual int add(Assets<T>& assets, Ressources& ressources)   = 0;
    void submit(Assets<T>& assets, Ressources& ressources) {
        if (ImGui::Button(std::format("Add {}", type).c_str())) {
            error_msg.clear();
            if (label == "")
                error_msg.push_back("Label can't be empty");
            else if (assets.has(label))
                error_msg.push_back(std::format("{} with label \"{}\" already exist", type, label));
            else {
                if (add(assets, ressources) == -1)
                    error_msg.push_back("Error while adding the asset");
            }
        }
        gui_form_display_error(*this);
    }
    virtual void show(Assets<T>& assets, Ressources& ressources) {
        form(assets, ressources);
        submit(assets, ressources);
    }
};

/* Clock */
void gui_clock_editor(Clock& clock, bool* display);

/* Ressources */
template <typename T>
void gui_assets_editor(Assets<T>& assets, std::string name, bool* add, std::string& selected_label, T** selected_asset) {
    ImGui::PushID(name.c_str());
    if (ImGui::CollapsingHeader(name.c_str())) {
        for (auto& [label, asset] : assets.assets) {
            const bool is_selected = label == selected_label;
            if (ImGui::Selectable(label.c_str(), is_selected)) {
                selected_label  = label;
                *selected_asset = asset.get();
            }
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

/* Geometry */
struct SelectGeometryForm {
    const char* choices[4] = {"Sphere", "Cylinder", "Box", "File"};
    int current_choice     = 1;
    // Sphere/Cylinder
    int slices;
    int stacks;
    float radius;
    float len;
    // Box
    float box_dims[3] = {0.0f, 0.0f, 0.0f};
    int box_divs[3]   = {1, 1, 1};
    // OBJ/PLY
    char path[64] = "";
};
void gui_select_geometry(SelectGeometryForm& form);
void gui_select_geometry_box(SelectGeometryForm& form);
void gui_select_geometry_cylinder(SelectGeometryForm& form);
void gui_select_geometry_sphere(SelectGeometryForm& form);
void gui_select_geometry_path(SelectGeometryForm& form);
Geometry3D build_geometry_from_form(SelectGeometryForm& form);

/* Mesh */
struct AddMeshForm : AssetForm<GLMesh> {
    std::string type = "mesh";
    SelectGeometryForm geometry_form;
    virtual void form(Assets<GLMesh>& meshs, Ressources& ressources);
    virtual int add(Assets<GLMesh>& meshs, Ressources& ressources);
};
void gui_add_mesh(Ressources* ressources, bool* display);
void gui_edit_mesh(Ressources* ressources, GLMesh& mesh);
/* Shader */
struct AddShaderForm : AssetForm<Shader> {
    std::string type                 = "shader";
    std::string vertex_shader_path   = "";
    std::string fragment_shader_path = "";
    virtual void form(Assets<Shader>& meshs, Ressources& ressources);
    virtual int add(Assets<Shader>& meshs, Ressources& ressources);
};
void gui_add_shader(Ressources* ressources, bool* display);
/* Texture */
struct AddTextureForm : AssetForm<Texture> {
    std::string type = "texture";
    std::string path = "";
    virtual void form(Assets<Texture>& meshs, Ressources& ressources);
    virtual int add(Assets<Texture>& meshs, Ressources& ressources);
};
void gui_add_texture(Ressources* ressources, bool* display);
/* Material */
struct AddMaterialForm : AssetForm<Material> {
    std::string shader = "";
    float tint[4]      = {1.0, 1.0, 1.0, 1.0};
    int cull_mode      = 0;
    int blend_mode     = 0;
    bool depth_test    = true;
    bool depth_mask    = true;
    std::unordered_map<std::string, std::string> uniform_to_texture;
    virtual void form(Assets<Material>& meshs, Ressources& ressources);
    virtual int add(Assets<Material>& meshs, Ressources& ressources);
};
void gui_add_material(Ressources* ressources, bool* display);

/* Scene */
void gui_scene_editor(Scene* scene, bool* display);
struct AddObjectForm : Form {
    std::string label    = "";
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
struct AddInstanceForm : Form {
    std::string label = "";
    SelectGeometryForm geometry_form;
    int n_instance       = 1;
    std::string material = "instance_default";
};
void gui_add_instance(Scene* scene, bool* display);
bool gui_edit_instance(Scene* scene, Instance& instance);


/* Demo */
struct Demo;
struct UserData {
    GLFWwindow* window;
    Scene* scene;
    Demo* demo;
    int current_scene;
    Clock* global_clock;
    bool display_imgui = true;
    double last_time   = 0;
};
void switch_demo(UserData* data);
void gui_demo_select(UserData* data);

#endif
