#ifndef MATH3D_H
#define MATH3D_H

struct Vec3 {
    double x;
    double y;
    double z;
};

struct Vec4 {
    double x;
    double y;
    double z;
    double w;
};

struct Matrix4 {
    static constexpr int SIZE = 4;
    double values[SIZE][SIZE]{};

    static Matrix4 identity();
    Matrix4 multiply(const Matrix4 &right) const;
    Vec4 transform(Vec4 vector) const;
};

Vec3 normalize(Vec3 vector);
Matrix4 rotateY(double angle);
Matrix4 lookAt(Vec3 eye, Vec3 target, Vec3 worldUp);
Matrix4 perspective(double fieldOfView, double aspectRatio, double nearPlane, double farPlane);

class MvpBuilder {
    const Matrix4 viewProjection;

public:
    MvpBuilder(const Matrix4 &view, const Matrix4 &projection);
    Matrix4 forAngle(double angle) const;
};

#endif
