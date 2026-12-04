#pragma once

#include "Vertex.h"
#include <vector>

namespace GeometryPrimitives
{
    std::vector<Vertex> createCubeVertices();

    // Чотирикутна піраміда: квадратна основа 1x1 (y = -0.5) і вершина в точці (0, 0.5, 0).
    // 4 бічні трикутні грані + основа з 2 трикутників = 6 трикутників (18 вершин).
    std::vector<Vertex> createPyramidVertices();
}
