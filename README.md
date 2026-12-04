# MeshViewer — 3D-вьювер

Цей проєкт реалізує простий 3D-вьювер на C++, який відображає тривимірні
геометричні примітиви (куб, піраміда) за допомогою OpenGL. Надалі вьювер
буде завантажувати та відображати файли STL.

## Бібліотеки

- **GLM** — векторна та матрична математика;
- **GLFW** — вікно, клавіатура, миша та контекст OpenGL;
- **Glad** — завантажувач функцій OpenGL.

GLM і GLFW встановлюються через vcpkg:

```
vcpkg install glm glfw3
```

## Збірка

```
mkdir build
cd build
cmake .. -DCMAKE_TOOLCHAIN_FILE=<шлях до vcpkg>/scripts/buildsystems/vcpkg.cmake
cmake --build .
```

Автор: Пилипко Юрій, група 42-КН.
