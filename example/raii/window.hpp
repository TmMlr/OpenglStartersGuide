#pragma once

#include <GLFW/glfw3.h>
#include <glm/vec2.hpp>

// GLFW must outlive every window created by the application.
class Glfw {
public:
    Glfw();
    ~Glfw();
    Glfw(const Glfw&) = delete;
    Glfw& operator=(const Glfw&) = delete;
};

class Window {
public:
    Window(int width, int height, const char* title);
    ~Window();
    Window(const Window&) = delete;
    Window& operator=(const Window&) = delete;

    bool shouldClose() const;
    bool keyDown(int key) const;
    float aspectRatio() const;
    glm::vec2 mouseDrag();
    float takeScroll();
    void swapBuffers() const;

private:
    GLFWwindow* handle_;
    glm::dvec2 lastCursor_{0.0};
    bool dragging_ = false;
    float scroll_ = 0.0f;
};
