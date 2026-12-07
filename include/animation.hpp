#ifndef ANIMATION_HPP
#define ANIMATION_HPP

#include "transform.hpp"
#include <glm/gtc/matrix_transform.hpp>
#include <glm/mat4x4.hpp>
#include <memory>

struct Animation {
    bool world;
    Animation(bool world = false);
    virtual void apply(Transform& transform, double t) = 0;
};
struct TranslationAnim : Animation {
    float speed;
    glm::vec3 direction;

    TranslationAnim(float speed, glm::vec3 direction, bool world = false);
    virtual void apply(Transform& transform, double t);
};
struct RotationAnim : Animation {
    float speed;
    glm::vec3 axis;

    RotationAnim(float speed, glm::vec3 axis, bool world = false);
    virtual void apply(Transform& transform, double t);
};
struct SequenceAnim : Animation {
    std::vector<std::unique_ptr<Animation>> animations;
    std::vector<double> time_per_animation;

    SequenceAnim();
    void add_animation(std::unique_ptr<Animation> animation, double t);
    virtual void apply(Transform& transform, double t);
};
struct GravityAnim : Animation {
    double start_t;
    glm::vec3 g;
    glm::vec3 v0;
    glm::vec3 p0;

    GravityAnim(double t, glm::vec3 v0, glm::vec3 p0, glm::vec3 g = glm::vec3(0, -9.8, 0));
    virtual void apply(Transform& transform, double t);
};

#endif
