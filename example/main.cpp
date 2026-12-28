// On Linux the system OpenGL library exports the core functions we use.
#define GL_GLEXT_PROTOTYPES
#include <GLFW/glfw3.h>

#include <iostream>
#include <string_view>

constexpr char vertexSource[] = R"(
// tag::vertex[]
#version 330 core
layout(location = 0) in vec2 position;
layout(location = 1) in vec3 colour;
out vec3 tint;

void main() {
    gl_Position = vec4(position, 0.0, 1.0);
    tint = colour;
}
// end::vertex[]
)";

constexpr char fragmentSource[] = R"(
// tag::fragment[]
#version 330 core
in vec3 tint;
out vec4 pixel;

void main() {
    pixel = vec4(tint, 1.0);
}
// end::fragment[]
)";

GLuint compile(GLenum stage, const char* source) {
    GLuint shader = glCreateShader(stage);
    glShaderSource(shader, 1, &source, nullptr);
    glCompileShader(shader);

    GLint ok;
    glGetShaderiv(shader, GL_COMPILE_STATUS, &ok);
    if (!ok) {
        char log[2048];
        glGetShaderInfoLog(shader, sizeof(log), nullptr, log);
        std::cerr << (stage == GL_VERTEX_SHADER ? "Vertex" : "Fragment")
                  << " shader compilation failed:\n" << log << '\n';
        glDeleteShader(shader);
        return 0;
    }
    return shader;
}

GLuint makeProgram() {
    GLuint vertex = compile(GL_VERTEX_SHADER, vertexSource);
    GLuint fragment = compile(GL_FRAGMENT_SHADER, fragmentSource);
    if (!vertex || !fragment) {
        glDeleteShader(vertex);
        glDeleteShader(fragment);
        return 0;
    }

    // tag::link[]
    GLuint program = glCreateProgram();
    glAttachShader(program, vertex);
    glAttachShader(program, fragment);
    glLinkProgram(program);
    // end::link[]
    glDeleteShader(vertex);
    glDeleteShader(fragment);

    GLint ok;
    glGetProgramiv(program, GL_LINK_STATUS, &ok);
    if (!ok) {
        char log[2048];
        glGetProgramInfoLog(program, sizeof(log), nullptr, log);
        std::cerr << "Program link failed:\n" << log << '\n';
        glDeleteProgram(program);
        return 0;
    }
    return program;
}

void resize(GLFWwindow*, int width, int height) {
    glViewport(0, 0, width, height);
}

int main(int argc, char** argv) {
    const bool rectangle = argc == 2 && std::string_view(argv[1]) == "--rectangle";
    if (argc > 1 && !rectangle) {
        std::cerr << "Usage: triangle [--rectangle]\n";
        return 1;
    }

    glfwSetErrorCallback([](int, const char* message) {
        std::cerr << "GLFW: " << message << '\n';
    });
    if (!glfwInit()) return 1;

    // tag::window[]
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    GLFWwindow* window = glfwCreateWindow(
        800, 600, rectangle ? "Indexed rectangle" : "First triangle", nullptr, nullptr);
    if (!window) {
        glfwTerminate();
        return 1;
    }
    glfwMakeContextCurrent(window);
    // end::window[]
    glfwSwapInterval(1);

    // tag::viewport[]
    int width, height;
    glfwGetFramebufferSize(window, &width, &height);
    glViewport(0, 0, width, height);
    glfwSetFramebufferSizeCallback(window, resize);
    // end::viewport[]

    GLuint program = makeProgram();
    if (!program) {
        glfwTerminate();
        return 1;
    }

    // tag::vertices[]
    const float vertices[] = {
        //   x       y       red   green   blue
        -0.75f, -0.60f,    1.00f, 0.22f, 0.30f,
         0.75f, -0.60f,    0.10f, 0.75f, 1.00f,
         0.00f,  0.75f,    1.00f, 0.85f, 0.15f
    };
    // end::vertices[]

    // tag::upload[]
    GLuint vao, vbo;
    glGenVertexArrays(1, &vao);
    glBindVertexArray(vao);
    glGenBuffers(1, &vbo);
    glBindBuffer(GL_ARRAY_BUFFER, vbo);
    // end::upload[]

    // tag::index-id[]
    GLuint ebo = 0;
    // end::index-id[]
    if (rectangle) {
        // Bottom left, bottom right, top right, top left.
        const float corners[] = {
            -0.75f, -0.60f,    1.00f, 0.22f, 0.30f,
             0.75f, -0.60f,    0.10f, 0.75f, 1.00f,
             0.75f,  0.60f,    1.00f, 0.85f, 0.15f,
            -0.75f,  0.60f,    0.20f, 0.90f, 0.55f
        };
        glBufferData(GL_ARRAY_BUFFER, sizeof(corners), corners, GL_STATIC_DRAW);

        // tag::indices[]
        const GLuint indices[] = {0, 1, 2, 0, 2, 3};
        glGenBuffers(1, &ebo);
        glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, ebo);
        glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(indices),
                     indices, GL_STATIC_DRAW);
        // end::indices[]
    } else {
        // tag::triangle-upload[]
        glBufferData(GL_ARRAY_BUFFER, sizeof(vertices),
                     vertices, GL_STATIC_DRAW);
        // end::triangle-upload[]
    }

    // tag::layout[]
    const GLsizei stride = 5 * sizeof(float);
    glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, stride, nullptr);
    glEnableVertexAttribArray(0);

    const auto offset = reinterpret_cast<void*>(2 * sizeof(float));
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, stride, offset);
    glEnableVertexAttribArray(1);
    // end::layout[]

    // tag::loop[]
    glClearColor(0.055f, 0.09f, 0.16f, 1.0f);
    while (!glfwWindowShouldClose(window)) {
        glfwPollEvents();
        if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
            glfwSetWindowShouldClose(window, GLFW_TRUE);

        bool edges = glfwGetKey(window, GLFW_KEY_SPACE) == GLFW_PRESS;
        glPolygonMode(GL_FRONT_AND_BACK, edges ? GL_LINE : GL_FILL); //https://docs.gl/gl3/glPolygonMode

        // tag::draw[]
        glClear(GL_COLOR_BUFFER_BIT);
        glUseProgram(program);
        glBindVertexArray(vao);
        if (rectangle) {
            glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, nullptr);
        } else {
            glDrawArrays(GL_TRIANGLES, 0, 3);
        }
        glfwSwapBuffers(window);
        // end::draw[]
    }
    // end::loop[]

    glDeleteVertexArrays(1, &vao);
    glDeleteBuffers(1, &ebo);
    glDeleteBuffers(1, &vbo);
    glDeleteProgram(program);
    glfwDestroyWindow(window);
    glfwTerminate();
    return 0;
}
