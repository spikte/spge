#ifndef PARTICLE_HPP
#define PARTICLE_HPP

#include "instance.hpp"
#include "time.hpp"
#include <random>

/* ParticleData */
struct ParticleData {
    std::vector<glm::vec3> position;
    std::vector<glm::vec3> origin;
    std::vector<glm::vec3> scale;
    std::vector<glm::quat> rotation;
    std::vector<glm::vec3> velocity;
    std::vector<glm::vec3> acceleration;
    std::vector<glm::vec4> color;
    std::vector<float> age;
    std::vector<float> lifetime;
    std::vector<float> seed;
    size_t alive;

    ParticleData();
    void resize(int n);
    void kill(int i);
};

/* Module pure class */
struct InitParticle {
    virtual void init(ParticleData& particles, std::size_t start, std::size_t stop, std::mt19937& rng) = 0;
    virtual ~InitParticle()                                                                            = default;
};
struct UpdateParticle {
    virtual void update(ParticleData& p, std::size_t start, std::size_t stop, const Clock& clock) = 0;
    virtual ~UpdateParticle()                                                                     = default;
};

/* Emitter */
struct ParticleEmitter {
    Instance* instance;
    ParticleData particles;
    std::vector<std::unique_ptr<InitParticle>> init_modules;
    std::vector<std::unique_ptr<UpdateParticle>> update_modules;
    float rate; // per second
    float spawn_accumulator;
    std::mt19937 rng;

    ParticleEmitter();
    void spawn(int n);
    void update(const Clock& clock);
};

/* Modules */
/* Init */
struct InitCustom : InitParticle {
    std::function<void(ParticleData&, std::size_t, std::size_t, std::mt19937&)> init_func;
    InitCustom(std::function<void(ParticleData&, std::size_t, std::size_t, std::mt19937&)> init_func);
    virtual void init(ParticleData& particles, std::size_t start, std::size_t stop, std::mt19937& rng);
};
struct InitLifetime : InitParticle {
    float min_lifetime;
    float max_lifetime;
    InitLifetime(float min_lifetime, float max_lifetime);
    virtual void init(ParticleData& particles, std::size_t start, std::size_t stop, std::mt19937& rng);
};
struct InitPositionCircle : InitParticle {
    glm::vec3 center;
    float radius;
    float theta;
    float phi;
    float angle_offset;
    bool random;
    int last_angle;
    bool surface;

    InitPositionCircle(glm::vec3 center, float radius, float theta, float phi, float angle_offset, bool random = true, bool surface = false);
    virtual void init(ParticleData& particles, std::size_t start, std::size_t stop, std::mt19937& rng);
};
struct InitVelocity : InitParticle {
    glm::vec3 min_velocity;
    glm::vec3 max_velocity;
    InitVelocity(glm::vec3 min_velocity, glm::vec3 max_velocity);
    virtual void init(ParticleData& particles, std::size_t start, std::size_t stop, std::mt19937& rng);
};
struct InitAcceleration : InitParticle {
    glm::vec3 min_acceleration;
    glm::vec3 max_acceleration;
    InitAcceleration(glm::vec3 min_acceleration, glm::vec3 max_acceleration);
    virtual void init(ParticleData& particles, std::size_t start, std::size_t stop, std::mt19937& rng);
};
struct InitVelocityCircle : InitParticle {
    glm::vec3 center;
    glm::vec3 center_offset;
    float min_speed, max_speed;

    InitVelocityCircle(glm::vec3 center, float min_speed, float max_speed, glm::vec3 center_offset = glm::vec3(0.0));
    void init(ParticleData& particles, std::size_t start, std::size_t stop, std::mt19937& rng);
};
struct InitScale : InitParticle {
    float min_scale;
    float max_scale;
    InitScale(float min_scale, float max_scale);
    void init(ParticleData& particles, std::size_t start, std::size_t stop, std::mt19937& rng);
};
struct InitSeed: InitParticle {
    InitSeed();
    void init(ParticleData& particles, std::size_t start, std::size_t stop, std::mt19937& rng);
};

/* Update */
struct UpdateCustom : UpdateParticle {
    std::function<void(ParticleData&, std::size_t, std::size_t, const Clock&)> update_func;
    UpdateCustom(std::function<void(ParticleData&, std::size_t, std::size_t, const Clock&)> update_func);
    virtual void update(ParticleData& particles, std::size_t start, std::size_t stop, const Clock& clock);
};
struct UpdateGravity : UpdateParticle {
    glm::vec3 g;
    UpdateGravity(glm::vec3 g = {0, -9.8, 0});
    void update(ParticleData& p, std::size_t start, std::size_t stop, const Clock& clock);
};
struct UpdateColor : UpdateParticle {
    glm::vec4 color_offset;
    UpdateColor(glm::vec4 color_offset);
    void update(ParticleData& p, std::size_t start, std::size_t stop, const Clock& clock);
};
struct UpdateColorByLifetime : UpdateParticle {
    glm::vec4 from;
    glm::vec4 to;
    UpdateColorByLifetime(glm::vec4 from, glm::vec4 to);
    void update(ParticleData& p, std::size_t start, std::size_t stop, const Clock& clock);
};
struct UpdateRotateAroundOrigin : UpdateParticle {
    float radius;
    float theta;
    float phi;
    float offset;

    UpdateRotateAroundOrigin(float radius, float theta, float phi, float offset);
    void update(ParticleData& p, std::size_t start, std::size_t stop, const Clock& clock);
};

#endif
