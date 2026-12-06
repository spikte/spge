#ifndef ANIMATION_HPP
#define ANIMATION_HPP

#include "transform.hpp"
#include <glm/gtc/matrix_transform.hpp>
#include <glm/mat4x4.hpp>
#include <memory>


struct Animation {
    bool world;
    Animation(bool world = false);
    virtual void apply(Transform& transform, float t) = 0;
};
struct TranslationAnim : Animation {
    float speed;
    glm::vec3 direction;

    TranslationAnim(float speed, glm::vec3 direction, bool world = false);
    virtual void apply(Transform& transform, float t);
};
struct RotationAnim : Animation {
    float speed;
    glm::vec3 axis;

    RotationAnim(float speed, glm::vec3 axis, bool world = false);
    virtual void apply(Transform& transform, float t);
};
struct SequenceAnim: Animation {
    std::vector<std::unique_ptr<Animation>> animations;
    std::vector<float> time_per_animation;
    int current_animation;
    float current_animation_time;

    SequenceAnim();
    void add_animation(std::unique_ptr<Animation> animation, float time);
    virtual void apply(Transform& transform, float t);
};

#endif
