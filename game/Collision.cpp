#include "Collision.h"
bool spheresCollide(Point3D first, double radius1, Point3D second, double radius2)
{
    Vector3D difference = subtract(first, second);
    return dot(difference, difference) <= (radius1 + radius2) * (radius1 + radius2);
}
bool segmentHitsSphere(Point3D start, Point3D end, Point3D center, double radius)
{
    Vector3D direction = subtract(end, start);
    double squared = dot(direction, direction);
    double t =
        squared < EPS ? 0 : std::clamp(dot(subtract(center, start), direction) / squared, 0.0, 1.0);
    return spheresCollide(add(start, multiply(direction, t)), 0, center, radius);
}
