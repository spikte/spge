#include "../include/gui.hpp"
#include <filesystem>

static ImGuiWindowFlags _gui_window_flags = ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoMove | ImGuiWindowFlags_AlwaysAutoResize |
                                            ImGuiWindowFlags_NoSavedSettings;

/* Clock */
void gui_clock_editor(Clock& clock, bool* display) {
    const ImGuiViewport* vp = ImGui::GetMainViewport();
    ImVec2 anchor(vp->WorkPos.x + vp->WorkSize.x * 0.5f, vp->WorkPos.y + vp->WorkSize.y - 10.0f);
    ImGui::SetNextWindowPos(anchor, ImGuiCond_Always, ImVec2(0.5f, 1.0f)); // Center around anchor.x
    ImGui::Begin("Clock", display, _gui_window_flags);

    // Pause
    if (ImGui::Button(clock.paused ? "Play" : "Pause", ImVec2(60, 0)))
        clock.paused = !clock.paused;
    ImGui::SameLine();

    // Display total time
    ImGui::Text("t = %.3f s", clock.total);

    // Speed slider (with some preset)
    ImGui::SliderFloat("Speed", &clock.speed, 0.01f, 10.0f, "%.2fx", ImGuiSliderFlags_Logarithmic);
    for (float s : {0.1f, 0.25f, 0.5f, 1.0f, 2.0f, 4.0f}) {
        char label[16];
        std::snprintf(label, sizeof(label), "%gx", s);
        if (ImGui::Button(label))
            clock.speed = s;
        ImGui::SameLine();
    }
    ImGui::NewLine();

    ImGui::End();
}

/* Ressources */
void gui_ressources_editor(Ressources* ressources, bool* display) {
    bool display_imgui       = true;
    static bool add_mesh     = false;
    static bool add_shader   = false;
    static bool add_texture  = false;
    static bool add_material = false;

    const ImGuiViewport* vp = ImGui::GetMainViewport();
    ImGuiWindowFlags flags  = ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_NoResize |
                              ImGuiWindowFlags_NoMove | ImGuiWindowFlags_AlwaysAutoResize |
                              ImGuiWindowFlags_NoSavedSettings | ImGuiWindowFlags_NoCollapse;
    ImGui::SetNextWindowPos(ImVec2(0, 0), ImGuiCond_Always);
    int gui_width = std::clamp(0.3 * vp->WorkSize.x, 250.0, 350.0);
    ImGui::SetNextWindowSize(ImVec2(gui_width, vp->WorkSize.y), ImGuiCond_Always);
    ImGui::Begin("Ressources", &display_imgui, _gui_window_flags);
    gui_assets_editor(ressources->meshs, "Mesh", &add_mesh);
    gui_assets_editor(ressources->shaders, "Shader", &add_shader);
    gui_assets_editor(ressources->textures, "Texture", &add_texture);
    gui_assets_editor(ressources->materials, "Material", &add_material);
    if (add_mesh)
        gui_add_mesh(ressources, &add_mesh);
    if (add_shader)
        gui_add_shader(ressources, &add_shader);
    if (add_texture)
        gui_add_texture(ressources, &add_texture);
    if (add_material)
        gui_add_material(ressources, &add_material);
    ImGui::End();
}

