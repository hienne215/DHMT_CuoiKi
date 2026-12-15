#pragma once
#include "../graphics/Renderer.h"
#include "../graphics/Chapter5_Curves.h"
void appendMesh(Mesh &target, const Mesh &source, Matrix4 transform);
Mesh createShip(int steps);
Mesh createCrystal();
Mesh createEnemyShip();
struct Models
{
    Mesh ship, enemy, crystal, rock, orb, planet, station, laser, ring;
    int steps = 12;
    void rebuild(int detail);
};
void drawBoss(Renderer &renderer, const Models &models, Point3D position, double time);
