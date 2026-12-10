#include <cstdlib>

#include <exception>

#include <fmt/base.h>
#include <fmt/color.h>

#include "window_renderer.hpp"

int main() {
    try {
        WindowRenderer winRender;
        winRender.run();
    } catch (const std::exception &e) {
        fmt::println(fmt::fg(fmt::color::red), "{}", e.what());
        return EXIT_FAILURE;
    }

    return EXIT_SUCCESS;
}
