#pragma once

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>

struct Transform {
    glm::vec3 offset{0.0f};
    float degrees = 0.0f;
    float factor = 1.0f;

    // tag::transform-matrix[]
    glm::mat4 matrix() const {
        const glm::mat4 identity(1.0f);
        const glm::vec3 zAxis(0.0f, 0.0f, 1.0f);
        const auto move = glm::translate(identity, offset);
        const auto turn = glm::rotate(identity, glm::radians(degrees), zAxis);
        const auto scale = glm::scale(identity, glm::vec3(factor));
        return move * turn * scale;
    }
    // end::transform-matrix[]
};
