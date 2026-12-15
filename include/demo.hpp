#ifndef DEMO_HPP
#define DEMO_HPP

#include "particle.hpp"
#include "scene.hpp"
#include <deque>
#include <random>

void load_demo_scene(Scene& scene);

struct BouncingSphereDemo {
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

struct CauldronDemo {
    ParticleEmitter smoke_emitter;
    ParticleEmitter bubble_emitter;


    void load(Scene& scene);
    void update(Scene& scene, const Clock& clock);
};

struct InstanceDemo {
    void load(Scene& scene);
    void update(Scene& scene, const Clock& clock);
};

#endif
