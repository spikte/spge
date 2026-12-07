#include "../include/camera.hpp"

// Camera
Camera::Camera(int width, int height) {
    fov            = glm::radians(45.0f);
    aspect         = (float) width / (float) height;
    near           = 0.1f;
    far            = 100.0f;
    target         = glm::vec3(0);
    rotation       = glm::quat(1, 0, 0, 0);
    distance       = 3.0f;
    rotating       = false;
    last_mouse_pos = glm::vec2(0);
}
// Need to go back to this, it works but it's shady in my head
// But I find camera positioning borring
void Camera::rotate(float yaw_delta, float pitch_delta) {
    glm::vec3 forward   = rotation * glm::vec3(0, 0, -1);
    float current_pitch = std::asin(glm::clamp(forward.y, -1.0f, 1.0f));
    float limit         = glm::radians(89.0f);
    pitch_delta         = glm::clamp(current_pitch + pitch_delta, -limit, limit) - current_pitch;

    glm::quat yaw_quat   = glm::angleAxis(yaw_delta, glm::vec3(0, 1, 0));
    glm::quat pitch_quat = glm::angleAxis(pitch_delta, glm::vec3(1, 0, 0));

    rotation = glm::normalize(yaw_quat * rotation * pitch_quat);
}
void Camera::zoom(float delta) {
    const float speed = 0.1f;
    distance *= std::pow(1.0f - speed, delta);
    distance = glm::clamp(distance, 0.1f, 90.0f);
}
glm::vec3 Camera::get_position() const {
    return target + rotation * glm::vec3(0, 0, distance);
}
glm::mat4 Camera::get_view() const {
    glm::vec3 pos;
    glm::vec3 up;

    pos = get_position();
    up  = rotation * glm::vec3(0, 1, 0);

    return lookAt(pos, target, up);
}
glm::mat4 Camera::get_projection() const {
    return glm::perspective(fov, aspect, near, far);
}
