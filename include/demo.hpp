#ifndef DEMO_HPP
#define DEMO_HPP

#include "scene.hpp"
#include <random>

void load_demo_scene(Scene& scene);

struct FreeFallSphereDemo {
    std::mt19937 rng;
    int nsphere;
    void load(Scene& scene);
    void update(Scene& scene, const Clock& clock);
};

#endif
