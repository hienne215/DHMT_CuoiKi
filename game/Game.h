#pragma once
#include "Models.h"
#include "Collision.h"
#include <random>
#include <string>
enum class State
{
    Menu,
    Playing,
    Pause,
    Victory,
    GameOver,
    Lab,
    Controls,
    HighScore
};
enum class EntityKind
{
    Asteroid,
    Enemy,
    Energy,
    Gate
};
struct Entity
{
    EntityKind kind;
    Point3D position;
    double age = 0, radius = 0.7;
    int health = 1;
    std::vector<Point3D> path;
};
struct Shot
{
    Point3D position, previous;
    bool hostile = false;
};
struct Explosion
{
    Point3D position;
    double age = 0;
};
struct Wreck
{
    EntityKind kind;
    Point3D position;
    double age = 0;
    bool isBoss = false;
};
struct Game
{
    State state = State::Menu;
    Point3D player = {0, 0, 0};
    int health = 100, energy = 100, score = 0, highScore = 0, level = 1, bossHealth = 60,
        menuChoice = 0, objectLimit = 12;
    double time = 0, levelTime = 0, spawnTimer = 0, fireTimer = 0, enemyFireTimer = 0,
           gateTimer = 0, invincible = 0;
    bool keys[256]{}, bernstein = false;
    Point3D boss = {0, 20, 0};
    std::vector<Entity> entities;
    std::vector<Shot> shots;
    std::vector<Explosion> explosions;
    std::vector<Wreck> wrecks;
    std::mt19937 random{2026};
    void start();
    void update(double dt);
    void spawn(EntityKind kind);
    void finish(State result);
    void loadScore();
    void saveScore();
};
void drawWorld(Renderer &renderer, const Game &game, const Models &models);
void drawWorldEffects(Renderer &renderer, const Game &game);
void drawGlow(Renderer &renderer, Point3D position, double radius, Color color, double strength);
