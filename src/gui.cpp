#include "../include/gui.hpp"
#include "../include/demo.hpp"
#include "../include/io.hpp"
#include <filesystem>

static ImGuiWindowFlags _gui_window_flags = ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoMove | ImGuiWindowFlags_AlwaysAutoResize |
                                            ImGuiWindowFlags_NoSavedSettings;

/* Form */
void gui_form_display_error(const Form& form) {
    for (const std::string& msg : form.error_msg) {
        ImGui::TextColored(ImVec4(1.0f, 0.3f, 0.3f, 1.0f), "%s", msg.c_str());
    }
}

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
    bool display_imgui                         = true;
    static bool add_mesh                       = false;
    static bool add_shader                     = false;
    static bool add_texture                    = false;
    static bool add_material                   = false;
    static std::string selected_label_mesh     = "";
    static std::string selected_label_shader   = "";
    static std::string selected_label_texture  = "";
    static std::string selected_label_material = "";
    static GLMesh* selected_mesh               = nullptr;
    static Shader* selected_shader             = nullptr;
    static Texture* selected_texture           = nullptr;
    static Material* selected_material         = nullptr;

    const ImGuiViewport* vp = ImGui::GetMainViewport();
    ImGuiWindowFlags flags  = ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_NoResize |
                              ImGuiWindowFlags_NoMove | ImGuiWindowFlags_AlwaysAutoResize |
                              ImGuiWindowFlags_NoSavedSettings | ImGuiWindowFlags_NoCollapse;
    ImGui::SetNextWindowPos(ImVec2(0, 0), ImGuiCond_Always);
    int gui_width = std::clamp(0.3 * vp->WorkSize.x, 250.0, 350.0);
    ImGui::SetNextWindowSize(ImVec2(gui_width, vp->WorkSize.y), ImGuiCond_Always);
    ImGui::Begin("Ressources", &display_imgui, _gui_window_flags);
    gui_assets_editor(ressources->meshs, "Mesh", &add_mesh, selected_label_mesh, &selected_mesh);
    if (selected_mesh != nullptr)
        gui_edit_mesh(ressources, *selected_mesh);
    gui_assets_editor(ressources->shaders, "Shader", &add_shader, selected_label_shader, &selected_shader);
    gui_assets_editor(ressources->textures, "Texture", &add_texture, selected_label_texture, &selected_texture);
    gui_assets_editor(ressources->materials, "Material", &add_material, selected_label_material, &selected_material);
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

/* Geometry */
void gui_select_geometry(SelectGeometryForm& form) {
    ImGui::ListBox("Geometry", &form.current_choice, form.choices, IM_COUNTOF(form.choices));
    switch (form.current_choice) {
        case 0:
            gui_select_geometry_sphere(form);
            break;
        case 1:
            gui_select_geometry_cylinder(form);
            break;
        case 2:
            gui_select_geometry_box(form);
            break;
        case 3:
            gui_select_geometry_path(form);
            break;
    }
}
void gui_select_geometry_sphere(SelectGeometryForm& form) {
    ImGui::InputFloat("Radius", &form.radius, 0.01f, 5.0f, "%.3f");
    ImGui::InputInt("Stacks", &form.stacks);
    ImGui::InputInt("Slices", &form.slices);
}
void gui_select_geometry_cylinder(SelectGeometryForm& form) {
    ImGui::InputFloat("Radius", &form.radius, 0.01f, 100.0f, "%.3f");
    ImGui::InputFloat("Length", &form.len, 0.01f, 100.0f, "%.3f");
    ImGui::InputInt("Stacks", &form.stacks);
    ImGui::InputInt("Slices", &form.slices);
}
void gui_select_geometry_box(SelectGeometryForm& form) {
    ImGui::InputFloat3("Dimension", &form.box_dims[0]);
    ImGui::InputInt3("Segments", &form.box_divs[0]);
}
void gui_select_geometry_path(SelectGeometryForm& form) {
    ImGui::InputText("path", form.path, IM_COUNTOF(form.path));
}
int build_geometry_from_form(SelectGeometryForm& form, Geometry3D& geometry) {
    int error = 0;
    switch (form.current_choice) {
        case 0:
            geometry = get_geometry_sphere(form.radius, form.stacks, form.slices);
            break;
        case 1:
            geometry = get_geometry_cylinder(form.radius, form.len, form.stacks, form.slices);
            break;
        case 2: {
            glm::vec3 dims(form.box_dims[0], form.box_dims[1], form.box_dims[2]);
            glm::ivec3 divs(form.box_divs[0], form.box_divs[1], form.box_divs[2]);
            geometry = get_geometry_box(dims, divs);
            break;
        }
        case 3:
            std::filesystem::path path(form.path);
            if (std::filesystem::exists(path)) {
                if (path.extension() == ".ply")
                    error = read_poly_ascii(path, geometry) == -1;
                if (path.extension() == ".obj")
                    error = read_obj(path, geometry) == -1;
                else
                    error = -1;
            } else
                error = -1;
            break;
    }
    return error;
}

