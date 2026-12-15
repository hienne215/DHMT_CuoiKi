#pragma once
#include "Chapter4_3D.h"
#include "FrameBuffer.h"
enum class Shading
{
    Lambert,
    Gouraud,
    Phong
};
enum class Visibility
{
    Wireframe,
    Painter,
    ZBuffer
};
struct RenderVertex
{
    Point3D position;
    Vector3D normal;
    double intensity = 1;
};
struct ScreenVertex
{
    double x = 0, y = 0, z = 1;
    Vector3D normal;
    double intensity = 1;
};
struct RenderFace
{
    ScreenVertex vertices[3];
    Color color;
    double flatIntensity = 1, depth = 0;
    bool emissive = false, faceted = false;
};
bool isBackFace(Point3D point, Vector3D normal, bool perspective);
double shadeLambert(Vector3D normal, Vector3D lightDirection);
double shadeGouraud(const double intensities[3], const double weights[3]);
double shadePhong(const Vector3D normals[3], const double weights[3], Vector3D lightDirection);
void sortFacesByDepth(std::vector<RenderFace> &faces);
std::vector<RenderVertex> clipNearPlane(const std::vector<RenderVertex> &polygon, double nearPlane);
void drawTriangleZBuffer(FrameBuffer &image, const RenderFace &face, Shading shading,
                         Vector3D lightDirection, bool useDepth, bool perspective);
