#pragma once

#include <GLFW/glfw3.h>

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
    void swapBuffers() const;

private:
    GLFWwindow* handle_;
};
