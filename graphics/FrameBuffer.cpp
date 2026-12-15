#include "FrameBuffer.h"
#include <fstream>
#include <stdexcept>
FrameBuffer::FrameBuffer(int width, int height) : width(width), height(height)
{
    if (width < 1 || height < 1 || width > 4096 || height > 4096)
    {
        throw std::invalid_argument("Invalid framebuffer size");
    }
    pixels.resize(width * height);
    depth.resize(width * height);
    clear({});
}
void FrameBuffer::clear(Color color)
{
    std::fill(pixels.begin(), pixels.end(), color);
    std::fill(depth.begin(), depth.end(), std::numeric_limits<double>::infinity());
}
bool FrameBuffer::contains(int x, int y) const
{
    return x >= 0 && y >= 0 && x < width && y < height;
}
void FrameBuffer::putPixel(int x, int y, Color color)
{
    if (contains(x, y))
    {
        pixels[y * width + x] = color;
    }
}
Color FrameBuffer::getPixel(int x, int y) const
{
    if (contains(x, y))
    {
        return pixels[y * width + x];
    }
    return {};
}
void FrameBuffer::savePPM(const std::string &path) const
{
    std::ofstream output(path, std::ios::binary);
    output << "P6\n" << width << " " << height << "\n255\n";
    for (Color color : pixels)
    {
        output.put(char(color.r));
        output.put(char(color.g));
        output.put(char(color.b));
    }
}