/* Mesh */
void gui_add_mesh_box(Ressources* ressources, AddMeshForm& form, bool* display) {
    ImGui::InputFloat3("Dimension", &form.box_dims[0]);
    ImGui::InputInt3("Segments", &form.box_divs[0]);
    if (ImGui::Button("Add")) {
        if (form.label[0] == '\0')
            std::snprintf(form.label, IM_COUNTOF(form.label), "box_%f-%f-%f_%d-%d-%d", form.box_dims[0], form.box_dims[1], form.box_dims[2], form.box_divs[0], form.box_divs[1], form.box_divs[2]);
        Geometry3D box = get_geometry_box(
            glm::vec3(form.box_dims[0], form.box_dims[1], form.box_dims[2]),
            glm::ivec3(form.box_divs[0], form.box_divs[1], form.box_divs[2]));
        ressources->add_mesh(form.label, box);
        *display = false;
        form     = {};
    }
}
void gui_add_mesh_sphere(Ressources* ressources, AddMeshForm& form, bool* display) {
    ImGui::InputFloat("Radius", &form.sphere_radius, 0.01f, 5.0f, "%.3f");
    ImGui::InputInt("Stacks", &form.sphere_stacks);
    ImGui::InputInt("Slices", &form.sphere_slices);
    if (ImGui::Button("Add")) {
        if (form.label[0] == '\0')
            std::snprintf(form.label, IM_COUNTOF(form.label), "sphere_%d_%d", form.sphere_stacks, form.sphere_slices);
        Geometry3D sphere = get_geometry_sphere(form.sphere_radius, form.sphere_stacks, form.sphere_slices);
        ressources->add_mesh(form.label, sphere);
        *display = false;
        form     = {};
    }
}
void gui_add_mesh_ply(Ressources* ressources, AddMeshForm& form, bool* display) {
    ImGui::InputText("path", form.ply_path, IM_COUNTOF(form.ply_path));
    if (ImGui::Button("Add")) {
        std::filesystem::path path(form.ply_path);
        if (form.label[0] == '\0')
            std::snprintf(form.label, sizeof(form.label), "%s", path.stem().string().c_str());
        if (std::filesystem::exists(path)) {
            ressources->add_mesh_ply(form.label, form.ply_path);
        }
        *display = false;
        form     = {};
    }
}
void gui_add_mesh(Ressources* ressources, bool* display) {
    static AddMeshForm form;
    ImGui::Begin("Mesh configuration", display, ImGuiWindowFlags_MenuBar);
    ImGui::InputText("Label", form.label, IM_COUNTOF(form.label));
    const char* items[] = {"Box", "Sphere", "PLY"};
    ImGui::ListBox("Mesh", &form.mesh_current, items, IM_COUNTOF(items), 4);
    switch (form.mesh_current) {
        case 0:
            gui_add_mesh_box(ressources, form, display);
            break;
        case 1:
            gui_add_mesh_sphere(ressources, form, display);
            break;
        case 2:
            gui_add_mesh_ply(ressources, form, display);
            break;
    }
    ImGui::End();
}
/* Shader */
void gui_add_shader(Ressources* ressources, bool* display) {
    static AddShaderForm form;
    ImGui::Begin("Shader configuration", display, ImGuiWindowFlags_MenuBar);
    ImGui::InputText("Label", form.label, IM_COUNTOF(form.label));
    ImGui::InputText("Vertex shader path", form.vertex_shader_path, IM_COUNTOF(form.vertex_shader_path));
    ImGui::InputText("Fragment shader path", form.fragment_shader_path, IM_COUNTOF(form.fragment_shader_path));
    if (ImGui::Button("Add shader")) {
        ressources->add_shader(form.label, form.vertex_shader_path, form.fragment_shader_path);
        *display = false;
    }
    ImGui::End();
}

/* Texture */
void gui_add_texture(Ressources* ressources, bool* display) {
    static AddTextureForm form;
    ImGui::Begin("Texture configuration", display, ImGuiWindowFlags_MenuBar);
    ImGui::InputText("Label", form.label, IM_COUNTOF(form.label));
    ImGui::InputText("Texture path", form.path, IM_COUNTOF(form.path));
    if (ImGui::Button("Add Texture")) {
        ressources->add_texture(form.label, form.path);
        *display = false;
        form     = {};
    }
    ImGui::End();
}

/* Material */
void gui_add_material(Ressources* ressources, bool* display) {
    static AddMaterialForm form;
    ImGui::Begin("Material configuration", display, ImGuiWindowFlags_MenuBar);
    ImGui::InputText("Label", form.label, IM_COUNTOF(form.label));
    gui_select_asset(ressources->shaders, "Shader", form.shader);
    Shader* sh = ressources->shaders.get(form.shader);
    if (sh) {
        ImGui::Text("Shader uniforms:");
        for (const std::string& sampler : sh->samplers)
            gui_select_asset(ressources->textures, sampler, form.uniform_to_texture[sampler]);
    }
    ImGui::InputFloat4("Tint", &form.tint[0]);
    const char* cull_mode_items[] = {"None", "Back", "Front"};
    ImGui::ListBox("Cull mode", &form.cull_mode, cull_mode_items, IM_COUNTOF(cull_mode_items), 4);
    const char* blend_mode_items[] = {"Opaque", "Alpha", "Additive"};
    ImGui::ListBox("Blend mode", &form.blend_mode, blend_mode_items, IM_COUNTOF(blend_mode_items), 4);
    ImGui::Checkbox("Depth test", &form.depth_test);
    ImGui::Checkbox("Depth mask", &form.depth_mask);
    if (ImGui::Button("Add Material")) {
        ressources->add_material(form.label, form.shader);
        Material* material   = ressources->materials.get(form.label);
        material->tint       = glm::vec4(form.tint[0], form.tint[1], form.tint[2], form.tint[3]);
        material->cull_mode  = static_cast<CullMode>(form.cull_mode);
        material->blend_mode = static_cast<BlendMode>(form.blend_mode);
        material->depth_test = form.depth_test;
        material->depth_mask = form.depth_mask;
        for (const auto& [sampler, texture_label] : form.uniform_to_texture)
            material->uniform_to_texture[sampler] = ressources->textures.get(texture_label);
        form = {};
    }
    ImGui::End();
}

