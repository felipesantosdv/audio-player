#include "ui.hpp"

#include <array>
#include <stdexcept>

#include "imgui.h"
#include "imgui_impl_glfw.h"
#include "imgui_impl_opengl3.h"
#include "nfd.h"

UI::UI(GLFWwindow *window) {
    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    ImGui_ImplGlfw_InitForOpenGL(window, true);
    ImGui_ImplOpenGL3_Init("#version 130");

    if (NFD_Init() != NFD_OKAY) {
        throw std::runtime_error("Could not initialize NFD");
    }
}

UI::~UI() {
    ImGui_ImplOpenGL3_Shutdown();
    ImGui_ImplGlfw_Shutdown();
    ImGui::DestroyContext();

    NFD_Quit();
}

void UI::renderUI(GLFWwindow *window) {
    ImGui_ImplOpenGL3_NewFrame();
    ImGui_ImplGlfw_NewFrame();
    ImGui::NewFrame();

    if (ImGui::BeginMainMenuBar()) {
        if (ImGui::BeginMenu("Arquivo")) {
            if (ImGui::MenuItem("Abrir", "Ctrl+O")) {
                std::string path = openDialogueToGetAudio();
                if (!path.empty()) {
                    if (mAudio.load(path)) {
                        mError.clear();
                    } else {
                        mError = "Não foi possível abrir: " + path;
                    }
                }
            }
            if (ImGui::MenuItem("Sair")) {
                glfwSetWindowShouldClose(window, true);
            }
            ImGui::EndMenu();
        }
        ImGui::EndMainMenuBar();
    }

    ImGui::Begin("Audio Player");
    if (!mError.empty()) {
        ImGui::TextColored(ImVec4(1.0f, 0.4f, 0.4f, 1.0f), "%s", mError.c_str());
    }
    if (mAudio.isLoaded()) {
        ImGui::Text("Tocando %s", mAudio.getFileName().c_str());

        if (ImGui::Button(mAudio.isPlaying() ? "Pause" : "Play")) {
            mAudio.isPlaying() ? mAudio.pause() : mAudio.play();
        }

        ImGui::SameLine();
        if (ImGui::Button("Stop")) {
            mAudio.stop();
        }

        float pos { mAudio.getPosition() };
        float dur { mAudio.getDuration() };
        if (ImGui::SliderFloat("##progresso", &pos, 0.0f, dur > 0.0f ? dur : 1.0f, "%.1fs")) {
            mAudio.goTo(pos);
        }

        float vol { mAudio.getVolume() };
        if (ImGui::SliderFloat("Volume", &vol, 0.0f, 1.0f)) {
            mAudio.setVolume(vol);
        }
    } else {
        ImGui::Text("Nenhum arquivo carregado. Use Arquivo > Abrir");
    }
    ImGui::End();

    ImGui::Render();
}

void UI::draw() {
    ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());
}

std::string UI::openDialogueToGetAudio() {
    nfdu8char_t *path { nullptr };
    const std::array<nfdu8filteritem_t, 1> filters {
        nfdu8filteritem_t { "Arquivos de audio", "mp3,wav,flac,ogg" }
    };

    std::string result { };
    nfdresult_t r { NFD_OpenDialogU8(&path, filters.data(), filters.size(), nullptr) };
    if (r == NFD_OKAY) {
        result = path;
        NFD_FreePathU8(path);
    }

    return result;
}
