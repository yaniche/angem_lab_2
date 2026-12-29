#include "render.h"

namespace {
constexpr double CUBE_HALF_SIDE = 1.0;
constexpr unsigned char EDGE_GRAY = 28;
constexpr int CLIP_PLANE_COUNT = 6;
constexpr int OUTLINE_EDGES_PER_TRIANGLE = 2;

struct Pixel {
    int x;
    int y;
};

void transformVertices(const Mesh &mesh, const Matrix4 &mvp,
                       Vec4 (&result)[Mesh::VERTEX_COUNT]) {
    for (int index = 0; index < Mesh::VERTEX_COUNT; ++index) {
        const Vec3 position = mesh.vertices[index].position;
        result[index] = mvp.transform({position.x, position.y, position.z, 1.0});
    }
}

void planeDistances(Vec4 point, double (&distances)[CLIP_PLANE_COUNT]) {
    distances[0] = point.w + point.x;
    distances[1] = point.w - point.x;
    distances[2] = point.w + point.y;
    distances[3] = point.w - point.y;
    distances[4] = point.w + point.z;
    distances[5] = point.w - point.z;
}

Vec4 interpolate(Vec4 start, Vec4 end, double position) {
    return {
        start.x + position * (end.x - start.x),
        start.y + position * (end.y - start.y),
        start.z + position * (end.z - start.z),
        start.w + position * (end.w - start.w)
    };
}

bool clipEdge(Vec4 &start, Vec4 &end) {
    // Clip before dividing by w, so a point behind the camera cannot flip the edge.
    double startDistances[CLIP_PLANE_COUNT];
    double endDistances[CLIP_PLANE_COUNT];
    planeDistances(start, startDistances);
    planeDistances(end, endDistances);
    double visibleStart = 0.0;
    double visibleEnd = 1.0;
    for (int plane = 0; plane < CLIP_PLANE_COUNT; ++plane) {
        const double first = startDistances[plane];
        const double second = endDistances[plane];
        if (first < 0.0 && second < 0.0) {
            return false;
        }
        if (first < 0.0 || second < 0.0) {
            const double crossing = first / (first - second);
            if (first < 0.0 && crossing > visibleStart) {
                visibleStart = crossing;
            }
            if (second < 0.0 && crossing < visibleEnd) {
                visibleEnd = crossing;
            }
        }
    }
    if (visibleStart > visibleEnd) {
        return false;
    }
    const Vec4 newEnd = interpolate(start, end, visibleEnd);
    start = interpolate(start, end, visibleStart);
    end = newEnd;
    return start.w > 0.0 && end.w > 0.0;
}

Pixel toScreen(Vec4 point) {
    const double ndcX = point.x / point.w;
    const double ndcY = point.y / point.w;
    // Image rows go down, while positive y points up in camera space.
    const double screenX = (ndcX + 1.0) / 2.0 * (Image::WIDTH - 1);
    const double screenY = (1.0 - ndcY) / 2.0 * (Image::HEIGHT - 1);
    return {static_cast<int>(screenX + 0.5), static_cast<int>(screenY + 0.5)};
}

void drawLine(Image &image, Pixel start, Pixel end) {
    const int deltaX = start.x < end.x ? end.x - start.x : start.x - end.x;
    const int deltaY = start.y < end.y ? end.y - start.y : start.y - end.y;
    const int stepX = start.x < end.x ? 1 : -1;
    const int stepY = start.y < end.y ? 1 : -1;
    int error = deltaX - deltaY;

    while (true) {
        image.pixels[start.y][start.x] = EDGE_GRAY;
        if (start.x == end.x && start.y == end.y) {
            break;
        }
        // Both decisions use the same error, so a diagonal step can move on both axes.
        const int doubledError = 2 * error;
        if (doubledError > -deltaY) {
            error -= deltaY;
            start.x += stepX;
        }
        if (doubledError < deltaX) {
            error += deltaX;
            start.y += stepY;
        }
    }
}
}

Mesh makeCube() {
    const double half = CUBE_HALF_SIDE;
    const Vec3 positions[Mesh::VERTEX_COUNT] = {
        {-half, -half, -half}, {half, -half, -half}, {half, half, -half}, {-half, half, -half},
        {-half, -half, half}, {half, -half, half}, {half, half, half}, {-half, half, half}
    };

    // Each face (a,b,c,d) uses (a,b,c) and (c,d,a), with the diagonal last in both.
    Mesh mesh = {
        {},  // Vertex positions and normals are filled below.
        {
            {{0, 3, 2}}, {{2, 1, 0}},
            {{4, 5, 6}}, {{6, 7, 4}},
            {{0, 1, 5}}, {{5, 4, 0}},
            {{3, 7, 6}}, {{6, 2, 3}},
            {{0, 4, 7}}, {{7, 3, 0}},
            {{1, 2, 6}}, {{6, 5, 1}}
        }
    };
    for (int index = 0; index < Mesh::VERTEX_COUNT; ++index) {
        const Vec3 position = positions[index];
        mesh.vertices[index] = {position, normalize(position)};
    }
    return mesh;
}

void renderWireframe(Image &image, const Mesh &mesh, const Matrix4 &mvp) {
    Vec4 vertices[Mesh::VERTEX_COUNT];
    transformVertices(mesh, mvp, vertices);
    bool drawn[Mesh::VERTEX_COUNT][Mesh::VERTEX_COUNT]{};

    for (const Triangle &triangle : mesh.triangles) {
        for (int edge = 0; edge < OUTLINE_EDGES_PER_TRIANGLE; ++edge) {
            const int first = triangle.indices[edge];
            const int second = triangle.indices[edge + 1];
            if (drawn[first][second]) {
                continue;
            }
            drawn[first][second] = true;
            drawn[second][first] = true;

            Vec4 start = vertices[first];
            Vec4 end = vertices[second];
            if (clipEdge(start, end)) {
                drawLine(image, toScreen(start), toScreen(end));
            }
        }
    }
}