/* Scene */
void gui_scene_editor(Scene* scene, bool* display) {
    bool display_imgui                 = true;
    static bool add_object             = false;
    static std::string object_selected = "";

    const ImGuiViewport* vp = ImGui::GetMainViewport();
    int gui_width           = std::clamp(0.3 * vp->WorkSize.x, 250.0, 350.0);
    ImGui::SetNextWindowPos(ImVec2(vp->WorkSize.x - gui_width, 0), ImGuiCond_Always);
    ImGui::SetNextWindowSize(ImVec2(gui_width, vp->WorkSize.y), ImGuiCond_Always);
    ImGui::Begin("Scene editor", &display_imgui, _gui_window_flags);
    ImGui::ColorEdit3("Ambient Light", &scene->ambient[0]);
    ImGui::InputFloat3("Light pos", &scene->lightPosition[0]);
    ImGui::ColorEdit3("Light color", &scene->lightColor[0]);
    ImGui::InputFloat("Specular strenght", &scene->specular_strength);
    ImGui::Checkbox("Debug", &scene->debug);
    ImGui::BeginDisabled(!scene->debug);
    ImGui::Checkbox("Debug on top", &scene->debug_drawer.on_top);
    ImGui::EndDisabled();
    if (ImGui::CollapsingHeader("Object")) {
        for (const auto& [label, object] : scene->objects_map) {
            const bool is_selected = label == object_selected;
            if (ImGui::Selectable(label.c_str(), is_selected)) {
                scene->highlight_object(label);
                scene->set_camera_target(label);
                object_selected = label;
            }
        }
        if (ImGui::Button("Add object")) {
            add_object = true;
        }
    }
    ImGui::End();
    if (add_object)
        gui_add_object(scene, &add_object);
    if (object_selected != "") {
        Object* object = scene->get_object(object_selected);
        if (object && !gui_edit_object(scene, *object))
            object_selected = "";
    }
}
void gui_add_object(Scene* scene, bool* display) {
    static AddObjectForm form;
    ImGui::Begin("Object configuration", display, ImGuiWindowFlags_MenuBar);
    // Label
    ImGui::InputText("Label", form.label, IM_COUNTOF(form.label));
    // Mesh
    gui_select_asset(scene->ressources->meshs, "Object mesh", form.mesh);
    // Shader
    gui_select_asset(scene->ressources->materials, "Object material", form.material);
    // Coords
    ImGui::InputFloat3("Center", &form.center[0]);
    // Other
    ImGui::Checkbox("Visible", &form.visible);
    ImGui::Checkbox("Wireframe", &form.wireframe);
    ImGui::Checkbox("Outline", &form.outline);
    static int n = 0;
    if (ImGui::Button("Add")) {
        if (form.label[0] == '\0') {
            std::snprintf(form.label, IM_COUNTOF(form.label), "object_%d", n);
            n++;
        }
        GLMesh* mesh         = scene->ressources->meshs.get(form.mesh);
        Material* material   = scene->ressources->materials.get(form.material);
        Object object        = Object(mesh, material);
        object.visible       = form.visible;
        object.wireframe     = form.wireframe;
        object.outline       = form.outline;
        object.rest.position = glm::vec3(form.center[0], form.center[1], form.center[2]);
        scene->add_object(form.label, std::move(object));
        form     = {};
        *display = false;
    }

    ImGui::End();
}
bool gui_edit_object(Scene* scene, Object& object) {
    bool open = true;

    ImGui::Begin("Object##edit", &open);
    ImGui::InputFloat3("Position", &object.rest.position[0]);
    ImGui::ColorEdit4("Tint", &object.tint[0]);
    ImGui::Checkbox("Visible", &object.visible);
    ImGui::Checkbox("Wireframe", &object.wireframe);
    ImGui::Checkbox("Outline", &object.outline);
    ImGui::Checkbox("Bounding box", &object.display_bounding_box);
    gui_pick_asset(scene->ressources->meshs, "Mesh", object.mesh);
    gui_pick_asset(scene->ressources->materials, "Material", object.material);
    ImGui::End();

    return open;
}
