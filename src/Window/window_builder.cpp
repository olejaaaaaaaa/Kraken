#include "window_builder.h"
#include "window.h"

const uint32_t DEFAULT_WIDTH = 640;
const uint32_t DEFAULT_HEIGHT = 480;
const std::string DEFAULT_TITLE = "App";

WindowBuilder::WindowBuilder(): width_(DEFAULT_WIDTH), height_(DEFAULT_HEIGHT), title_(DEFAULT_TITLE) {

}

WindowBuilder& WindowBuilder::set_size(uint32_t width, uint32_t height) {
    width_ = width;
    height_ = height;
    return *this;
}

WindowBuilder& WindowBuilder::set_title(const std::string& title) {
    title_ = title;
    return *this;
}

Window WindowBuilder::build() {



    return Window(width_, height_, title_);
}



