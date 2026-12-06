#ifndef CAMERA_HPP
#define CAMERA_HPP

#include <glm/gtc/quaternion.hpp>

struct Camera {
    glm::vec3 target;
    glm::quat rotation;
    float distance;

    float fov;
    float aspect;
    float near;
    float far;

    glm::vec2 last_mouse_pos;
    bool rotating;

    Camera(int width, int height);
    void rotate(float yaw_delta, float pitch_delta);
    void zoom(float delta);
    glm::vec3 get_position() const;
    glm::mat4 get_view() const;
    glm::mat4 get_projection() const;
};

#endif
