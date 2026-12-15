#pragma once
#include "Chapter3_2D.h"
#include "Chapter6_Rendering.h"
struct Renderer
{
    FrameBuffer image;
    Matrix4 view = cameraMatrix(-PI / 2, 0.12, 9);
    Vector3D lightDirection = {-0.4, -0.8, 1};
    Vector3D cameraLight;
    Shading shading = Shading::Phong;
    Visibility visibility = Visibility::ZBuffer;
    bool backface = true, perspective = true, normals = false;
    double focal = 460, nearPlane = 0.2, orthoScale = 32;
    std::vector<RenderFace> faces;
    std::vector<Point2D> normalLines;
    Renderer(int width = 800, int height = 450);
    void begin();
    void submit(const Mesh &mesh, Matrix4 model, Color color, bool emissive = false,
                bool faceted = false);
    bool screen(Point3D cameraPoint, Point2D &point) const;
    void flush();
};
