#pragma once

#include <glm/glm.hpp>

class Camera {
public:
    glm::mat4 view() const;
    glm::mat4 projection(float aspect) const;
    void move(float ahead, float sideways, float seconds);
    void turn(glm::vec2 drag);
    void zoom(float scroll);

private:
    glm::vec3 forward() const;

    // tag::camera-start[]
    glm::vec3 position{0.0f, 0.0f, 2.0f};
    float yaw = 0.0f;
    float pitch = 0.0f;
    float fieldOfView = 90.0f;
    // end::camera-start[]
};
