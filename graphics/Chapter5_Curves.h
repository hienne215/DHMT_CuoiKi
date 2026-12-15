#pragma once
#include "Types.h"
Point3D bezierCasteljau(const std::vector<Point3D> &control, double t);
double bernsteinBasis(int degree, int index, double t);
Point3D bezierBernstein(const std::vector<Point3D> &control, double t);
Mesh createSphere(double radius, int steps);
Mesh createEllipsoid(double a, double b, double c, int steps);
Mesh createCylinder(double radius, double height, int steps);
Mesh createCone(double radius, double height, int steps);
Mesh createRevolution(const std::vector<Point2D> &profile, int steps);
Mesh createRuledSurface(Point3D first, Point3D second, Point3D third, Point3D fourth, int steps);
void connectGrid(Mesh &mesh, int rows, int columns);
