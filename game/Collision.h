#pragma once
#include "../graphics/Types.h"
bool spheresCollide(Point3D first, double radius1, Point3D second, double radius2);
bool segmentHitsSphere(Point3D start, Point3D end, Point3D center, double radius);
