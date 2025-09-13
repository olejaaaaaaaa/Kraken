#pragma once
#include <cstdint>
#include <string>

class Window {
public:
    Window(uint32_t width, uint32_t height, const std::string& title);
    void resize(uint32_t width, uint32_t height);

private:
    uint32_t width_;
    uint32_t height_;
    std::string title_;
};