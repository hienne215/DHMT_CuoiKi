#pragma once
#include "UI.h"
struct AlgorithmLab
{
    int group = 1, example = 0, selectedPoint = 1, steps = 12;
    double angleX = 0.2, angleY = 0.3, angleZ = 0, size = 1, cameraDistance = 9, t = 0.5;
    bool bernstein = false;
    std::vector<Point3D> control = {{-3, 0, -1}, {-1, 0, 2}, {1, 0, -2}, {3, 0, 1}};
    void key(unsigned char key);
    void draw(Renderer &renderer, const Models &models, double time);
};
void drawLab2D(FrameBuffer &image, int example, double time);
