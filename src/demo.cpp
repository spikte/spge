#include "../include/demo.hpp"
#include "../include/debug_draw.hpp"
#include "../include/io.hpp"
#include <format>
#include <random>

void load_demo_scene(Scene& scene) {
    Ressources& ressources = *scene.ressources;
    Geometry3D cylinder    = get_geometry_cylinder(1, 0.5, 10, 10);
    ressources.add_mesh("cylinder", cylinder);
    Geometry3D grid = get_geometry_rect({1, 1}, {100, 100});
    ressources.add_mesh("grid", grid);

    // Idea, a plateform (BOX) with a range of sphere going smaller and rotating around the main y axis
    // 0. Add some material
    // 0.1 Textures
    for (const std::string& color : {"Red", "Purple", "Orange", "Green", "Dark", "Light"}) {
        for (int i = 1; i < 14; i++) {
            std::string label = std::format("kenney_{}_{:02}", color, i);
            std::string path  = std::format("./assets/textures/Kenney/PNG/{}/texture_{:02}.png", color, i);
            ressources.add_texture(label, path);
            ressources.add_material(label, "texture");
            Material* material                       = ressources.materials.get(label);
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
    int i        = 0;
    while (radius >= 0.01f) {
        Geometry3D geo_sphere = get_geometry_sphere(radius, 50, 50);
        std::string label     = std::format("sphere_{}", radius);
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
    // 2. Grid
    scene.add_object("grid", Object(ressources.meshs.get("grid"), ressources.materials.get("kenney_Dark_07")));
    Object* object = scene.get_object("grid");
    object->rest.translate(glm::vec3(0, 3, 0));
    object->rest.rotate(PI / 2.f, glm::vec3(1, 0, 0));
}

/* Bunny Demo */
void BunnyDemo::load(Scene& scene) {
    Ressources& ressources = *scene.ressources;
    scene.debug = true;
    scene.debug_axes = false;
    ressources.add_mesh_obj("bunny", "./assets/mesh/bunny.obj");
    Object bunny    = Object(ressources.meshs.get("bunny"), ressources.materials.get("default"));
    bunny.wireframe = true;
    scene.add_object("bunny", std::move(bunny));
}
void BunnyDemo::update(Scene& scene, const Clock& clock) {
}

/* Sphere bounce */
static void gui_ball_demo_edit(BouncingSphereDemo& demo) {
    ImGui::Begin("Demo selection");
    ImGui::Separator();
    ImGui::SetNextItemWidth(180);
    ImGui::SliderInt("Balls / s", &demo.bps, 1, 200);
    ImGui::SetNextItemWidth(180);
    ImGui::SliderFloat("Lifetime", &demo.lifetime, 1.0f, 30.0f, "%.0f s");
    ImGui::End();
}
void BouncingSphereDemo::load(Scene& scene) {
    rng       = std::mt19937(std::random_device{}());
    g         = glm::vec3(0, -9.8, 0);
    radius    = 0.9;
    bps       = 1;
    nsphere   = 0;
    last_ball = 0;
    lifetime  = 2.0;

    Ressources& ressources = *scene.ressources;
    scene.lightColor       = glm::vec3(0.5, 0.5, 0.5);
    scene.debug            = true;

    // Ground
    Geometry3D cylindre = get_geometry_cylinder(0.01, 1.0, 2, 50, false);
    ressources.add_mesh("ground", cylindre);
    scene.add_object("ground", Object(ressources.meshs.get("ground"), ressources.materials.get("default")));
    Object& object = *scene.get_object("ground");
    object.tint    = glm::vec4(0.3f, 0.3f, 0.3f, 1.0f);
    object.rest.rotate(PI / 2.f, glm::vec3(1, 0, 0));

    // Sphere
    Geometry3D sphere = get_geometry_sphere(0.01, 50, 50);
    sphere.set_color(glm::vec4(0.5, 0.5, 1.0, 1.0));
    ressources.add_mesh("sphere", sphere);

    // Impact
    Geometry3D impact = get_geometry_cylinder(0.01, 0.01, 1, 50);
    impact.set_color(glm::vec4(0.0, 0.0, 0.0, 1.0));
    ressources.add_mesh("impact", impact);
}
void BouncingSphereDemo::update(Scene& scene, const Clock& clock) {
    gui_ball_demo_edit(*this);
    last_ball += clock.dt;
    if (last_ball >= 1.0 / (float) bps) {
        Ressources& ressources = *scene.ressources;
        scene.debug_drawer.axes({}, 1);

        // First we set v0y
        glm::vec3 v0;
        v0.y = std::uniform_real_distribution<float>(1.0, 5.0)(rng);
        // Then select a random theta between 0 and 2PI
        float theta = std::uniform_real_distribution<float>(0, 2 * PI)(rng);
        // Then we can compute v0x and v0z
        v0.x = radius * std::cos(theta) * (g.y / (-2 * v0.y));
        v0.z = radius * std::sin(theta) * (g.y / (-2 * v0.y));

        float t_bounce     = (-2 * v0.y) / g.y; // Assuming p0 = (0,0,0)
        glm::vec3 p_bounce = 0.5f * g * t_bounce * t_bounce + v0 * t_bounce + glm::vec3(0.0);

        // The ball
        std::string label                      = std::format("sphere{}", nsphere);
        Object sphere                          = Object(ressources.meshs.get("sphere"), ressources.materials.get("default"));
        std::unique_ptr<SequenceAnim> seq_anim = std::make_unique<SequenceAnim>(clock.total);
        seq_anim->add_animation(std::make_unique<GravityAnim>(0, v0, glm::vec3(0.0)), t_bounce);
        seq_anim->add_animation(std::make_unique<GravityAnim>(0, v0 * 0.8f, p_bounce), 50000);
        sphere.animations.push_back(std::move(seq_anim));
        scene.add_object(label, std::move(sphere));

        // The impact
        std::string impact_label = std::format("impact{}", nsphere);
        Object impact            = Object(ressources.meshs.get("impact"), ressources.materials.get("default_alpha"));
        impact.rest.rotate(PI / 2.f, glm::vec3(1, 0, 0));
        impact.rest.position   = p_bounce;
        impact.rest.position.y = 0.001f;
        impact.animations.push_back(std::make_unique<ImpactAnim>(clock.total + t_bounce, 1.0));
        scene.add_object(impact_label, std::move(impact));
        alive.push_back({clock.total, nsphere});
        nsphere++;
        last_ball = 0;

        while (!alive.empty() && clock.total - alive.front().first > lifetime) {
            scene.del_object(std::format("sphere{}", alive.front().second));
            scene.del_object(std::format("impact{}", alive.front().second));
            alive.pop_front();
        }
    }
}

/* Cauldron Demo */
void CauldronDemo::load(Scene& scene) {
    Ressources& ressources = *scene.ressources;

    // Color palette
    glm::vec4 cauldron_color = rgb(43, 38, 52, 255);
    glm::vec4 water_color    = rgb(92, 196, 104, 255);
    glm::vec4 spoon_color    = rgb(166, 112, 68, 255);
    glm::vec4 bubble_color   = rgb(196, 245, 200, 255);

    // Setup scene light
    scene.lightPosition = glm::vec3(0.0, 1.0, 5.0);
    scene.lightColor    = rgb(255, 214, 170, 255);
    scene.ambient       = rgb(40, 32, 58, 255);

    /* Mesh */
    // Cauldron
    // Cauldron is a bit offset to the right so I center it using its bounding box
    Geometry3D cauldron_geo;
    read_obj("./assets/mesh/cauldron.obj", cauldron_geo);
    cauldron_geo.center_bounding_box();
    ressources.add_mesh("cauldron", cauldron_geo);
    // Compute the normals
    GLMesh* mesh           = ressources.meshs.get("cauldron");
    mesh->geometry.normals = mesh->geometry.get_vertex_normals();
    mesh->update(mesh->geometry.vertices, mesh->geometry.normals);
    // Spoon
    ressources.add_mesh_obj("spoon", "./assets/mesh/spoon.obj");
    // Compute the normals
    mesh                   = ressources.meshs.get("cauldron");
    mesh->geometry.normals = mesh->geometry.get_vertex_normals();
    mesh->update(mesh->geometry.vertices, mesh->geometry.normals);
    // Cylinder
    Geometry3D cylinder = get_geometry_cylinder(0.1, 1.9, 1, 50);
    ressources.add_mesh("water", cylinder);

    /* Texture */
    // Smoke
    ressources.add_texture("smoke", "./assets/textures/smoke.png");

    /* Object */
    // Cauldron
    glm::vec3 center(0.0, 0.0, 0.0);
    Object cauldron(ressources.meshs.get("cauldron"), ressources.materials.get("default"));
    cauldron.rest.translate(center);
    cauldron.tint                         = cauldron_color;
    cauldron.anim_state.specular_strength = 0.3f;
    scene.add_object("cauldron", std::move(cauldron));
    // Cauldron water
    Object water(ressources.meshs.get("water"), ressources.materials.get("texture_unlit"));
    water.tint                         = water_color;
    water.anim_state.specular_strength = 0.0f;
    water.rest.rotate(PI / 2.f, glm::vec3(1, 0, 0));
    water.rest.position.y = 1.2;
    scene.add_object("water", std::move(water));
    // Spoon
    Object spoon(ressources.meshs.get("spoon"), ressources.materials.get("default"));
    spoon.rest.position.x = 0.2;
    spoon.tint            = spoon_color;
    scene.add_object("spoon", std::move(spoon));

    /* Particles */
    // Smoke
    const int max_smoke_particles = 50;
    scene.add_billboard("smoke", "smoke", max_smoke_particles);
    Instance* instance = scene.get_instance("smoke");
    smoke_emitter.rate = max_smoke_particles / 5.f;
    smoke_emitter.particles.resize(max_smoke_particles);
    smoke_emitter.init_modules.push_back(std::make_unique<InitLifetime>(5.0, 7.0));
    smoke_emitter.init_modules.push_back(std::make_unique<InitPositionCircle>(
        glm::vec3(center.x, center.y + 2.0, center.z),
        1.5,
        PI / 2.f,
        0,
        PI / 6));
    float speed = 1;
    smoke_emitter.init_modules.push_back(std::make_unique<InitVelocityCircle>(center, speed, speed, glm::vec3(0, 1, 0)));
    smoke_emitter.init_modules.push_back(std::make_unique<InitAcceleration>(
        glm::vec3(0.0, 0.0, 0.0),
        glm::vec3(0.0, 0.0, 0.0)));
    smoke_emitter.update_modules.push_back(std::make_unique<UpdateGravity>(glm::vec3(0, -1.f, 0)));
    smoke_emitter.update_modules.push_back(std::make_unique<UpdateColorByLifetime>(glm::vec4(1.0, 1.0, 1.0, 0.5), glm::vec4(1.0, 1.0, 1.0, 0.0)));

    // Bubble
    const int max_bubble_particles = 30;
    Geometry3D sphere              = get_geometry_sphere(0.1, 50, 50);
    Instance bubble_instance(sphere, max_bubble_particles, ressources.materials.get("instance"));
    bubble_instance.tint = bubble_color;
    scene.add_instance("bubble", std::move(bubble_instance));

    bubble_emitter.particles.resize(max_bubble_particles);
    bubble_emitter.rate = max_bubble_particles / 4.f;
    bubble_emitter.init_modules.push_back(std::make_unique<InitLifetime>(5.0, 5.0));
    bubble_emitter.init_modules.push_back(std::make_unique<InitPositionCircle>(
        glm::vec3(center.x, center.y + 1.2, center.z),
        0.5,
        PI / 2.f,
        0,
        PI / 12,
        true, // Random
        true  // Surface
        ));
    bubble_emitter.init_modules.push_back(std::make_unique<InitCustom>(
        [](ParticleData& particles, std::size_t start, std::size_t stop, std::mt19937&) {
            for (std::size_t i = start; i < stop; i++) {
                particles.origin[i] = particles.position[i];
            }
        }));
    bubble_emitter.init_modules.push_back(std::make_unique<InitScale>(0.1, 1.5));
    bubble_emitter.init_modules.push_back(std::make_unique<InitSeed>());

    bubble_emitter.update_modules.push_back(std::make_unique<UpdateCustom>(
        [](ParticleData& particles, std::size_t start, std::size_t stop, const Clock& clock) {
            for (std::size_t i = start; i < stop; i++) {
                particles.origin[i] += (float) clock.dt * glm::vec3(0, 1.5, 0);
            }
        }));
    bubble_emitter.update_modules.push_back(std::make_unique<UpdateRotateAroundOrigin>(
        0.5,
        PI / 2.f,
        0.0,
        PI));

    // Set the instance pointer after all instance are put into the vector
    // I should use a vector of unique_ptr
    bubble_emitter.instance = scene.get_instance("bubble");
    smoke_emitter.instance  = scene.get_instance("smoke");
}
void CauldronDemo::update(Scene& scene, const Clock& clock) {
    smoke_emitter.update(clock);
    bubble_emitter.update(clock);
}

/* Instance Demo */
void InstanceDemo::load(Scene& scene) {
    Ressources& ressources = *scene.ressources;

    Geometry3D geo_cauldron;
    read_obj("./assets/mesh/cauldron.obj", geo_cauldron);
    geo_cauldron.normals = geo_cauldron.get_vertex_normals();
    Instance cauldron(geo_cauldron, 15, ressources.materials.get("instance_normal"));
    int i = 0;
    for (InstanceObject& state : cauldron.instances) {
        state.rest.scale_by(0.2);
        state.rest.rotate(i * PI / 4, glm::vec3(1, 1, 1));
        state.rest.translate(glm::vec3(2.0 * cos(i * PI / 4), 0, 2.0 * sin(i * PI / 4)));
        i++;
    }
    cauldron.animations.push_back(std::make_unique<RotationAnim>(0.1, glm::vec3(1, 1, 1), 0));
    scene.add_instance("cauldrons", std::move(cauldron));
}
void InstanceDemo::update(Scene& scene, const Clock& clock) {
}
