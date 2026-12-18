#include "../game/BasicGame.h"
#include <iostream>
#include <stdexcept>
int checks = 0;
void check(bool condition, const char *message)
{
    checks++;
    if (!condition)
    {
        throw std::runtime_error(message);
    }
}
bool near(double first, double second)
{
    return std::abs(first - second) < 1e-6;
}
int main()
{
    try
    {
        Color white = {255, 255, 255};
        for (int dx = -10; dx <= 10; dx++)
        {
            for (int dy = -10; dy <= 10; dy++)
            {
                FrameBuffer first(41, 41), second(41, 41);
                drawLineBresenham(first, 20, 20, 20 + dx, 20 + dy, white);
                drawLineMidpoint(second, 20, 20, 20 + dx, 20 + dy, white);
                int count = 0;
                for (size_t pixel = 0; pixel < first.pixels.size(); pixel++)
                {
                    check(sameColor(first.pixels[pixel], second.pixels[pixel]),
                          "line methods agree");
                    if (sameColor(first.pixels[pixel], white))
                    {
                        count++;
                    }
                }
                check(count == std::max(std::abs(dx), std::abs(dy)) + 1, "line length");
                check(sameColor(first.getPixel(20 + dx, 20 + dy), white), "line endpoint");
            }
        }
        FrameBuffer image(100, 100);
        drawCircleMidpoint(image, 50, 50, 15, white);
        for (int y = 20; y <= 80; y++)
        {
            for (int x = 20; x <= 80; x++)
            {
                check(sameColor(image.getPixel(x, y), image.getPixel(100 - x, y)),
                      "circle symmetry");
            }
        }
        Point2D start = {-10, 20}, end = {40, 20};
        check(clipLineCohenSutherland(start, end, {0, 0, 30, 30}), "clip accept");
        check(near(start.x, 0) && near(end.x, 30), "clip boundary");
        start = {-10, -10};
        end = {-2, -2};
        check(!clipLineCohenSutherland(start, end, {0, 0, 30, 30}), "clip reject");
        image.clear({});
        fillPolygonScanline(image, {{10, 10}, {30, 10}, {30, 30}, {10, 30}}, white);
        int filled = 0;
        for (Color pixel : image.pixels)
        {
            if (sameColor(pixel, white))
            {
                filled++;
            }
        }
        check(filled == 400, "scanline area");
        Point3D point = transform3D({1, 0, 0}, rotateZ(PI / 2));
        check(near(point.x, 0) && near(point.y, 1), "rotate Z 90");
        point = transform3D({1, 2, 3}, combine3D(scale3D(2, 2, 2), translate3D(1, 1, 1)));
        check(near(point.x, 3) && near(point.y, 5) && near(point.z, 7), "row composition");
        point = transform3D({1, 2, 3}, identity3D());
        check(near(point.x, 1) && near(point.y, 2) && near(point.z, 3), "identity");
        Point2D projected;
        check(projectPerspective({2, 1, 4}, 100, projected) && near(projected.x, 50),
              "perspective");
        check(!projectPerspective({1, 1, 0}, 100, projected), "zero depth");
        check(near(projectOrthographic({2, 1, 4}).x, 2), "orthographic");
        check(bulletHitsRock({0, 0, 0}, {0, 10, 0}, {0, 5, 0}), "swept collision");
        Game game;
        game.start();
        game.spawnTimer = 100;
        game.asteroids.push_back({{0, 4, 0}});
        game.bullets.push_back({{0, 3, 0}});
        game.update(0.05);
        check(game.score == 10 && game.asteroids[0].falling, "shot destroys rock");
        double height = game.asteroids[0].position.z;
        game.update(0.05);
        check(game.asteroids[0].position.z < height, "wreck falls");
        game.state = State::Pause;
        double time = game.elapsed;
        game.update(0.05);
        check(near(game.elapsed, time), "pause");
        game.start();
        game.spawnTimer = 100;
        game.asteroids.push_back({{0, 0, 0}});
        game.update(0.01);
        check(game.health == 2, "player collision");
        game.start();
        game.elapsed = 59.99;
        game.update(0.02);
        check(game.state == State::Victory, "survive sixty seconds");
        game.start();
        game.health = 0;
        game.update(0.01);
        check(game.state == State::GameOver, "game over");
        game.start();
        check(game.score == 0 && game.health == 3 && game.bullets.empty(), "restart");
        drawGame(image, game);
        check(image.pixels.size() == 10000, "render frame");
        Mesh playerMesh = createPlayer();
        check(playerMesh.faces.size() == playerMesh.faceColors.size(), "player material per face");
        check(playerMesh.vertices.size() > 20, "ship contains hull cockpit engines");
        Mesh rockMesh = createRock();
        check(rockMesh.faces.size() == 20, "rock has twenty polygon faces");
        for (Triangle face : playerMesh.faces)
        {
            check(face.first >= 0 && face.second >= 0 && face.third >= 0 &&
                      face.first < int(playerMesh.vertices.size()) &&
                      face.second < int(playerMesh.vertices.size()) &&
                      face.third < int(playerMesh.vertices.size()),
                  "valid player face indices");
        }
        FrameBuffer solid(800, 450);
        game.start();
        drawGame(solid, game);
        int colored = 0;
        for (int y = 220; y < 280; y++)
        {
            for (int x = 330; x < 470; x++)
            {
                if (solid.getPixel(x, y).g > 120)
                {
                    colored++;
                }
            }
        }
        check(colored > 500, "ship has filled faces, not only edges");
        std::vector<PaintedFace> layers = {{{{10, 10}, {40, 10}, {10, 40}}, 2, {255, 0, 0}},
                                           {{{10, 10}, {40, 10}, {10, 40}}, 8, {0, 0, 255}}};
        solid.clear({});
        paintFaces(solid, layers);
        check(sameColor(solid.getPixel(15, 15), {255, 0, 0}), "near face painted over far face");
        game.start();
        Point2D initialAim = aimPosition(solid, game);
        game.player.x = 2;
        Point2D rightAim = aimPosition(solid, game);
        check(rightAim.x > initialAim.x, "aim follows player right");
        game.player.z = 1;
        Point2D upperAim = aimPosition(solid, game);
        check(upperAim.y < rightAim.y, "aim follows player up");
        Point3D target = transform3D({2,12,1}, cameraMatrix(-PI/2,0.12,9));
        Point2D expected;
        projectPerspective(target,520,expected);
        check(near(upperAim.x,solid.width/2.0+expected.x) &&
              near(upperAim.y,solid.height*0.56-expected.y), "aim lies on projected bullet path");
        game.perspective = false;
        Point2D orthoAim = aimPosition(solid,game);
        check(near(orthoAim.x,solid.width/2.0+target.x*30), "orthographic aim");
        image.clear({});
        fillPolygonScanline(image, {{-10,-10},{20,-10},{20,20},{-10,20}}, white);
        filled=0;
        for(Color pixel:image.pixels) if(sameColor(pixel,white)) filled++;
        check(filled==400,"bounded scanline clips partially offscreen polygon");
        image.clear({});
        fillPolygonScanline(image, {{10,110},{30,110},{30,130},{10,130}}, white);
        filled=0;
        for(Color pixel:image.pixels) if(sameColor(pixel,white)) filled++;
        check(filled==0,"bounded scanline skips polygon below framebuffer");
        std::cout << "PASS " << checks << " checks\n";
        return 0;
    }
    catch (const std::exception &error)
    {
        std::cerr << "FAIL: " << error.what() << "\n";
        return 1;
    }
}
