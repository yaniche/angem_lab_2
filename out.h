#ifndef OUT_H
#define OUT_H

#include <filesystem>

struct Image {
    static constexpr int WIDTH = 480;
    static constexpr int HEIGHT = 360;
    unsigned char pixels[HEIGHT][WIDTH];

    Image();
};

bool saveFrame(const Image &image, const std::filesystem::path &directory, int frameNumber);

#endif
