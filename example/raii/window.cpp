#include "window.hpp"

#include <iostream>
#include <stdexcept>

Glfw::Glfw() {
    glfwSetErrorCallback([](int, const char* message) {
        std::cerr << "GLFW: " << message << '\n';
    });
    if (!glfwInit()) throw std::runtime_error("Could not initialise GLFW");
}

Glfw::~Glfw() {
    glfwTerminate();
}

Window::Window(int width, int height, const char* title) {
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    handle_ = glfwCreateWindow(width, height, title, nullptr, nullptr);
    if (!handle_) throw std::runtime_error("Could not create an OpenGL 3.3 window");

    glfwMakeContextCurrent(handle_);
    glfwSwapInterval(1);
    glfwGetFramebufferSize(handle_, &width, &height);
    glViewport(0, 0, width, height);
    glfwSetFramebufferSizeCallback(handle_, [](GLFWwindow*, int w, int h) {
        glViewport(0, 0, w, h);
    });
}

Window::~Window() {
    glfwDestroyWindow(handle_);
}

bool Window::shouldClose() const {
    return glfwWindowShouldClose(handle_);
}

bool Window::keyDown(int key) const {
    return glfwGetKey(handle_, key) == GLFW_PRESS;
}

void Window::swapBuffers() const {
    glfwSwapBuffers(handle_);
}