/* Mesh */
void AddMeshForm::form(Assets<GLMesh>& meshs, Ressources& ressources) {
    ImGui::InputText("Label", &label);
    gui_select_geometry(geometry_form);
}
int AddMeshForm::add(Assets<GLMesh>& meshs, Ressources& ressources) {
    Geometry3D geometry;
    if (build_geometry_from_form(geometry_form, geometry) == -1)
        return -1;
    if (meshs.add(label, std::make_unique<GLMesh>(geometry)) == nullptr)
        return -1;
    return 0;
}
void gui_add_mesh(Ressources* ressources, bool* display) {
    ImGui::Begin("Mesh##add", display, ImGuiWindowFlags_MenuBar);
    static AddMeshForm form;
    form.show(ressources->meshs, *ressources);
    ImGui::End();
}
void gui_edit_mesh(Ressources* ressources, GLMesh& mesh) {
    static bool display;
    ImGui::Begin("Mesh##edit", &display, ImGuiWindowFlags_MenuBar);
    if (ImGui::Button("Recompute normals")) {
        std::printf("Recomputing normals\n");
        mesh.geometry.normals = mesh.geometry.get_vertex_normals();
        std::printf("Updating mesh\n");
        mesh.update(mesh.geometry.vertices, mesh.geometry.normals);
    }
    ImGui::End();
}

/* Shader */
void AddShaderForm::form(Assets<Shader>& shader, Ressources& ressources) {
    ImGui::InputText("Label", &label);
    ImGui::InputText("Vertex shader path", &vertex_shader_path);
    ImGui::InputText("Fragment shader path", &fragment_shader_path);
}
int AddShaderForm::add(Assets<Shader>& shaders, Ressources& ressources) {
    if (shaders.add(label, std::make_unique<Shader>(vertex_shader_path, fragment_shader_path)) == nullptr)
        return -1;
    return 0;
}
void gui_add_shader(Ressources* ressources, bool* display) {
    ImGui::Begin("Shader##add", display, ImGuiWindowFlags_MenuBar);
    static AddShaderForm form;
    form.show(ressources->shaders, *ressources);
    ImGui::End();
}

/* Texture */
void AddTextureForm::form(Assets<Texture>& textures, Ressources& ressources) {
    ImGui::InputText("Label", &label);
    ImGui::InputText("Path", &path);
}
int AddTextureForm::add(Assets<Texture>& textures, Ressources& ressources) {
    if (textures.add(label, std::make_unique<Texture>(path)) == nullptr)
        return -1;
    return 0;
}
void gui_add_texture(Ressources* ressources, bool* display) {
    ImGui::Begin("Texture##add", display, ImGuiWindowFlags_MenuBar);
    static AddTextureForm form;
    form.show(ressources->textures, *ressources);
    ImGui::End();
}

