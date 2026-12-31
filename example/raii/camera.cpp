#include "camera.hpp"

#include <glm/gtc/matrix_transform.hpp>
#include <algorithm>
#include <cmath>

namespace {
constexpr glm::vec3 worldUp(0.0f, 1.0f, 0.0f);
}

// tag::camera-view[]
glm::mat4 Camera::view() const {
    const glm::vec3 target = position + forward();
    return glm::lookAt(position, target, worldUp);
}
// end::camera-view[]

// tag::camera-forward[]
glm::vec3 Camera::forward() const {
    const float y = glm::radians(yaw);
    const float p = glm::radians(pitch);
    return {std::sin(y) * std::cos(p),
            std::sin(p),
           -std::cos(y) * std::cos(p)};
}
// end::camera-forward[]

// tag::camera-turn[]
void Camera::turn(glm::vec2 drag) {
    const float sensitivity = 0.2f;
    yaw += drag.x * sensitivity;
    pitch -= drag.y * sensitivity;
    pitch = std::clamp(pitch, -89.0f, 89.0f);
}
// end::camera-turn[]

// tag::camera-move[]
void Camera::move(float ahead, float sideways, float seconds) {
    const glm::vec3 front = forward();
    const glm::vec3 right = glm::normalize(glm::cross(front, worldUp));
    const glm::vec3 direction = ahead * front + sideways * right;
    if (glm::dot(direction, direction) == 0.0f) return;

    const float speed = 1.5f;
    position += glm::normalize(direction) * speed * seconds;
}
// end::camera-move[]

// tag::camera-zoom[]
void Camera::zoom(float scroll) {
    fieldOfView = std::clamp(fieldOfView - 5.0f * scroll, 30.0f, 90.0f);
}

glm::mat4 Camera::projection(float aspect) const {
    return glm::perspective(glm::radians(fieldOfView), aspect, 0.1f, 50.0f);
}
// end::camera-zoom[]
