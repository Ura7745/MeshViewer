cmake_minimum_required(VERSION 3.10)
project(MeshViewer C CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Пошук бібліотек
find_package(glm CONFIG REQUIRED)
find_package(glfw3 CONFIG REQUIRED)

# Додавання виконуваного файлу
add_executable(MeshViewer
    main.cpp
    Vertex.h
    GeometryPrimitives.h
    GeometryPrimitives.cpp
    ViewerWindow.h
    ViewerWindow.cpp
    OpenglRenderSystem.h
    OpenglRenderSystem.cpp
    glad/glad.h
    KHR/khrplatform.h
    glad.c)

# Підключення бібліотек
# glm — header-only, glm::glm лише додає шлях до її заголовків
target_link_libraries(MeshViewer PRIVATE glfw glm::glm)

# Підключення папки із проектом, як джерела де шукати *.h\*.hpp файли
target_include_directories(MeshViewer PRIVATE ${CMAKE_SOURCE_DIR})

# Додавання директиви GLFW_INCLUDE_NONE до проекту,
# що дозволить не використовувати вбудовані функції OpenGL бібліотеки GLFW, оскільки в нас є glad
target_compile_definitions(MeshViewer PRIVATE GLFW_INCLUDE_NONE)

# Visual Studio: файли у кодуванні UTF-8 (український текст у коді)
if(MSVC)
    target_compile_options(MeshViewer PRIVATE /utf-8)
endif()

# Visual Studio: зробити MeshViewer проєктом для запуску за замовчуванням
set_property(DIRECTORY ${CMAKE_SOURCE_DIR} PROPERTY VS_STARTUP_PROJECT MeshViewer)
