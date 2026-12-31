#ifndef DEMO_HPP
#define DEMO_HPP

#include "particle.hpp"
#include "scene.hpp"
#include <deque>
#include <random>

void load_demo_scene(Scene& scene);

struct Demo {
    virtual void load(Scene& scene) = 0;
    virtual void update(Scene& scene, const Clock& clock) = 0;
    virtual ~Demo() = default;
};

struct BunnyDemo: Demo {
    void load(Scene& scene);
    void update(Scene& scene, const Clock& clock);
};

struct BouncingSphereDemo: Demo {
    std::mt19937 rng;
    int nsphere;
    int bps;
    double last_ball;
    glm::vec3 g;
    float radius;
    float lifetime;
    std::deque<std::pair<double, int>> alive;

    void load(Scene& scene);
    void update(Scene& scene, const Clock& clock);
};

struct CauldronDemo: Demo {
    ParticleEmitter smoke_emitter;
    ParticleEmitter bubble_emitter;


    void load(Scene& scene);
    void update(Scene& scene, const Clock& clock);
};

struct InstanceDemo: Demo {
    void load(Scene& scene);
    void update(Scene& scene, const Clock& clock);
};

#endif