/* Material */
void AddMaterialForm::form(Assets<Material>& meshs, Ressources& ressources) {
    ImGui::InputText("Label", &label);
    gui_select_asset(ressources.shaders, "Shader", shader);
    Shader* sh = ressources.shaders.get(shader);
    if (sh) {
        ImGui::Text("Shader uniforms:");
        for (const std::string& sampler : sh->samplers)
            gui_select_asset(ressources.textures, sampler, uniform_to_texture[sampler]);
    }
    ImGui::InputFloat4("Tint", &tint[0]);
    const char* cull_mode_items[] = {"None", "Back", "Front"};
    ImGui::ListBox("Cull mode", &cull_mode, cull_mode_items, IM_COUNTOF(cull_mode_items), 4);
    const char* blend_mode_items[] = {"Opaque", "Alpha", "Additive"};
    ImGui::ListBox("Blend mode", &blend_mode, blend_mode_items, IM_COUNTOF(blend_mode_items), 4);
    ImGui::Checkbox("Depth test", &depth_test);
    ImGui::Checkbox("Depth mask", &depth_mask);
}
int AddMaterialForm::add(Assets<Material>& materials, Ressources& ressources) {
    if (ressources.add_material(label, shader) == -1)
        return -1;
    Material* material   = ressources.materials.get(label);
    material->tint       = glm::vec4(tint[0], tint[1], tint[2], tint[3]);
    material->cull_mode  = static_cast<CullMode>(cull_mode);
    material->blend_mode = static_cast<BlendMode>(blend_mode);
    material->depth_test = depth_test;
    material->depth_mask = depth_mask;
    for (const auto& [sampler, texture_label] : uniform_to_texture)
        material->uniform_to_texture[sampler] = ressources.textures.get(texture_label);
    return 0;
}
void gui_add_material(Ressources* ressources, bool* display) {
    static AddMaterialForm form;
    ImGui::Begin("Material##add", display, ImGuiWindowFlags_MenuBar);
    ImGui::InputText("Label", &form.label);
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
        form.error_msg.clear();
        if (form.label[0] == '\0')
            form.error_msg.push_back("Label can't be empty");
        else if (ressources->shaders.has(form.label))
            form.error_msg.push_back(std::format("Material with label \"{}\" already exist", form.label));
        else {
            if (ressources->add_material(form.label, form.shader) != -1) {
                Material* material   = ressources->materials.get(form.label);
                material->tint       = glm::vec4(form.tint[0], form.tint[1], form.tint[2], form.tint[3]);
                material->cull_mode  = static_cast<CullMode>(form.cull_mode);
                material->blend_mode = static_cast<BlendMode>(form.blend_mode);
                material->depth_test = form.depth_test;
                material->depth_mask = form.depth_mask;
                for (const auto& [sampler, texture_label] : form.uniform_to_texture)
                    material->uniform_to_texture[sampler] = ressources->textures.get(texture_label);
                form     = {};
                *display = false;
            } else
                form.error_msg.push_back("Error while adding the material");
        }
    }
    gui_form_display_error(form);
    ImGui::End();
}

