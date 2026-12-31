#include "spaces.hpp"
#include "camera.hpp"
#include "mesh.hpp"
#include "shader_program.hpp"
#include "shaders.hpp"
#include "window.hpp"

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <algorithm>

namespace {
glm::mat4 projectionFor(float aspect, bool orthographic) {
    // Match the perspective view at a distance of two units.
    // tag::projection[]
    if (orthographic) {
        const float halfWidth = 2.0f * aspect;
        return glm::ortho(-halfWidth, halfWidth, -2.0f, 2.0f, 1.0f, 5.0f);
    }
    return glm::perspective(glm::radians(90.0f), aspect, 1.0f, 5.0f);
    // end::projection[]
}

void updateCamera(Camera& camera, Window& window, float seconds) {
    const glm::vec2 drag = window.mouseDrag();
    const float scroll = window.takeScroll();
    if (window.keyDown(GLFW_KEY_R)) {
        camera = Camera{};
        return;
    }

    camera.turn(drag);
    camera.zoom(scroll);
    // tag::camera-keys[]
    const float ahead = window.keyDown(GLFW_KEY_W) - window.keyDown(GLFW_KEY_S);
    const float sideways = window.keyDown(GLFW_KEY_D) - window.keyDown(GLFW_KEY_A);
    camera.move(ahead, sideways, seconds);
    // end::camera-keys[]
}
} // namespace

void runSpaces(Window& window, const Mesh& triangle, bool movable) {
    ShaderProgram program(shaders::spacesVertex, shaders::fragment);
    program.use();
    const GLint modelLocation = program.uniformLocation("model");
    const GLint viewLocation = program.uniformLocation("view");
    const GLint projectionLocation = program.uniformLocation("projection");
    const GLint brightnessLocation = program.uniformLocation("brightness");

    Camera camera;
    if (!movable) {
        // tag::view[]
        const glm::vec3 eye(0.0f, 0.0f, 2.0f);
        const glm::mat4 view = glm::translate(glm::mat4(1.0f), -eye);
        glUniformMatrix4fv(viewLocation, 1, GL_FALSE, glm::value_ptr(view));
        // end::view[]
    }

    // tag::draw-triangle[]
    auto drawTriangle = [&](const glm::vec3& offset) {
        const glm::mat4 model = glm::translate(glm::mat4(1.0f), offset);
        glUniformMatrix4fv(modelLocation, 1, GL_FALSE, glm::value_ptr(model));
        triangle.draw();
    };
    // end::draw-triangle[]

    // tag::depth-test[]
    glEnable(GL_DEPTH_TEST);
    // end::depth-test[]
    double previous = glfwGetTime();
    while (!window.shouldClose()) {
        glfwPollEvents();
        if (window.keyDown(GLFW_KEY_ESCAPE)) break;
        glPolygonMode(GL_FRONT_AND_BACK, window.keyDown(GLFW_KEY_SPACE) ? GL_LINE : GL_FILL);
        glUniform1f(brightnessLocation, window.keyDown(GLFW_KEY_B) ? 0.5f : 1.0f);

        if (movable) {
            // tag::camera-time[]
            const double now = glfwGetTime();
            const float seconds = static_cast<float>(std::min(now - previous, 0.1));
            previous = now;
            updateCamera(camera, window, seconds);
            // end::camera-time[]

            // tag::camera-upload[]
            const auto view = camera.view();
            const auto projection = camera.projection(window.aspectRatio());
            glUniformMatrix4fv(viewLocation, 1, GL_FALSE, glm::value_ptr(view));
            glUniformMatrix4fv(projectionLocation, 1, GL_FALSE,
                               glm::value_ptr(projection));
            // end::camera-upload[]
        } else {
            // tag::set-projection[]
            const auto projection = projectionFor(window.aspectRatio(),
                                                  window.keyDown(GLFW_KEY_O));
            glUniformMatrix4fv(projectionLocation, 1, GL_FALSE,
                               glm::value_ptr(projection));
            // end::set-projection[]
        }

        // tag::near-offset[]
        glm::vec3 nearOffset(-1.0f, 0.25f, 0.0f);
        // end::near-offset[]
        if (!movable) {
            // tag::move-near[]
            if (window.keyDown(GLFW_KEY_C)) nearOffset.x = -2.5f;
            if (window.keyDown(GLFW_KEY_X)) nearOffset.x = 0.0f;
            // end::move-near[]
        }

        // tag::draw-spaces[]
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
        drawTriangle(nearOffset);
        drawTriangle({1.0f, 0.25f, -2.0f});
        // end::draw-spaces[]
        window.swapBuffers();
    }
}
