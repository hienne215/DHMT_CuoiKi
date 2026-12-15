#pragma once
#include "Types.h"
#include <string>
struct FrameBuffer
{
    int width, height;
    std::vector<Color> pixels;
    std::vector<double> depth;
    FrameBuffer(int width = 800, int height = 450);
    void clear(Color color);
    void putPixel(int x, int y, Color color);
    Color getPixel(int x, int y) const;
    bool contains(int x, int y) const;
    void savePPM(const std::string &path) const;
};
