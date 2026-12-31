#include "mesh.hpp"
#include "shader_program.hpp"
#include "shaders.hpp"
#include "spaces.hpp"
#include "texture.hpp"
#include "transform.hpp"
#include "window.hpp"

#include <glm/gtc/type_ptr.hpp>

#include <exception>
#include <iostream>
#include <optional>
#include <string_view>

namespace {
// tag::checker-pixels[]
constexpr GLubyte pixels[] = {
    255, 255, 255, 255,     80,  80,  80, 255,  // bottom row
     80,  80,  80, 255,    255, 255, 255, 255   // top row
};
// end::checker-pixels[]

Mesh makeShape(bool rectangle) {
    const Vertex bottomLeft  = {{-0.75f, -0.60f, 0.0f}, {1.00f, 0.22f, 0.30f}, {0, 0}};
    const Vertex bottomRight = {{ 0.75f, -0.60f, 0.0f}, {0.10f, 0.75f, 1.00f}, {1, 0}};

    if (rectangle) {
        const Vertex topRight = {{ 0.75f, 0.60f, 0.0f}, {1.00f, 0.85f, 0.15f}, {1, 1}};
        const Vertex topLeft  = {{-0.75f, 0.60f, 0.0f}, {0.20f, 0.90f, 0.55f}, {0, 1}};
        return Mesh({bottomLeft, bottomRight, topRight, topLeft}, {0, 1, 2, 0, 2, 3});
    }

    const Vertex top = {{0.00f, 0.75f, 0.0f}, {1.00f, 0.85f, 0.15f}, {0.5f, 1}};
    return Mesh({bottomLeft, bottomRight, top});
}

void run(std::string_view mode) {
    const bool textured = mode == "--texture";
    const bool rectangle = textured || mode == "--rectangle";
    // Reverse destruction order keeps the context alive during GPU cleanup.
    Glfw glfw;
    const char* title = rectangle ? "Indexed rectangle" : "First triangle";
    if (textured) title = "Textured rectangle";
    if (mode == "--spaces") title = "Coordinate spaces";
    if (mode == "--camera") title = "Camera | WASD move, drag to look, scroll to zoom, R reset";
    Window window(800, 600, title);
    Mesh mesh = makeShape(rectangle);
    glClearColor(0.055f, 0.09f, 0.16f, 1.0f);
    if (mode == "--spaces" || mode == "--camera") {
        runSpaces(window, mesh, mode == "--camera");
        return;
    }

    ShaderProgram program(shaders::vertex, textured ? shaders::texturedFragment
                                                    : shaders::fragment);
    // tag::brightness-location[]
    const GLint location = program.uniformLocation("brightness");
    // end::brightness-location[]
    const GLint transformLocation = program.uniformLocation("transform");

    std::optional<Texture2D> texture;
    if (textured) {
        texture.emplace(2, 2, pixels);
        // tag::sampler[]
        program.use();
        texture->bind(0);
        glUniform1i(program.uniformLocation("checker"), 0);
        // end::sampler[]
    }

    while (!window.shouldClose()) {
        glfwPollEvents();
        if (window.keyDown(GLFW_KEY_ESCAPE)) break;
        glPolygonMode(GL_FRONT_AND_BACK, window.keyDown(GLFW_KEY_SPACE) ? GL_LINE : GL_FILL);

        glClear(GL_COLOR_BUFFER_BIT);
        if (texture) texture->setLinearFiltering(window.keyDown(GLFW_KEY_F));

        Transform shape;
        if (window.keyDown(GLFW_KEY_S)) shape.factor = 0.5f;
        if (window.keyDown(GLFW_KEY_R)) shape.degrees = 90.0f;
        if (window.keyDown(GLFW_KEY_T)) shape.offset.x = 0.25f;

        // tag::transform-update[]
        // tag::brightness-use[]
        program.use();
        // end::brightness-use[]
        const glm::mat4 matrix = shape.matrix();
        glUniformMatrix4fv(transformLocation, 1, GL_FALSE, glm::value_ptr(matrix));
        // end::transform-update[]
        // tag::brightness-update[]
        const float brightness = window.keyDown(GLFW_KEY_B) ? 0.5f : 1.0f;
        glUniform1f(location, brightness);
        mesh.draw();
        // end::brightness-update[]
        window.swapBuffers();
    }
}
} // namespace

int main(int argc, char** argv) {
    const std::string_view mode = argc > 1 ? argv[1] : "";
    const bool known = mode == "--rectangle" || mode == "--texture" ||
                       mode == "--spaces" || mode == "--camera";
    if (argc > 1 && (argc != 2 || !known)) {
        std::cerr << "Usage: triangle-raii [--rectangle | --texture | --spaces | --camera]\n";
        return 1;
    }

    try {
        run(mode);
    } catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
        return 1;
    }
    return 0;
}
