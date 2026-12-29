#include <fstream>
#include <iomanip>
#include <sstream>

#include "out.h"

namespace {
constexpr int FRAME_NUMBER_WIDTH = 4;
constexpr int MAX_GRAY = 255;
constexpr unsigned char BACKGROUND_GRAY = 248;
}

Image::Image() {
    for (int row = 0; row < HEIGHT; ++row) {
        for (int column = 0; column < WIDTH; ++column) {
            pixels[row][column] = BACKGROUND_GRAY;
        }
    }
}

bool saveFrame(const Image &image, const std::filesystem::path &directory, int frameNumber) {
    std::ostringstream fileName;
    fileName << "frame_" << std::setfill('0') << std::setw(FRAME_NUMBER_WIDTH)
             << frameNumber << ".pgm";

    std::ofstream file(directory / fileName.str(), std::ios::binary);
    if (!file) {
        return false;
    }

    file << "P5\n" << Image::WIDTH << ' ' << Image::HEIGHT << '\n' << MAX_GRAY << '\n';
    file.write(reinterpret_cast<const char *>(image.pixels),
               sizeof image.pixels);
    file.close();
    return static_cast<bool>(file);
}
