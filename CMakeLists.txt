cmake_minimum_required(VERSION 3.10)
project(Kraken)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Сначала создаем executable
add_executable(${PROJECT_NAME}
    src/main.cpp
    src/Window/window.cpp
    src/Window/window_builder.cpp
)

# Добавляем GLFW ТОЛЬКО для создания окна
add_library(glfw STATIC IMPORTED)
set_target_properties(glfw PROPERTIES
    IMPORTED_LOCATION ${CMAKE_SOURCE_DIR}/sdk/glfw/lib-vc2017/glfw3.lib
    INTERFACE_INCLUDE_DIRECTORIES ${CMAKE_SOURCE_DIR}/sdk/glfw/include
)

# Библиотеки DX12 + GLFW
target_link_libraries(${PROJECT_NAME} PRIVATE
    glfw
    d3d12.lib
    dxgi.lib
    dxguid.lib
    d3dcompiler.lib
    user32.lib
)

# Важно: отключаем OpenGL в GLFW!
target_compile_definitions(${PROJECT_NAME} PRIVATE GLFW_INCLUDE_NONE)