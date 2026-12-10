cmake_minimum_required(VERSION 4.2)
project(audio_player LANGUAGES C CXX)

set(SOURCES
  src/main.cpp
  src/window_renderer.cpp
  src/ui.cpp src/audio.cpp
  src/miniaudio_impl.cpp
)

find_package(glfw3 CONFIG REQUIRED)
find_package(imgui CONFIG REQUIRED)
find_package(OpenGL REQUIRED)
find_package(fmt CONFIG REQUIRED)
find_package(nfd CONFIG REQUIRED)

add_executable(${PROJECT_NAME} ${SOURCES})

find_path(MINIAUDIO_INCLUDE_DIRS "miniaudio.h")
target_include_directories(${PROJECT_NAME} PRIVATE ${MINIAUDIO_INCLUDE_DIRS})

target_compile_options(${PROJECT_NAME} PRIVATE -Wall -Wextra -Wpedantic -Werror)

target_link_libraries(${PROJECT_NAME} PRIVATE
  glfw
  imgui::imgui
  OpenGL::GL
  fmt::fmt
  nfd::nfd
)
