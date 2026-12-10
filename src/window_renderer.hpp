#pragma once

#include <memory>

#include <GLFW/glfw3.h>

#include "ui.hpp"

class WindowRenderer {
   public:
    WindowRenderer();
    ~WindowRenderer();

    void run();

   private:
    constexpr static int WIN_HEIGHT { 600 };
    constexpr static int WIN_WIDTH { 800 };
    constexpr static const char *WIN_TITLE { "Audio Player" };

    GLFWwindow *mWindow { nullptr };
    std::unique_ptr<UI> mUI;
};
