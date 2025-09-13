#pragma once
#include <cstdint>
#include <string>

class Window;

class WindowBuilder {
public:
    WindowBuilder();
    WindowBuilder& set_size(uint32_t width, uint32_t height);
    WindowBuilder& set_title(const std::string& title);
    Window build();

private:
    uint32_t width_;
    uint32_t height_;
    std::string title_;
};

