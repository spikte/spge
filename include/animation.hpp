#ifndef ANIMATION_HPP
#define ANIMATION_HPP

#include <glm/gtc/matrix_transform.hpp>
#include <glm/mat4x4.hpp>
#include <memory>

struct Object;
struct Animation {
    double start_t;
    Animation(double t = 0);
    virtual void apply(Object& object, double t) = 0;
};
struct TranslationAnim : Animation {
    bool world;
    float speed;
    glm::vec3 direction;

    TranslationAnim(float speed, glm::vec3 direction, double t = 0, bool world = false);
    virtual void apply(Object& object, double t);
};
struct RotationAnim : Animation {
    bool world;
    float speed;
    glm::vec3 axis;

    RotationAnim(float speed, glm::vec3 axis, double t = 0, bool world = false);
    virtual void apply(Object& object, double t);
};
struct SequenceAnim : Animation {
    std::vector<std::unique_ptr<Animation>> animations;
    std::vector<double> time_per_animation;

    SequenceAnim(double t = 0);
    void add_animation(std::unique_ptr<Animation> animation, double t);
    virtual void apply(Object& object, double t);
};
struct GravityAnim : Animation {
    double start_t;
    glm::vec3 g;
    glm::vec3 v0;
    glm::vec3 p0;

    GravityAnim(double t, glm::vec3 v0, glm::vec3 p0, glm::vec3 g = glm::vec3(0, -9.8, 0));
    virtual void apply(Object& object, double t);
};
struct ImpactAnim: Animation {
    float duration;
    ImpactAnim(double t, float duration);
    virtual void apply(Object& object, double t);
};

#endif
