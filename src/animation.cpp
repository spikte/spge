#include "../include/animation.hpp"

Animation::Animation(bool world) : world(world) {}

TranslationAnim::TranslationAnim(float speed, glm::vec3 direction, bool world) : speed(speed), direction(direction), Animation(world) {}
void TranslationAnim::apply(Transform& transform, double t) {
    if (world)
        transform.translate((float)(t * speed) * direction);
    else
        transform.translate_local((float)(t * speed)* direction);
}

RotationAnim::RotationAnim(float speed, glm::vec3 axis, bool world) : speed(speed), axis(axis), Animation(world) {}
void RotationAnim::apply(Transform& transform, double t) {
    if (world)
        transform.rotate(t * speed, axis);
    else
        transform.rotate_local(t * speed, axis);
}

SequenceAnim::SequenceAnim() : Animation() {};
void SequenceAnim::add_animation(std::unique_ptr<Animation> animation, double time) {
    animations.push_back(std::move(animation));
    time_per_animation.push_back(time);
}
void SequenceAnim::apply(Transform& transform, double t) {
    double total_animation_time = 0.0;
    for (int i = 0; i < animations.size(); i++)
        total_animation_time += time_per_animation[i];

    t = std::fmod(t, total_animation_time);
    for (int i = 0; i < animations.size(); i++) {
        double t_animation = time_per_animation[i];
        if (t_animation < t) {
            animations[i]->apply(transform, t_animation);
            t -= t_animation;
        } else {
            animations[i]->apply(transform, t);
            break;
        }
    }
}

GravityAnim::GravityAnim(double t, glm::vec3 v0, glm::vec3 p0, glm::vec3 g): g(g), v0(v0), p0(p0) {
    start_t = t;
}
void GravityAnim::apply(Transform& transform, double t) {
    float tf = (float)(t - start_t);
    transform.position = 0.5f * g * tf * tf + v0 * (float)tf + p0;
}
