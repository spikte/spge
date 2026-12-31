#include "../include/particle.hpp"
#include <random>

/* ParticleData */
ParticleData::ParticleData() : alive(0) {}
void ParticleData::resize(int n) {
    if (n == position.size())
        return;
    position.resize(n);
    origin.resize(n);
    scale.resize(n, glm::vec3(1.0));
    rotation.resize(n, glm::quat(1.0, 0.0, 0.0, 0.0));
    velocity.resize(n);
    acceleration.resize(n);
    color.resize(n, glm::vec4(1.0));
    age.resize(n);
    lifetime.resize(n);
    seed.resize(n);
}
void ParticleData::kill(int i) {
    if (i >= alive)
        return;
    std::size_t last = alive - 1;
    position[i]      = position[last];
    origin[i]        = origin[last];
    scale[i]         = scale[last];
    rotation[i]      = rotation[last];
    velocity[i]      = velocity[last];
    acceleration[i]  = acceleration[last];
    color[i]         = color[last];
    age[i]           = age[last];
    lifetime[i]      = lifetime[last];
    seed[i]          = seed[last];
    alive--;
}

/* ParticleEmitter */
ParticleEmitter::ParticleEmitter() : instance(nullptr),
                                     rate(10),
                                     spawn_accumulator(0),
                                     rng(std::random_device{}()) {}

void ParticleEmitter::spawn(int n) {
    std::size_t start = particles.alive;
    std::size_t stop  = std::min(start + n, particles.position.size());

    for (auto& module : init_modules)
        module->init(particles, start, stop, rng);
    particles.alive += stop - start;
}
void ParticleEmitter::update(const Clock& clock) {
    // Spawn
    spawn_accumulator += clock.dt * rate;
    spawn(spawn_accumulator);
    spawn_accumulator -= int(spawn_accumulator);

    // Age and kill
    for (std::size_t i = particles.alive; i-- > 0;) { // So we do the decrement before the loop
        particles.age[i] += clock.dt;
        if (particles.age[i] >= particles.lifetime[i])
            particles.kill(i);
    }

    // Update
    for (auto& module : update_modules)
        module->update(particles, 0, particles.alive, clock);

    // Propagate to the instance
    if (!instance)
        return;
    for (int i = 0; i < particles.alive; i++) {
        instance->instances[i].anim_state.transform.position = particles.position[i];
        instance->instances[i].anim_state.color              = particles.color[i];
        instance->instances[i].anim_state.transform.scale    = particles.scale[i];
        instance->instances[i].anim_state.transform.rotation = particles.rotation[i];
    }
    instance->update_buffer();
    instance->n_draw = particles.alive;
}

/* Modules */
/* Init */
InitCustom::InitCustom(std::function<void(ParticleData&, std::size_t, std::size_t, std::mt19937&)> init_func) : init_func(init_func) {}
void InitCustom::init(ParticleData& particles, std::size_t start, std::size_t stop, std::mt19937& rng) {
    init_func(particles, start, stop, rng);
}
InitLifetime::InitLifetime(float min_lifetime, float max_lifetime) : min_lifetime(min_lifetime),
                                                                     max_lifetime(max_lifetime) {}
void InitLifetime::init(ParticleData& particles, std::size_t start, std::size_t stop, std::mt19937& rng) {
    for (int i = start; i < stop; i++) {
        particles.age[i]      = 0;
        particles.lifetime[i] = std::uniform_real_distribution<float>(min_lifetime, max_lifetime)(rng);
    }
}
InitPositionCircle::InitPositionCircle(glm::vec3 center, float radius, float theta, float phi, float angle_offset, bool random, bool surface) : center(center),
                                                                                                                                                radius(radius),
                                                                                                                                                theta(theta),
                                                                                                                                                phi(phi),
                                                                                                                                                angle_offset(angle_offset),
                                                                                                                                                last_angle(0),
                                                                                                                                                random(random),
                                                                                                                                                surface(surface) {}
void InitPositionCircle::init(ParticleData& particles, std::size_t start, std::size_t stop, std::mt19937& rng) {
    glm::quat project_rotation = glm::angleAxis(phi, glm::vec3(0, 0, 1)) * glm::angleAxis(theta, glm::vec3(1, 0, 0));
    // If random is false and surface is true surface is not taken into account
    if (!random) {
        for (int i = start; i < stop; i++) {
            float angle           = angle_offset * last_angle;
            glm::quat rotation    = glm::angleAxis(angle, glm::vec3(0, 0, 1));
            particles.position[i] = center + project_rotation * rotation * glm::vec3(radius, 0, 0);
            last_angle            = std::fmod(last_angle + 1, 4 * PI);
        }
    } else {
        for (int i = start; i < stop; i++) {
            float angle           = std::uniform_real_distribution<float>(0, 2 * PI)(rng);
            glm::quat rotation    = glm::angleAxis(angle, glm::vec3(0, 0, 1));
            particles.position[i] = center + project_rotation * rotation * glm::vec3(radius, 0, 0);
            if (surface) {
                glm::vec3 dir = particles.position[i] - center;
                particles.position[i] += dir * std::uniform_real_distribution<float>(0, 1)(rng);
            }
        }
    }
}
InitVelocity::InitVelocity(glm::vec3 min_velocity, glm::vec3 max_velocity) : min_velocity(min_velocity),
                                                                             max_velocity(max_velocity) {}
