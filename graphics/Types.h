#pragma once
#include <vector>
#include <cmath>
#include <algorithm>
#include <limits>
#include <cstdint>

constexpr double PI = 3.14159265358979323846;
constexpr double EPS = 1e-9;
struct Point2D
{
    double x = 0, y = 0;
}; // Tọa độ thực hoặc pixel tùy không gian gọi.
struct Point3D
{
    double x = 0, y = 0, z = 0;
}; // Tọa độ không gian, đơn vị thế giới.
using Vector3D = Point3D; // Độ dời; không có thành phần tịnh tiến khi biến đổi.
struct Color
{
    uint8_t r = 0, g = 0, b = 0;
}; // RGB, mỗi kênh 0..255.
struct Triangle
{
    int first = 0, second = 0, third = 0;
}; // Chỉ số đỉnh, thứ tự ngược kim đồng hồ ở thế giới.
struct Mesh
{
    std::vector<Point3D> vertices; // Danh sách đỉnh dùng chung.
    std::vector<Triangle> faces;   // Danh sách tam giác.
    std::vector<Color> faceColors; // Màu theo mặt; rỗng thì dùng màu của drawMesh.
};
struct Matrix3
{
    double value[3][3]{};
}; // Ma trận thuần nhất vector hàng.
struct Matrix4
{
    double value[4][4]{};
};
struct Rect
{
    double xmin = 0, ymin = 0, xmax = 0, ymax = 0;
}; // Hai góc vùng xén.
inline Vector3D add(Vector3D first, Vector3D second)
{
    return {first.x + second.x, first.y + second.y, first.z + second.z};
}
inline Vector3D subtract(Vector3D first, Vector3D second)
{
    return {first.x - second.x, first.y - second.y, first.z - second.z};
}
inline Vector3D multiply(Vector3D vector, double factor)
{
    return {vector.x * factor, vector.y * factor, vector.z * factor};
}
inline double dot(Vector3D first, Vector3D second)
{
    return first.x * second.x + first.y * second.y + first.z * second.z;
}
inline Vector3D cross(Vector3D first, Vector3D second)
{
    return {first.y * second.z - first.z * second.y, first.z * second.x - first.x * second.z,
            first.x * second.y - first.y * second.x};
}
inline Vector3D normalize(Vector3D vector)
{
    double length = std::sqrt(dot(vector, vector));
    if (length < EPS)
    {
        return {};
    }
    return multiply(vector, 1 / length);
}
inline Color tint(Color color, double intensity)
{
    intensity = std::clamp(intensity, 0.0, 1.0);
    return {uint8_t(color.r * intensity), uint8_t(color.g * intensity),
            uint8_t(color.b * intensity)};
}
inline bool sameColor(Color first, Color second)
{
    return first.r == second.r && first.g == second.g && first.b == second.b;
}
