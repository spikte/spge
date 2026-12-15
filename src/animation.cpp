#include "../include/animation.hpp"
#include "../include/object.hpp"

AnimState::AnimState() : color(1.0), specular_strength(1.0) {}

Animation::Animation(double t) : start_t(t) {}

TranslationAnim::TranslationAnim(float speed, glm::vec3 direction, double t, bool world) : speed(speed), direction(direction), world(world), Animation(t) {}
void TranslationAnim::apply(AnimState& state, double t) {
    if (t < start_t)
        return;
    state.transform.translate((float) (t * speed) * direction);
}

RotationAnim::RotationAnim(float speed, glm::vec3 axis, double t, bool world) : speed(speed), axis(axis), world(world), Animation(t) {}
void RotationAnim::apply(AnimState& state, double t) {
    if (t < start_t)
        return;
    state.transform.rotate(t * speed, axis);
}

SequenceAnim::SequenceAnim(double t) : Animation(t) {};
void SequenceAnim::add_animation(std::unique_ptr<Animation> animation, double time) {
    animations.push_back(std::move(animation));
    time_per_animation.push_back(time);
}
void SequenceAnim::apply(AnimState& state, double t) {
    if (t < start_t)
        return;
    double total_animation_time = 0.0;
    for (int i = 0; i < animations.size(); i++)
        total_animation_time += time_per_animation[i];

    t = std::fmod(t - start_t, total_animation_time);
    for (int i = 0; i < animations.size(); i++) {
        double t_animation = time_per_animation[i];
        if (t_animation < t) {
            animations[i]->apply(state, t_animation);
            t -= t_animation;
        } else {
            animations[i]->apply(state, t);
            break;
        }
    }
}

GravityAnim::GravityAnim(double t, glm::vec3 v0, glm::vec3 p0, glm::vec3 g) : g(g), v0(v0), p0(p0) {
    start_t = t;
}
void GravityAnim::apply(AnimState& state, double t) {
    float tf                 = (float) (t - start_t);
    state.transform.position = 0.5f * g * tf * tf + v0 * (float) tf + p0;
}

ImpactAnim::ImpactAnim(double t, float duration) : Animation(t), duration(duration) {
}
void ImpactAnim::apply(AnimState& state, double t) {
    if (t < start_t || t > start_t + duration) {
        state.transform.scale = glm::vec3(0.0);
        return;
    }
    double u              = (t - start_t) / duration;
    state.transform.scale = glm::vec3(1.0f);
    state.color.a         = 1.0 - u;
}
