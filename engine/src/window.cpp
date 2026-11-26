#include "window.h"
#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <iostream>

bool Window::create(int width, int height, const char* title)
{
    this->width = width;
    this->height = height;

    if (!glfwInit()) return false;

    handle = glfwCreateWindow(width, height, title, nullptr, nullptr);
    if (!handle) {
        glfwTerminate();
        return false;
    }

    glfwMakeContextCurrent(handle);

    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) {
        std::cout << "Failed to initialize GLAD\n";
        return false;
    }

    // Enable vsync (prevents tearing)
    glfwSwapInterval(1);

    glfwSetWindowUserPointer(handle, this);
    //Input::InputHandler::init(handle);

    return true;
}

void Window::poll()
{
    glfwPollEvents();
    //glfwSetKeyCallback(handle, Input::InputHandler::onGLKeyCallback);
}

void Window::swap()
{
    glfwSwapBuffers(handle);
}

bool Window::shouldClose() const
{
    return glfwWindowShouldClose(handle);
}

void Window::destroy()
{
    glfwDestroyWindow(handle);
    glfwTerminate();
}