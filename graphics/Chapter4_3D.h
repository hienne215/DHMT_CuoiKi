#pragma once
#include "Types.h"
Matrix4 identity3D();
Matrix4 combine3D(Matrix4 first, Matrix4 second);
Point3D transform3D(Point3D point, Matrix4 matrix);
Matrix4 translate3D(double tx, double ty, double tz);
Matrix4 scale3D(double sx, double sy, double sz);
Matrix4 reflect3D(bool flipX, bool flipY, bool flipZ);
Matrix4 rotateX(double theta);
Matrix4 rotateY(double theta);
Matrix4 rotateZ(double theta);
Matrix4 rotateAxis(Point3D first, Point3D second, double theta);
Matrix4 cameraMatrix(double theta, double phi, double distance);
bool projectPerspective(Point3D point, double distance, Point2D &projected);
Point2D projectOrthographic(Point3D point);