void InitVelocity::init(ParticleData& particles, std::size_t start, std::size_t stop, std::mt19937& rng) {
    for (int i = start; i < stop; i++) {
        particles.velocity[i] = glm::vec3(
            std::uniform_real_distribution<float>(min_velocity.x, max_velocity.x)(rng),
            std::uniform_real_distribution<float>(min_velocity.y, max_velocity.y)(rng),
            std::uniform_real_distribution<float>(min_velocity.z, max_velocity.z)(rng));
    }
}
InitAcceleration::InitAcceleration(glm::vec3 min_acceleration, glm::vec3 max_acceleration) : min_acceleration(min_acceleration),
                                                                                             max_acceleration(max_acceleration) {}
void InitAcceleration::init(ParticleData& particles, std::size_t start, std::size_t stop, std::mt19937& rng) {
    for (int i = start; i < stop; i++) {
        particles.acceleration[i] = glm::vec3(
            std::uniform_real_distribution<float>(min_acceleration.x, max_acceleration.x)(rng),
            std::uniform_real_distribution<float>(min_acceleration.y, max_acceleration.y)(rng),
            std::uniform_real_distribution<float>(min_acceleration.z, max_acceleration.z)(rng));
    }
}
InitVelocityCircle::InitVelocityCircle(glm::vec3 center, float min_speed, float max_speed, glm::vec3 center_offset) : center(center), min_speed(min_speed), max_speed(max_speed), center_offset(center_offset) {}
void InitVelocityCircle::init(ParticleData& particles, std::size_t start, std::size_t stop, std::mt19937& rng) {
    std::uniform_real_distribution<float> speed(min_speed, max_speed);
    for (std::size_t i = start; i < stop; i++) {
        glm::vec3 dir = particles.position[i] - center;
        dir += center_offset;
        float len = glm::length(dir);
        dir /= len;
        float speed           = std::uniform_real_distribution<float>(min_speed, max_speed)(rng);
        particles.velocity[i] = dir * speed;
    }
}
InitScale::InitScale(float min_scale, float max_scale) : min_scale(min_scale), max_scale(max_scale) {}
void InitScale::init(ParticleData& particles, std::size_t start, std::size_t stop, std::mt19937& rng) {
    for (int i = start; i < stop; i++) {
        float scale        = std::uniform_real_distribution<float>(min_scale, max_scale)(rng);
        particles.scale[i] = glm::vec3(scale);
    }
}
InitSeed::InitSeed() {}
void InitSeed::init(ParticleData& particles, std::size_t start, std::size_t stop, std::mt19937& rng) {
    for (std::size_t i = start; i < stop; i++)
        particles.seed[i] = std::uniform_real_distribution<float>(0, 1.0)(rng);
}

/* Update */
UpdateCustom::UpdateCustom(std::function<void(ParticleData&, std::size_t, std::size_t, const Clock&)> update_func) : update_func(update_func) {}
void UpdateCustom::update(ParticleData& particles, std::size_t start, std::size_t stop, const Clock& clock) {
    update_func(particles, start, stop, clock);
}
UpdateGravity::UpdateGravity(glm::vec3 g) : g(g) {}
void UpdateGravity::update(ParticleData& particles, std::size_t start, std::size_t stop, const Clock& clock) {
    for (int i = start; i < stop; i++) {
        particles.velocity[i] += (particles.acceleration[i] + g) * (float) clock.dt;
        particles.position[i] += particles.velocity[i] * (float) clock.dt;
    }
}
UpdateColor::UpdateColor(glm::vec4 color_offset) : color_offset(color_offset) {}
void UpdateColor::update(ParticleData& p, std::size_t start, std::size_t stop, const Clock& clock) {
    for (int i = start; i < stop; i++) {
        p.color[i] += color_offset * (float) clock.dt;
    }
}
UpdateColorByLifetime::UpdateColorByLifetime(glm::vec4 from, glm::vec4 to) : from(from), to(to) {}
void UpdateColorByLifetime::update(ParticleData& particles, std::size_t start, std::size_t stop, const Clock& clock) {
    for (int i = start; i < stop; i++) {
        float percent      = particles.age[i] / particles.lifetime[i];
        particles.color[i] = (1 - percent) * from + percent * to;
    }
}
UpdateRotateAroundOrigin::UpdateRotateAroundOrigin(float radius, float theta, float phi, float offset) : radius(radius),
                                                                                                         theta(theta),
                                                                                                         phi(phi),
                                                                                                         offset(offset) {}
void UpdateRotateAroundOrigin::update(ParticleData& particles, std::size_t start, std::size_t stop, const Clock& clock) {
    glm::quat project_rotation = glm::angleAxis(phi, glm::vec3(0, 0, 1)) * glm::angleAxis(theta, glm::vec3(1, 0, 0));
    for (std::size_t i = start; i < stop; i++) {
        float angle           = (particles.seed[i] * 2 * PI) + offset * particles.age[i];
        glm::quat rotation    = glm::angleAxis(angle, glm::vec3(0, 0, 1));
        particles.position[i] = particles.origin[i] + project_rotation * rotation * glm::vec3(radius, 0, 0);
    }
}
