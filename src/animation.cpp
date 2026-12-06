#include "../include/animation.hpp"

Animation::Animation(bool world) : world(world) {}
TranslationAnim::TranslationAnim(float speed, glm::vec3 direction, bool world) : speed(speed), direction(direction), Animation(world) {}
void TranslationAnim::apply(Transform& transform, float t) {
    if (world)
        transform.translate(t * speed * direction);
    else
        transform.translate_local(t * speed * direction);
}
RotationAnim::RotationAnim(float speed, glm::vec3 axis, bool world) : speed(speed), axis(axis), Animation(world) {}
void RotationAnim::apply(Transform& transform, float t) {
    if (world)
        transform.rotate(t * speed, axis);
    else
        transform.rotate_local(t * speed, axis);
}

SequenceAnim::SequenceAnim(): Animation(), current_animation(0), current_animation_time(0) {};
void SequenceAnim::add_animation(std::unique_ptr<Animation> animation, float time) {
    animations.push_back(std::move(animation));
    time_per_animation.push_back(time);
}
void SequenceAnim::apply(Transform& transform, float t) {
    if(current_animation >= animations.size())
        return;
    animations[current_animation]->apply(transform, t);
    current_animation_time += t;
    if(current_animation_time >= time_per_animation[current_animation]) {
        current_animation++;
        if(current_animation >= animations.size())
            current_animation = 0;
        current_animation_time = 0;
    }
}
