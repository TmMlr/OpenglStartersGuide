#include "mesh.hpp"
#include "shader_program.hpp"
#include "shaders.hpp"
#include "window.hpp"

#include <exception>
#include <iostream>
#include <string_view>

namespace {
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
    const bool rectangle = mode == "--rectangle";
    // Reverse destruction order keeps the context alive during GPU cleanup.
    Glfw glfw;
    const char* title = rectangle ? "Indexed rectangle" : "First triangle";
    Window window(800, 600, title);
    ShaderProgram program(shaders::vertex, shaders::fragment);
    Mesh mesh = makeShape(rectangle);
    // tag::brightness-location[]
    const GLint location = program.uniformLocation("brightness");
    // end::brightness-location[]

    glClearColor(0.055f, 0.09f, 0.16f, 1.0f);
    while (!window.shouldClose()) {
        glfwPollEvents();
        if (window.keyDown(GLFW_KEY_ESCAPE)) break;
        glPolygonMode(GL_FRONT_AND_BACK, window.keyDown(GLFW_KEY_SPACE) ? GL_LINE : GL_FILL);

        glClear(GL_COLOR_BUFFER_BIT);
        // tag::brightness-use[]
        program.use();
        // end::brightness-use[]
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
    if (argc > 1 && (argc != 2 || mode != "--rectangle")) {
        std::cerr << "Usage: triangle-raii [--rectangle]\n";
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