/* Scene */
void gui_scene_editor(Scene* scene, bool* display) {
    bool display_imgui                   = true;
    static bool add_object               = false;
    static bool add_instance             = false;
    static std::string object_selected   = "";
    static std::string instance_selected = "";

    const ImGuiViewport* vp = ImGui::GetMainViewport();
    int gui_width           = std::clamp(0.3 * vp->WorkSize.x, 250.0, 350.0);
    ImGui::SetNextWindowPos(ImVec2(vp->WorkSize.x - gui_width, 0), ImGuiCond_Always);
    ImGui::SetNextWindowSize(ImVec2(gui_width, vp->WorkSize.y), ImGuiCond_Always);
    ImGui::Begin("Scene editor", &display_imgui, _gui_window_flags);
    if (ImGui::CollapsingHeader("Lights", ImGuiTreeNodeFlags_DefaultOpen)) {
        ImGui::ColorEdit3("Ambient Light", &scene->ambient[0]);
        ImGui::InputFloat3("Light pos", &scene->lightPosition[0]);
        ImGui::ColorEdit3("Light color", &scene->lightColor[0]);
    }
    if (ImGui::CollapsingHeader("Debug##collapse")) {
        ImGui::Checkbox("Debug", &scene->debug);
        ImGui::BeginDisabled(!scene->debug);
        ImGui::Checkbox("Axes", &scene->debug_axes);
        ImGui::Checkbox("Debug on top", &scene->debug_drawer.on_top);
        ImGui::EndDisabled();
    }
    if (ImGui::CollapsingHeader("Simplicial mesh##collapse")) {
        const char* modes[] = {"Face", "Edge", "Vertex"};
        int mode            = static_cast<int>(scene->pick_mode);
        if (ImGui::Combo("Pick mode", &mode, modes, IM_COUNTOF(modes)))
            scene->pick_mode = static_cast<Scene::PickMode>(mode);
        ImGui::Text("Picked: %s", scene->object_picked.c_str());
        Object* object = scene->get_object(scene->object_picked);
        if (object) {
            auto& mesh   = object->mesh->simplicial_mesh;
            auto& picked = scene->subset_picked;

            ImGui::SeparatorText("Operators");

            const float gap = ImGui::GetStyle().ItemSpacing.x;
            const ImVec2 size((ImGui::GetContentRegionAvail().x - gap) * 0.5f, 0.0f);

            if (ImGui::Button("Star", size))
                picked = mesh.star(picked);
            ImGui::SetItemTooltip("All simplices that contain the selection");
            ImGui::SameLine();
            if (ImGui::Button("Closure", size))
                picked = mesh.closure(picked);
            ImGui::SetItemTooltip("Smallest complex that contains the selection");

            if (ImGui::Button("Link", size))
                picked = mesh.link(picked);
            ImGui::SetItemTooltip("Closure of the star minus star of the closure");
            ImGui::SameLine();
            if (ImGui::Button("Boundary", size))
                picked = mesh.boundary(picked);
            ImGui::SetItemTooltip("Boundary of a pure complex");

            ImGui::SeparatorText("Selection");

            const ImVec4 green(0.40f, 0.85f, 0.45f, 1.0f);
            const ImVec4 red(0.95f, 0.45f, 0.40f, 1.0f);

            const bool is_complex = mesh.is_complex(picked);
            ImGui::Text("Complex:");
            ImGui::SameLine();
            ImGui::TextColored(is_complex ? green : red, is_complex ? "yes" : "no");

            const int degree = mesh.is_pure_complex(picked);
            ImGui::Text("Pure complex:");
            ImGui::SameLine();
            if (degree >= 0)
                ImGui::TextColored(green, "yes, degree %d", degree);
            else
                ImGui::TextColored(red, "no");
        } else {
            ImGui::TextDisabled("Pick an object to edit its mesh");
        }
    }
    if (ImGui::CollapsingHeader("Objects##collapse")) {
        for (const auto& [label, object] : scene->objects_map) {
            const bool is_selected = label == object_selected;
            if (ImGui::Selectable(label.c_str(), is_selected)) {
                scene->highlight_object(label);
                scene->set_camera_target(label);
                object_selected   = label;
                instance_selected = "";
            }
        }
        if (ImGui::Button("Add object")) {
            add_object   = true;
            add_instance = false;
        }
    }
    if (ImGui::CollapsingHeader("Instances##collapse")) {
        for (const auto& [label, object] : scene->instances_map) {
            const bool is_selected = label == instance_selected;
            if (ImGui::Selectable(label.c_str(), is_selected)) {
                scene->set_camera_target("ground");
                instance_selected = label;
                object_selected   = "";
            }
        }
        if (ImGui::Button("Add instance")) {
            add_instance = true;
            add_object   = false;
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
    if (add_instance)
        gui_add_instance(scene, &add_instance);
    if (instance_selected != "") {
        Instance* instance = scene->get_instance(instance_selected);
        if (instance && !gui_edit_instance(scene, *instance))
            instance_selected = "";
    }
}
/* Object */
void gui_add_object(Scene* scene, bool* display) {
    static AddObjectForm form;
    ImGui::Begin("Object##add", display, ImGuiWindowFlags_MenuBar);
    // Label
    ImGui::InputText("Label", &form.label);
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
        if (form.label == "") {
            form.label = std::format("object_{}", n);
            n++;
        }
        GLMesh* mesh       = scene->ressources->meshs.get(form.mesh);
        Material* material = scene->ressources->materials.get(form.material);
        // In theory shouldn't happen because we select from existing mesh/material
        if (mesh == nullptr) {
            form.error_msg.push_back(std::format("No mesh with label {}", form.mesh));
            ImGui::End();
            return;
        }
        if (material == nullptr) {
            form.error_msg.push_back(std::format("No material with label {}", form.material));
            ImGui::End();
            return;
        }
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
    ImGui::InputFloat("Specular strength", &object.anim_state.specular_strength);
    ImGui::Checkbox("Visible", &object.visible);
    ImGui::Checkbox("Wireframe", &object.wireframe);
    ImGui::Checkbox("Outline", &object.outline);
    ImGui::Checkbox("Bounding box", &object.display_bounding_box);
    gui_pick_asset(scene->ressources->meshs, "Mesh", object.mesh);
    gui_pick_asset(scene->ressources->materials, "Material", object.material);
    ImGui::End();

    return open;
}
/* Instance */
// TODO: Need to think about how to do this
// like maybe some preset of how the instance is setup (on a grid given axes, on a box, in a circle, etc...)
// Sounds fun to implement and see
void gui_add_instance(Scene* scene, bool* display) {
    ImGui::Begin("Instance##add", display, ImGuiWindowFlags_MenuBar);
    static AddInstanceForm form;
    ImGui::InputText("Label", &form.label);
    gui_select_geometry(form.geometry_form);
    ImGui::InputInt("Number of instance", &form.n_instance);
    gui_select_asset(scene->ressources->materials, "Material", form.material);
    static int n = 0;
    if (ImGui::Button("Add")) {
        if (form.label == "") {
            form.label = std::format("instance_{}", n);
            n++;
        }
    }
    Geometry3D geometry;
    if (build_geometry_from_form(form.geometry_form, geometry) == -1)
        form.error_msg.push_back(std::format("Couldn't build the geoemtry"));
    Material* material = scene->ressources->materials.get(form.material);
    if (material == nullptr) {
        form.error_msg.push_back(std::format("No material with label {}", form.material));
        ImGui::End();
        return;
    }
    Instance instance(geometry, form.n_instance, material);
    scene->add_instance(form.label, std::move(instance));
    form     = {};
    *display = false;
    ImGui::End();
}
bool gui_edit_instance(Scene* scene, Instance& instance) {
    bool open = true;

    ImGui::Begin("Instance##edit", &open);
    ImGui::ColorEdit4("Tint", &instance.tint[0]);
    ImGui::InputFloat("Specular strength", &instance.specular_strength);
    ImGui::Checkbox("Visible", &instance.visible);
    ImGui::Checkbox("Wireframe", &instance.wireframe);
    gui_pick_asset(scene->ressources->materials, "Material", instance.material);
    ImGui::End();

    return open;
}

/* Switch demo */
void switch_demo(UserData* data) {
    delete data->demo;
    data->demo = nullptr;
    switch (data->current_scene) {
        case 0:
            data->demo = new BunnyDemo();
            break;
        case 1:
            data->demo = new BouncingSphereDemo();
            break;
        case 2:
            data->demo = new CauldronDemo();
            break;
    }
    Ressources* ressources = data->scene->ressources;
    int width, height;
    glfwGetFramebufferSize(data->window, &width, &height);

    delete data->scene;
    ressources->materials.remove("smoke"); // recreated by add_billboard
    data->scene = new Scene(ressources, width, height);
    glfwSetWindowUserPointer(data->window, data->scene);
    data->demo->load(*data->scene);
}
void gui_demo_select(UserData* data) {
    const ImGuiViewport* vp = ImGui::GetMainViewport();
    ImVec2 anchor(vp->WorkPos.x + vp->WorkSize.x * 0.5f, vp->WorkPos.y + 10.0f);
    ImGui::SetNextWindowPos(anchor, ImGuiCond_Always, ImVec2(0.5f, 0.0f)); // Top center
    ImGui::Begin("Demo selection", nullptr, _gui_window_flags);

    const char* demos[] = {"Bunny", "Bouncing balls", "Cauldron"};
    ImGui::SetNextItemWidth(180);
    if (ImGui::Combo("Pick demo", &data->current_scene, demos, IM_COUNTOF(demos)))
        switch_demo(data);
    ImGui::End();
}
