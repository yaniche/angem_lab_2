#include <chrono>
#include <filesystem>
#include <iomanip>
#include <iostream>

#include "render.h"

namespace {
constexpr int FRAME_COUNT = 96;
constexpr double PI = 3.14159265358979323846;
constexpr double ANGLE_PER_FRAME = 2.0 * PI / FRAME_COUNT;
constexpr double FIELD_OF_VIEW = 45.0 * PI / 180.0;
constexpr double ASPECT_RATIO = static_cast<double>(Image::WIDTH) / Image::HEIGHT;
constexpr double NEAR_PLANE = 0.5;
constexpr double FAR_PLANE = 30.0;
constexpr Vec3 CAMERA_POSITION = {0.0, 1.6, 5.0};
constexpr Vec3 CAMERA_TARGET = {0.0, 0.0, 0.0};
constexpr Vec3 WORLD_UP = {0.0, 1.0, 0.0};
constexpr char FRAME_DIRECTORY[] = "frames";
}

int main() {
    std::error_code directoryError;
    std::filesystem::create_directories(FRAME_DIRECTORY, directoryError);
    if (directoryError) {
        std::cerr << "Could not create " << FRAME_DIRECTORY << ": "
                  << directoryError.message() << '\n';
        return 1;
    }

    const Mesh cube = makeCube();
    const Matrix4 viewMatrix = lookAt(CAMERA_POSITION, CAMERA_TARGET, WORLD_UP);
    const Matrix4 projectionMatrix = perspective(FIELD_OF_VIEW, ASPECT_RATIO, NEAR_PLANE, FAR_PLANE);
    const MvpBuilder mvpBuilder(viewMatrix, projectionMatrix);
    std::chrono::duration<double, std::milli> renderTime{};

    for (int frameIndex = 0; frameIndex < FRAME_COUNT; ++frameIndex) {
        const auto start = std::chrono::steady_clock::now();
        Image image;
        const double angle = frameIndex * ANGLE_PER_FRAME;
        const Matrix4 mvp = mvpBuilder.forAngle(angle);
        renderWireframe(image, cube, mvp);
        renderTime += std::chrono::steady_clock::now() - start;

        const int frameNumber = frameIndex + 1;
        if (!saveFrame(image, FRAME_DIRECTORY, frameNumber)) {
            std::cerr << "Could not write frame " << frameNumber << '\n';
            return 1;
        }
    }

    std::cout << "Frames: " << FRAME_COUNT << '\n'
              << "Triangles: " << Mesh::TRIANGLE_COUNT << '\n'
              << "Average render time without file output: " << std::fixed
              << std::setprecision(3) << renderTime.count() / FRAME_COUNT << " ms\n"
              << "Saved to " << FRAME_DIRECTORY << "/\n";
}
