cmake_minimum_required(VERSION 3.10)
project(My3DViewer)

set(CMAKE_CXX_STANDARD 17)

# Пошук бібліотек
find_package(glm CONFIG REQUIRED)
find_package(glfw3 CONFIG REQUIRED)

# Додавання виконуваного файлу
add_executable(My3DViewer main.cpp)

# Підключення бібліотек
# glm — header-only бібліотека: окремого бінарного файлу немає,
# glm::glm лише додає шлях до її заголовків.
target_link_libraries(My3DViewer PRIVATE glfw glm::glm)

# Visual Studio: файли у кодуванні UTF-8 (український текст у коді)
if(MSVC)
    target_compile_options(My3DViewer PRIVATE /utf-8)
endif()

# Visual Studio: зробити My3DViewer проєктом для запуску за замовчуванням
set_property(DIRECTORY ${CMAKE_SOURCE_DIR} PROPERTY VS_STARTUP_PROJECT My3DViewer)
