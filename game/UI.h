#pragma once
#include "Game.h"
void drawText(FrameBuffer &image, int x, int y, const std::string &text, Color color,
              int scale = 1);
void drawPanel(FrameBuffer &image, int x, int y, int width, int height, Color color);
void drawStars(FrameBuffer &image, double time);
void drawHUD(Renderer &renderer, const Game &game, double fps);
void drawMenu(Renderer &renderer, const Game &game);
std::string modeName(const Renderer &renderer);
