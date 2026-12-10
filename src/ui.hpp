#pragma once

#include <string>

#include <GLFW/glfw3.h>

#include "audio.hpp"

class UI {
   public:
    UI(GLFWwindow *window);
    ~UI();

    void renderUI(GLFWwindow *window);
    std::string openDialogueToGetAudio();
    void draw();

   private:
    Audio mAudio;
    std::string mError { };
};
