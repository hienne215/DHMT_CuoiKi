#pragma once
#include "../graphics/Chapter3_2D.h"
#include "../graphics/Chapter4_3D.h"
#include <random>

enum class State
{
    Menu,
    Playing,
    Pause,
    GameOver,
    Victory
};
struct Asteroid
{
    Point3D position;
    double angle = 0;
    double fallTime = 0;
    bool falling = false;
};
struct Bullet
{
    Point3D position;
};
struct Game
{
    State state = State::Menu;
    Point3D player;
    int health = 3;
    int score = 0;
    double elapsed = 0;
    double spawnTimer = 0;
    double fireTimer = 0;
    bool keys[256]{};
    bool perspective = true;
    std::vector<Asteroid> asteroids;
    std::vector<Bullet> bullets;
    std::mt19937 random{2026};
    void start();
    void update(double dt);
};
bool bulletHitsRock(Point3D start, Point3D end, Point3D center);
Mesh createPlayer();
Mesh createRock();
struct PaintedFace
{
    std::vector<Point2D> polygon;
    double depth = 0;
    Color color;
};
void drawMesh(FrameBuffer &image, const Mesh &mesh, Matrix4 model, bool perspective, Color color,
              std::vector<PaintedFace> &faces);
void paintFaces(FrameBuffer &image, std::vector<PaintedFace> &faces);
void drawGame(FrameBuffer &image, const Game &game);
Point2D aimPosition(const FrameBuffer &image, const Game &game);
