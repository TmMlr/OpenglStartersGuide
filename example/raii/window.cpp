#include "window.hpp"

#include <iostream>
#include <stdexcept>
#include <utility>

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
    // tag::window-viewport[]
    glfwGetFramebufferSize(handle_, &width, &height);
    glViewport(0, 0, width, height);
    // end::window-viewport[]
    glfwSetFramebufferSizeCallback(handle_, [](GLFWwindow*, int w, int h) {
        glViewport(0, 0, w, h);
    });
    glfwSetWindowUserPointer(handle_, this);
    glfwSetScrollCallback(handle_, [](GLFWwindow* handle, double, double y) {
        auto* window = static_cast<Window*>(glfwGetWindowUserPointer(handle));
        window->scroll_ += static_cast<float>(y);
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

float Window::aspectRatio() const {
    int width, height;
    glfwGetFramebufferSize(handle_, &width, &height);
    if (width == 0 || height == 0) return 1.0f; // Minimised window
    return static_cast<float>(width) / height;
}

glm::vec2 Window::mouseDrag() {
    if (glfwGetMouseButton(handle_, GLFW_MOUSE_BUTTON_LEFT) != GLFW_PRESS) {
        dragging_ = false;
        return glm::vec2(0.0f);
    }

    glm::dvec2 cursor;
    glfwGetCursorPos(handle_, &cursor.x, &cursor.y);
    // The first sample of a new drag establishes its starting point.
    // tag::camera-drag[]
    if (!dragging_) lastCursor_ = cursor;
    dragging_ = true;
    const glm::dvec2 delta = cursor - lastCursor_;
    lastCursor_ = cursor;
    return glm::vec2(delta);
    // end::camera-drag[]
}

float Window::takeScroll() {
    return std::exchange(scroll_, 0.0f);
}

void Window::swapBuffers() const {
    glfwSwapBuffers(handle_);
}
