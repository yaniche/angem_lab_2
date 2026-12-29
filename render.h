#ifndef RENDER_H
#define RENDER_H

#include "math3d.h"
#include "out.h"

struct Vertex {
    Vec3 position;
    Vec3 normal;
};

struct Triangle {
    int indices[3];
};

struct Mesh {
    static constexpr int VERTEX_COUNT = 8;
    static constexpr int TRIANGLE_COUNT = 12;

    Vertex vertices[VERTEX_COUNT];
    Triangle triangles[TRIANGLE_COUNT];
};

Mesh makeCube();
void renderWireframe(Image &image, const Mesh &mesh, const Matrix4 &mvp);

#endif
