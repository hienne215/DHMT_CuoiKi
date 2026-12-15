#include "../game/AlgorithmLab.h"
#include <iostream>
#include <stdexcept>
#include <string>
int checks = 0;
void check(bool condition, const std::string &name)
{
    checks++;
    if (!condition)
    {
        throw std::runtime_error(name);
    }
}
bool near(double first, double second, double tolerance = 1e-6)
{
    return std::abs(first - second) < tolerance;
}
bool nearPoint(Point3D first, Point3D second)
{
    return near(first.x, second.x) && near(first.y, second.y) && near(first.z, second.z);
}
int countPixels(const FrameBuffer &image, Color color)
{
    int count = 0;
    for (Color pixel : image.pixels)
    {
        if (sameColor(pixel, color))
        {
            count++;
        }
    }
    return count;
}
RenderFace testFace(double firstDepth, double secondDepth, double thirdDepth, Color color)
{
    RenderFace face;
    face.vertices[0] = {8, 8, firstDepth, {0, 0, -1}, 0.2};
    face.vertices[1] = {56, 8, secondDepth, {0.5, 0, -1}, 0.7};
    face.vertices[2] = {8, 56, thirdDepth, {0, 0.5, -1}, 1};
    face.flatIntensity = 1;
    face.color = color;
    face.depth = (firstDepth + secondDepth + thirdDepth) / 3;
    return face;
}
void test2D()
{
    Color white = {255, 255, 255}, red = {255, 0, 0};
    for (int dx = -10; dx <= 10; dx++)
    {
        for (int dy = -10; dy <= 10; dy++)
        {
            FrameBuffer first(40, 40), second(40, 40);
            drawLineBresenham(first, 20, 20, 20 + dx, 20 + dy, white);
            drawLineMidpoint(second, 20, 20, 20 + dx, 20 + dy, white);
            check(countPixels(first, white) == std::max(std::abs(dx), std::abs(dy)) + 1,
                  "line pixel count incl point");
            check(sameColor(first.getPixel(20, 20), white) &&
                      sameColor(first.getPixel(20 + dx, 20 + dy), white),
                  "line endpoints");
            check(first.pixels.size() == second.pixels.size(), "frame size");
            for (size_t index = 0; index < first.pixels.size(); index++)
            {
                check(sameColor(first.pixels[index], second.pixels[index]),
                      "Bresenham/Midpoint agreement");
            }
        }
    }
    FrameBuffer image(101, 101);
    drawCircleMidpoint(image, 50, 50, 23, white);
    for (int y = 0; y < 101; y++)
    {
        for (int x = 0; x < 101; x++)
        {
            if (sameColor(image.getPixel(x, y), white))
            {
                check(sameColor(image.getPixel(100 - x, y), white), "circle x symmetry");
                check(sameColor(image.getPixel(y, x), white), "circle diagonal symmetry");
            }
        }
    }
    image.clear({});
    drawEllipseMidpoint(image, 50, 50, 31, 17, white);
    for (int y = 0; y < 101; y++)
    {
        for (int x = 0; x < 101; x++)
        {
            if (sameColor(image.getPixel(x, y), white))
            {
                check(sameColor(image.getPixel(100 - x, y), white) &&
                          sameColor(image.getPixel(x, 100 - y), white),
                      "ellipse symmetry");
            }
        }
    }
    image.clear({});
    drawCircleBresenham(image, 50, 50, 0, white);
    check(countPixels(image, white) == 1, "zero circle");
    drawCircleBresenham(image, 50, 50, -1, red);
    check(countPixels(image, red) == 0, "negative circle");
    Rect window = {10, 10, 30, 30};
    for (int index = 0; index < 2; index++)
    {
        Point2D first = {0, 20}, second = {40, 20};
        bool accepted = index ? clipLineBinarySubdivision(first, second, window)
                              : clipLineCohenSutherland(first, second, window);
        check(accepted && near(first.x, 10) && near(second.x, 30), "clipping crossing");
        first = {12, 12};
        second = {25, 25};
        check(index ? clipLineBinarySubdivision(first, second, window)
                    : clipLineCohenSutherland(first, second, window),
              "clipping inside");
        first = {0, 0};
        second = {9, 20};
        check(!(index ? clipLineBinarySubdivision(first, second, window)
                      : clipLineCohenSutherland(first, second, window)),
              "clipping outside");
        first = {20, 0};
        second = {20, 40};
        check(index ? clipLineBinarySubdivision(first, second, window)
                    : clipLineCohenSutherland(first, second, window),
              "clipping vertical");
        check(near(first.y, 10) && near(second.y, 30), "vertical intersections");
    }
    auto polygon = clipPolygonSutherlandHodgman({{0, 0}, {40, 0}, {40, 40}, {0, 40}}, window);
    check(polygon.size() == 4, "clip enclosing polygon");
    for (Point2D point : polygon)
    {
        check(regionCode(point, window) == 0, "clip polygon output inside");
    }
    polygon =
        clipPolygonSutherlandHodgman({{0, 15}, {20, 15}, {20, 20}, {40, 20}, {20, 35}}, window);
    check(polygon.size() >= 3, "clip concave polygon");
    image.clear({});
    fillPolygonScanline(image, {{10, 10}, {30, 10}, {30, 30}, {10, 30}}, white);
    check(countPixels(image, white) == 400, "scanline square area half-open");
    image.clear({});
    fillPolygonScanline(image, {{10, 10}, {30, 10}, {30, 20}, {20, 20}, {20, 30}, {10, 30}}, white);
    check(countPixels(image, white) == 300, "scanline concave L area");
    image.clear({});
    drawLineBresenham(image, 10, 10, 30, 10, white);
    drawLineBresenham(image, 30, 10, 30, 30, white);
    drawLineBresenham(image, 30, 30, 10, 30, white);
    drawLineBresenham(image, 10, 30, 10, 10, white);
    boundaryFill(image, 20, 20, red, white);
    check(countPixels(image, red) == 361 && !sameColor(image.getPixel(9, 20), red),
          "boundary fill containment");
    Point2D point = transform2D({1, 0}, combine2D(rotate2D(PI / 2), translate2D(2, 3)));
    check(near(point.x, 2) && near(point.y, 4), "row 2D composition");
}
void test3DAndCurves()
{
    Point3D point = {1, 2, 3};
    check(nearPoint(transform3D(point, identity3D()), point), "identity");
    check(nearPoint(transform3D({1, 0, 0}, rotateZ(PI / 2)), {0, 1, 0}), "Z90");
    check(nearPoint(transform3D({0, 1, 0}, rotateX(PI / 2)), {0, 0, 1}), "X90");
    check(nearPoint(transform3D({0, 0, 1}, rotateY(PI / 2)), {1, 0, 0}), "Y90");
    check(nearPoint(transform3D(point, reflect3D(true, false, true)), {-1, 2, -3}), "reflection");
    check(nearPoint(transform3D({2, 0, 0}, rotateAxis({1, 0, 0}, {1, 0, 1}, PI / 2)), {1, 1, 0}),
          "arbitrary axis offset");
    check(nearPoint(transform3D(point, rotateAxis({}, {}, 1)), point), "zero axis");
    check(nearPoint(transform3D({0, 1, 0}, rotateAxis({}, {1, 0, 0}, PI / 2)), {0, 0, 1}),
          "axis parallel X singular case");
    Matrix4 combined = combine3D(scale3D(2, 3, 4), translate3D(1, 2, 3));
    check(nearPoint(transform3D(point, combined), {3, 8, 15}), "row matrix order");
    Point2D first, second;
    check(projectPerspective({2, 1, 2}, 100, first) && projectPerspective({2, 1, 4}, 100, second) &&
              near(first.x, 2 * second.x),
          "perspective depth scale");
    check(!projectPerspective({1, 1, 0}, 100, first) && !projectPerspective({1, 1, -1}, 100, first),
          "projection zero behind");
    check(near(projectOrthographic({2, 3, 100}).x, 2), "orthographic");
    check(nearPoint(transform3D({}, cameraMatrix(-PI / 2, 0, 9)), {0, 0, 9}), "camera origin");
    check(nearPoint(normalize({}), {}), "zero normal");
    std::vector<Point3D> control = {{0, 0, 0}, {1, 2, 0}, {3, 2, 1}, {4, 0, 2}};
    check(nearPoint(bezierCasteljau(control, 0), control.front()) &&
              nearPoint(bezierBernstein(control, 1), control.back()),
          "Bezier endpoints");
    for (int sample = 0; sample <= 100; sample++)
    {
        check(nearPoint(bezierCasteljau(control, sample / 100.0),
                        bezierBernstein(control, sample / 100.0)),
              "Bezier methods agree");
    }
    check(nearPoint(bezierCasteljau({{0, 0, 0}, {2, 2, 0}, {4, 0, 0}}, 0.5), {2, 1, 0}),
          "Casteljau hand example");
    Mesh sphere = createSphere(2, 12);
    for (Point3D vertex : sphere.vertices)
    {
        check(near(dot(vertex, vertex), 4), "sphere radius");
    }
    for (Triangle face : sphere.faces)
    {
        Point3D vertex = sphere.vertices[face.first];
        Vector3D normal = cross(subtract(sphere.vertices[face.second], vertex),
                                subtract(sphere.vertices[face.third], vertex));
        check(dot(normal, vertex) > -EPS, "sphere outward winding");
    }
    check(!createCylinder(1, 2, 12).faces.empty() && !createCone(1, 2, 12).faces.empty(),
          "cylinder cone mesh");
}
void testRendererAndGame()
{
    Color red = {255, 0, 0}, blue = {0, 0, 255};
    check(isBackFace({0, 0, 4}, {0, 0, 1}, true) && !isBackFace({0, 0, 4}, {0, 0, -1}, true),
          "backface sign");
    check(near(shadeLambert({0, 0, 1}, {0, 0, 1}), 1) &&
              near(shadeLambert({0, 0, -1}, {0, 0, 1}), 0.18),
          "Lambert limits");
    double intensities[3] = {0.2, 0.6, 1}, weights[3] = {0.2, 0.3, 0.5};
    check(near(shadeGouraud(intensities, weights), 0.72), "Gouraud hand interpolation");
    Vector3D normals[3] = {{0, 0, 1}, {0, 0, 1}, {0, 0, 1}};
    check(near(shadePhong(normals, weights, {0, 0, 1}), 1), "Phong normal interpolation");
    auto clipped = clipNearPlane(
        {{{-1, 0, 0.1}, {0, 0, -1}, 0.2}, {{1, 0, 1}, {0, 0, -1}, 0.8}, {{0, 1, 1}, {0, 0, -1}, 1}},
        0.2);
    check(clipped.size() == 4, "near plane produces quad");
    for (RenderVertex vertex : clipped)
    {
        check(vertex.position.z >= 0.2, "near plane no behind points");
    }
    FrameBuffer image(64, 64);
    RenderFace far = testFace(6, 6, 6, blue), close = testFace(2, 2, 2, red);
    drawTriangleZBuffer(image, close, Shading::Lambert, {0, 0, -1}, true, true);
    drawTriangleZBuffer(image, far, Shading::Lambert, {0, 0, -1}, true, true);
    check(sameColor(image.getPixel(20, 20), red) && near(image.depth[20 * 64 + 20], 2),
          "Z-buffer near wins");
    auto original = image.pixels;
    image.clear({});
    drawTriangleZBuffer(image, far, Shading::Lambert, {0, 0, -1}, true, true);
    drawTriangleZBuffer(image, close, Shading::Lambert, {0, 0, -1}, true, true);
    for (size_t index = 0; index < original.size(); index++)
    {
        check(sameColor(original[index], image.pixels[index]), "Z order independent");
    }
    RenderFace crossing = testFace(1, 9, 9, red), other = testFace(5, 5, 5, blue);
    image.clear({});
    drawTriangleZBuffer(image, crossing, Shading::Lambert, {0, 0, -1}, true, true);
    drawTriangleZBuffer(image, other, Shading::Lambert, {0, 0, -1}, true, true);
    std::vector<RenderFace> faces = {crossing, other};
    sortFacesByDepth(faces);
    FrameBuffer painter(64, 64);
    for (RenderFace face : faces)
    {
        drawTriangleZBuffer(painter, face, Shading::Lambert, {0, 0, -1}, false, true);
    }
    int differences = 0;
    for (size_t index = 0; index < image.pixels.size(); index++)
    {
        if (!sameColor(image.pixels[index], painter.pixels[index]))
        {
            differences++;
        }
    }
    check(differences > 0, "Painter intersection limitation reproduced");
    RenderFace degenerate = close;
    degenerate.vertices[1] = degenerate.vertices[0];
    image.clear({});
    drawTriangleZBuffer(image, degenerate, Shading::Phong, {0, 0, -1}, true, true);
    check(countPixels(image, red) == 0, "degenerate skipped");
    RenderFace perspectiveFace = testFace(2, 4, 8, {255, 255, 255});
    image.clear({});
    drawTriangleZBuffer(image, perspectiveFace, Shading::Gouraud, {0, 0, -1}, true, true);
    double lambda1 = 15.5 / 48, lambda2 = 15.5 / 48, lambda0 = 1 - lambda1 - lambda2;
    double inverse = lambda0 / 2 + lambda1 / 4 + lambda2 / 8;
    double expectedIntensity = (lambda0 * 0.2 / 2 + lambda1 * 0.7 / 4 + lambda2 / 8) / inverse;
    check(near(image.depth[23 * 64 + 23], 1 / inverse), "perspective harmonic depth");
    check(sameColor(image.getPixel(23, 23), tint({255, 255, 255}, expectedIntensity)),
          "perspective Gouraud attribute correction");
    Renderer renderer(160, 90);
    Models models;
    models.rebuild(8);
    renderer.view = cameraMatrix(-PI / 2, 0, 6);
    renderer.shading = Shading::Gouraud;
    renderer.begin();
    renderer.submit(models.planet, scale3D(0.25, 0.25, 0.25), {255, 255, 255});
    renderer.flush();
    original = renderer.image.pixels;
    renderer.shading = Shading::Phong;
    renderer.begin();
    renderer.submit(models.planet, scale3D(0.25, 0.25, 0.25), {255, 255, 255});
    renderer.flush();
    differences = 0;
    for (size_t index = 0; index < original.size(); index++)
    {
        if (!sameColor(original[index], renderer.image.pixels[index]))
        {
            differences++;
        }
    }
    check(differences > 10, "Gouraud and Phong differ on same model same light");
    RenderFace material = testFace(2, 2, 2, {255, 180, 60});
    material.faceted = true;
    material.flatIntensity = 0.4;
    image.clear({});
    drawTriangleZBuffer(image, material, Shading::Phong, {0, 0, -1}, true, true);
    check(sameColor(image.getPixel(20, 20), tint(material.color, 0.4)),
          "faceted gameplay material uses Lambert face intensity");
    material.emissive = true;
    image.clear({});
    drawTriangleZBuffer(image, material, Shading::Phong, {0, 0, 1}, true, true);
    check(sameColor(image.getPixel(20, 20), material.color),
          "emissive material keeps RGB brightness");
    check(models.crystal.faces.size() == 8 &&
              models.enemy.vertices.size() != models.ship.vertices.size(),
          "pickup and enemy have distinct geometric silhouettes");
    renderer.begin();
    renderer.view = cameraMatrix(-PI / 2, 0, 6);
    drawGlow(renderer, {}, 1, {255, 190, 30}, 0.5);
    check(renderer.image.getPixel(80, 47).r > 3, "pickup halo adds visible RGB light");
    renderer.begin();
    std::fill(renderer.image.depth.begin(), renderer.image.depth.end(), 1);
    drawGlow(renderer, {}, 1, {255, 190, 30}, 0.5);
    check(sameColor(renderer.image.getPixel(80, 47), {3, 7, 19}), "foreground depth occludes halo");
    check(spheresCollide({}, 1, {1.5, 0, 0}, 1) && !spheresCollide({}, 1, {3, 0, 0}, 1),
          "sphere collision");
    check(segmentHitsSphere({0, -5, 0}, {0, 5, 0}, {}, 0.5), "swept shot avoids tunneling");
    Game game;
    game.start();
    game.spawnTimer = 100;
    game.gateTimer = 100;
    Entity asteroid;
    asteroid.kind = EntityKind::Asteroid;
    asteroid.position = {0, 0, 0};
    game.entities.push_back(asteroid);
    game.update(0.01);
    check(game.health == 80, "asteroid hit");
    game.start();
    game.spawnTimer = 100;
    game.gateTimer = 100;
    Entity enemy;
    enemy.kind = EntityKind::Enemy;
    enemy.position = {0, 4, 0};
    enemy.path = {{0, 4, 0}};
    enemy.health = 1;
    game.entities.push_back(enemy);
    game.shots.push_back({{0, 3, 0}, {0, 3, 0}, false});
    game.update(0.05);
    check(game.score == 100 && game.entities.empty(), "shot enemy kill");
    check(game.wrecks.size() == 1 && game.wrecks[0].position.z < 0, "enemy leaves falling wreck");
    double wreckHeight = game.wrecks[0].position.z;
    game.update(0.05);
    check(game.wrecks[0].position.z < wreckHeight && game.score == 100,
          "wreck falls without extra score");
    game.state = State::Pause;
    wreckHeight = game.wrecks[0].position.z;
    game.update(0.05);
    check(near(game.wrecks[0].position.z, wreckHeight), "pause freezes wreck");
    game.state = State::Playing;
    for (int frame = 0; frame < 25; frame++)
    {
        game.update(0.05);
    }
    check(game.wrecks.empty(), "wreck expires after falling animation");
    game.start();
    game.spawnTimer = 100;
    game.gateTimer = 100;
    asteroid.position = {0, 4, 0};
    game.entities.push_back(asteroid);
    game.shots.push_back({{0, 3, 0}, {0, 3, 0}, false});
    game.update(0.05);
    check(game.entities.empty() && game.wrecks.size() == 1 && game.score == 50,
          "asteroid can be shot down");
    game.start();
    game.level = 3;
    game.bossHealth = 1;
    game.spawnTimer = 100;
    game.gateTimer = 100;
    game.enemyFireTimer = 100;
    game.update(0.01);
    game.shots.push_back({{game.boss.x, game.boss.y - 0.6, game.boss.z}, {}, false});
    game.update(0.02);
    check(game.bossHealth == 0 && game.wrecks.size() == 1 && game.state == State::Playing,
          "boss falls before victory");
    game.score = 0;
    for (int frame = 0; frame < 26; frame++)
    {
        game.update(0.05);
    }
    check(game.state == State::Victory && game.wrecks.empty(),
          "victory after boss falling animation");
    game.start();
    game.levelTime = 24.99;
    game.update(0.02);
    check(game.level == 2, "level 1 to 2");
    game.levelTime = 24.99;
    game.update(0.02);
    check(game.level == 3, "level 2 to boss");
    game.bossHealth = 0;
    game.update(0.01);
    check(game.state == State::Victory, "victory");
    game.start();
    game.health = 0;
    game.update(0.01);
    check(game.state == State::GameOver, "game over");
    game.start();
    check(game.health == 100 && game.score == 0 && game.level == 1 && game.shots.empty(),
          "restart reset");
    game.state = State::Pause;
    game.update(0.05);
    check(game.time == 0, "pause freezes time");
}
int main()
{
    try
    {
        test2D();
        test3DAndCurves();
        testRendererAndGame();
        std::cout << "PASS " << checks << " checks\n";
        return 0;
    }
    catch (const std::exception &error)
    {
        std::cerr << "FAIL after " << checks << " checks: " << error.what() << "\n";
        return 1;
    }
}
