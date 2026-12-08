#include "../include/animation.hpp"
#include "../include/object.hpp"

Animation::Animation(double t) : start_t(t) {}

TranslationAnim::TranslationAnim(float speed, glm::vec3 direction, double t, bool world) : speed(speed), direction(direction), world(world), Animation(t) {}
void TranslationAnim::apply(Object& object, double t) {
    if(t < start_t)
        return;
    if (world)
        object.transform.translate((float)(t * speed) * direction);
    else
        object.transform.translate_local((float)(t * speed)* direction);
}

RotationAnim::RotationAnim(float speed, glm::vec3 axis, double t, bool world) : speed(speed), axis(axis), world(world), Animation(t) {}
void RotationAnim::apply(Object& object, double t) {
    if(t < start_t)
        return;
    if (world)
        object.transform.rotate(t * speed, axis);
    else
        object.transform.rotate_local(t * speed, axis);
}

SequenceAnim::SequenceAnim(double t) : Animation(t) {};
void SequenceAnim::add_animation(std::unique_ptr<Animation> animation, double time) {
    animations.push_back(std::move(animation));
    time_per_animation.push_back(time);
}
void SequenceAnim::apply(Object& object, double t) {
    if(t < start_t)
        return;
    double total_animation_time = 0.0;
    for (int i = 0; i < animations.size(); i++)
        total_animation_time += time_per_animation[i];

    t = std::fmod(t - start_t, total_animation_time);
    for (int i = 0; i < animations.size(); i++) {
        double t_animation = time_per_animation[i];
        if (t_animation < t) {
            animations[i]->apply(object, t_animation);
            t -= t_animation;
        } else {
            animations[i]->apply(object, t);
            break;
        }
    }
}

GravityAnim::GravityAnim(double t, glm::vec3 v0, glm::vec3 p0, glm::vec3 g): g(g), v0(v0), p0(p0) {
    start_t = t;
}
void GravityAnim::apply(Object& object, double t) {
    float tf = (float)(t - start_t);
    object.transform.position = 0.5f * g * tf * tf + v0 * (float)tf + p0;
}

ImpactAnim::ImpactAnim(double t, float duration): Animation(t), duration(duration) {
}
void ImpactAnim::apply(Object& object, double t) {
    if(t < start_t || t > start_t + duration) {
        object.transform.scale = glm::vec3(0.0);
        return;
    }
    double u = (t - start_t) / duration;
    object.transform.scale = glm::vec3(1.0f);
    object.tint.a = 1.0 - u;
}
