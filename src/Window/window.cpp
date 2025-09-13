#include "window.h"
#include "window_builder.h"

Window::Window(uint32_t width, uint32_t height, const std::string& title)
    : width_(width), height_(height), title_(title) {}

void Window::resize(uint32_t width, uint32_t height) {
    width_ = width;
    height_ = height;
}