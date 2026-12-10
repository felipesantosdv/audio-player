#include "window_renderer.hpp"

#include <stdexcept>

#include <GLFW/glfw3.h>

WindowRenderer::WindowRenderer() {
    if (!glfwInit()) {
        throw std::runtime_error("Could not initialize glfw");
    }

    glfwWindowHint(GLFW_RESIZABLE, GLFW_FALSE);

    mWindow = glfwCreateWindow(WIN_WIDTH, WIN_HEIGHT, WIN_TITLE, nullptr, nullptr);
    if (mWindow == nullptr) {
        glfwTerminate();
        throw std::runtime_error("Could not open glfw window");
    }

    glfwMakeContextCurrent(mWindow);
    mUI = std::make_unique<UI>(mWindow);
}

WindowRenderer::~WindowRenderer() {
    glfwDestroyWindow(mWindow);
    glfwTerminate();
}

void WindowRenderer::run() {
    while (!glfwWindowShouldClose(mWindow)) {
        if (glfwGetKey(mWindow, GLFW_KEY_ESCAPE) == GLFW_PRESS) {
            glfwSetWindowShouldClose(mWindow, true);
        }

        mUI->renderUI(mWindow);

        int h, w;
        glfwGetFramebufferSize(mWindow, &w, &h);
        glViewport(0, 0, w, h);
        glClearColor(0.1f, 0.1f, 0.12f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT);
        mUI->draw();
        glfwSwapBuffers(mWindow);
        glfwPollEvents();
    }
}
