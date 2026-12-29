#include <cmath>

#include "math3d.h"

namespace {
Vec3 cross(Vec3 first, Vec3 second) {
    return {
        first.y * second.z - first.z * second.y,
        first.z * second.x - first.x * second.z,
        first.x * second.y - first.y * second.x
    };
}

double dot(Vec3 first, Vec3 second) {
    return first.x * second.x + first.y * second.y + first.z * second.z;
}
}

Vec3 normalize(Vec3 vector) {
    const double length = std::sqrt(dot(vector, vector));
    return {vector.x / length, vector.y / length, vector.z / length};
}

Matrix4 Matrix4::identity() {
    Matrix4 matrix;
    for (int index = 0; index < SIZE; ++index) {
        matrix.values[index][index] = 1.0;
    }
    return matrix;
}

Matrix4 Matrix4::multiply(const Matrix4 &right) const {
    Matrix4 result;
    for (int row = 0; row < SIZE; ++row) {
        for (int column = 0; column < SIZE; ++column) {
            for (int index = 0; index < SIZE; ++index) {
                result.values[row][column] += values[row][index] * right.values[index][column];
            }
        }
    }
    return result;
}

Vec4 Matrix4::transform(Vec4 vector) const {
    const double input[SIZE] = {vector.x, vector.y, vector.z, vector.w};
    double result[SIZE]{};
    for (int row = 0; row < SIZE; ++row) {
        for (int column = 0; column < SIZE; ++column) {
            result[row] += values[row][column] * input[column];
        }
    }
    return {result[0], result[1], result[2], result[3]};
}

Matrix4 rotateY(double angle) {
    const double cosine = std::cos(angle);
    const double sine = std::sin(angle);
    Matrix4 matrix = Matrix4::identity();
    matrix.values[0][0] = cosine;
    matrix.values[0][2] = sine;
    matrix.values[2][0] = -sine;
    matrix.values[2][2] = cosine;
    return matrix;
}

Matrix4 lookAt(Vec3 eye, Vec3 target, Vec3 worldUp) {
    const Vec3 direction = {eye.x - target.x, eye.y - target.y, eye.z - target.z};
    const Vec3 backward = normalize(direction);
    const Vec3 right = normalize(cross(worldUp, backward));
    const Vec3 up = cross(backward, right);

    // Each row measures position relative to the camera along one of its axes.
    return {{
        {right.x, right.y, right.z, -dot(right, eye)},
        {up.x, up.y, up.z, -dot(up, eye)},
        {backward.x, backward.y, backward.z, -dot(backward, eye)},
        {0.0, 0.0, 0.0, 1.0}
    }};
}

Matrix4 perspective(double fieldOfView, double aspectRatio, double nearPlane, double farPlane) {
    const double focalScale = 1.0 / std::tan(fieldOfView / 2.0);
    const double depthRange = farPlane - nearPlane;

    // The last row makes w equal to -z in camera coordinates.
    return {{
        {focalScale / aspectRatio, 0.0, 0.0, 0.0},
        {0.0, focalScale, 0.0, 0.0},
        {0.0, 0.0, -(farPlane + nearPlane) / depthRange,
         -2.0 * farPlane * nearPlane / depthRange},
        {0.0, 0.0, -1.0, 0.0}
    }};
}

MvpBuilder::MvpBuilder(const Matrix4 &view, const Matrix4 &projection)
    : viewProjection(projection.multiply(view)) {}

Matrix4 MvpBuilder::forAngle(double angle) const {
    // Column vectors are transformed by M first, then V, then P.
    return viewProjection.multiply(rotateY(angle));
}
