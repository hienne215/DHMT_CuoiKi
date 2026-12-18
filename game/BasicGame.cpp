#include "BasicGame.h"

// Đưa toàn bộ trạng thái về đầu màn; không có chuyển màn hoặc Boss.
void Game::start()
{
    state = State::Playing;
    player = {};
    health = 3;
    score = 0;
    elapsed = spawnTimer = fireTimer = 0;
    asteroids.clear();
    bullets.clear();
    std::fill(keys, keys + 256, false);
    random.seed(2026);
}

// Va chạm bổ sung cho gameplay, không nhận là thuật toán trong slide.
// Lấy điểm trên đoạn đạn gần tâm đá nhất rồi so khoảng cách với bán kính 0.8.
bool bulletHitsRock(Point3D start, Point3D end, Point3D center)
{
    Vector3D direction = subtract(end, start);
    double lengthSquared = dot(direction, direction);
    double t = 0;
    if (lengthSquared > EPS)
    {
        t = dot(subtract(center, start), direction) / lengthSquared;
        t = std::clamp(t, 0.0, 1.0);
    }
    Point3D nearest = add(start, multiply(direction, t));
    Vector3D distance = subtract(nearest, center);
    return dot(distance, distance) <= 0.8 * 0.8;
}

// dt tính bằng giây. Hàm chỉ quản lý di chuyển, đạn, đá và kết thúc màn.
void Game::update(double dt)
{
    if (state != State::Playing)
    {
        return;
    }
    dt = std::clamp(dt, 0.0, 0.05);
    elapsed += dt;
    spawnTimer -= dt;
    fireTimer -= dt;

    if (keys['a'])
    {
        player.x -= 5 * dt;
    }
    if (keys['d'])
    {
        player.x += 5 * dt;
    }
    if (keys['w'])
    {
        player.z += 4 * dt;
    }
    if (keys['s'])
    {
        player.z -= 4 * dt;
    }
    player.x = std::clamp(player.x, -4.5, 4.5);
    player.z = std::clamp(player.z, -2.2, 2.2);

    if (keys[' '] && fireTimer <= 0)
    {
        bullets.push_back({{player.x, 1, player.z}});
        fireTimer = 0.18;
    }
    if (spawnTimer <= 0)
    {
        std::uniform_real_distribution<double> horizontal(-4.5, 4.5);
        std::uniform_real_distribution<double> vertical(-2.2, 2.2);
        asteroids.push_back({{horizontal(random), 32, vertical(random)}});
        spawnTimer = 0.9;
    }

    for (Asteroid &rock : asteroids)
    {
        rock.angle += dt;
        if (rock.falling)
        {
            rock.fallTime += dt;
            rock.position.z -= (2 + 8 * rock.fallTime) * dt;
            rock.position.y -= 2 * dt;
        }
        else
        {
            rock.position.y -= 7 * dt;
            Vector3D distance = subtract(rock.position, player);
            if (dot(distance, distance) < 1.1 * 1.1)
            {
                health--;
                rock.position.y = -20;
            }
        }
    }
    for (Bullet &bullet : bullets)
    {
        Point3D previous = bullet.position;
        bullet.position.y += 30 * dt;
        for (Asteroid &rock : asteroids)
        {
            if (!rock.falling && rock.position.y > -5 &&
                bulletHitsRock(previous, bullet.position, rock.position))
            {
                rock.falling = true;
                score += 10;
                bullet.position.y = 60;
                break;
            }
        }
    }
    for (int index = int(asteroids.size()) - 1; index >= 0; index--)
    {
        if (asteroids[index].position.y < -5 || asteroids[index].fallTime > 1)
        {
            asteroids.erase(asteroids.begin() + index);
        }
    }
    for (int index = int(bullets.size()) - 1; index >= 0; index--)
    {
        if (bullets[index].position.y > 40)
        {
            bullets.erase(bullets.begin() + index);
        }
    }
    if (health <= 0)
    {
        state = State::GameOver;
    }
    else if (elapsed >= 60)
    {
        state = State::Victory;
    }
}

// Chương 4: ghép hộp đa giác vào mesh, chỉ cộng offset chỉ số và tịnh tiến đỉnh.
// center là tâm hộp; size là nửa chiều dài theo từng trục; color là màu RGB.
void addBox(Mesh &mesh, Point3D center, Point3D size, Color color)
{
    int offset = int(mesh.vertices.size());
    Point3D corners[8] = {{-1, -1, -1}, {1, -1, -1}, {1, 1, -1}, {-1, 1, -1},
                          {-1, -1, 1},  {1, -1, 1},  {1, 1, 1},  {-1, 1, 1}};
    for (Point3D point : corners)
    {
        mesh.vertices.push_back({center.x + point.x * size.x, center.y + point.y * size.y,
                                 center.z + point.z * size.z});
    }
    Triangle faces[12] = {{0, 2, 1}, {0, 3, 2}, {4, 5, 6}, {4, 6, 7}, {0, 1, 5}, {0, 5, 4},
                          {1, 2, 6}, {1, 6, 5}, {2, 3, 7}, {2, 7, 6}, {3, 0, 4}, {3, 4, 7}};
    for (Triangle face : faces)
    {
        mesh.faces.push_back({offset + face.first, offset + face.second, offset + face.third});
        mesh.faceColors.push_back(color);
    }
}

// Model low-poly chương 4: thân nhọn, cánh, buồng lái và hai động cơ.
Mesh createPlayer()
{
    Mesh mesh;
    mesh.vertices = {{0, 1.65, 0},        {-0.3, -0.95, 0},    {0.3, -0.95, 0},
                     {0, -0.55, 0.3},     {0, -0.55, -0.2},    {-1.45, -1.0, -0.06},
                     {-0.75, 0.15, 0.02}, {1.45, -1.0, -0.06}, {0.75, 0.15, 0.02}};
    mesh.faces = {{0, 1, 3}, {0, 3, 2}, {0, 4, 1}, {0, 2, 4}, {1, 2, 3},
                  {1, 4, 2}, {1, 5, 6}, {1, 6, 0}, {2, 8, 7}, {2, 0, 8}};
    for (size_t index = 0; index < mesh.faces.size(); index++)
    {
        mesh.faceColors.push_back({45, 190, 220});
    }
    addBox(mesh, {0, 0.1, 0.25}, {0.16, 0.42, 0.12}, {135, 230, 255});
    addBox(mesh, {-0.58, -0.65, -0.07}, {0.18, 0.58, 0.17}, {42, 74, 105});
    addBox(mesh, {0.58, -0.65, -0.07}, {0.18, 0.58, 0.17}, {42, 74, 105});
    return mesh;
}

// Đá 20 mặt tam giác: bảng đỉnh/face cố định, không phải mặt cong chương 5.
Mesh createRock()
{
    Mesh mesh;
    double golden = (1 + std::sqrt(5.0)) / 2;
    mesh.vertices = {{-1, golden, 0}, {1, golden, 0}, {-1, -golden, 0}, {1, -golden, 0},
                     {0, -1, golden}, {0, 1, golden}, {0, -1, -golden}, {0, 1, -golden},
                     {golden, 0, -1}, {golden, 0, 1}, {-golden, 0, -1}, {-golden, 0, 1}};
    for (size_t index = 0; index < mesh.vertices.size(); index++)
    {
        double radius = 0.65 + 0.12 * (index % 3);
        mesh.vertices[index] = multiply(normalize(mesh.vertices[index]), radius);
    }
    mesh.faces = {{0, 11, 5}, {0, 5, 1},  {0, 1, 7},   {0, 7, 10}, {0, 10, 11},
                  {1, 5, 9},  {5, 11, 4}, {11, 10, 2}, {10, 7, 6}, {7, 1, 8},
                  {3, 9, 4},  {3, 4, 2},  {3, 2, 6},   {3, 6, 8},  {3, 8, 9},
                  {4, 9, 5},  {2, 4, 11}, {6, 2, 10},  {8, 6, 7},  {9, 8, 1}};
    return mesh;
}

// Tạo mặt 2D: model -> camera -> chiếu -> xén đa giác chương 3.
void drawMesh(FrameBuffer &image, const Mesh &mesh, Matrix4 model, bool perspective, Color color,
              std::vector<PaintedFace> &faces)
{
    Matrix4 view = cameraMatrix(-PI / 2, 0.12, 9);
    int faceIndex = 0;
    for (Triangle face : mesh.faces)
    {
        int indices[3] = {face.first, face.second, face.third};
        PaintedFace painted;
        bool visible = true;
        for (int index : indices)
        {
            Point3D point = transform3D(mesh.vertices[index], model);
            point = transform3D(point, view);
            if (point.z < 0.2)
            {
                visible = false;
                break;
            }
            Point2D screen;
            if (perspective)
            {
                if (!projectPerspective(point, 520, screen))
                {
                    visible = false;
                    break;
                }
            }
            else
            {
                screen = projectOrthographic(point);
                screen.x *= 30;
                screen.y *= 30;
            }
            painted.depth += point.z / 3;
            painted.polygon.push_back(
                {image.width / 2.0 + screen.x, image.height * 0.56 - screen.y});
        }
        // Ba sắc độ cố định để thấy từng mặt; đây không phải mô hình chiếu sáng.
        double shades[3] = {0.62, 0.82, 1.0};
        Color faceColor = color;
        if (mesh.faceColors.size() == mesh.faces.size())
        {
            faceColor = mesh.faceColors[faceIndex];
        }
        painted.color = tint(faceColor, shades[faceIndex % 3]);
        faceIndex++;
        if (visible)
        {
            Rect window = {0, 0, double(image.width - 1), double(image.height - 1)};
            painted.polygon = clipPolygonSutherlandHodgman(painted.polygon, window);
            if (painted.polygon.size() >= 3)
            {
                faces.push_back(painted);
            }
        }
    }
}

// Hỗ trợ hiển thị: xếp mặt xa trước, gần sau để tô chồng màu.
// Đây là Painter tối giản thuộc chương 6, chỉ giữ bước hỗ trợ này.
// Không có Z-buffer hoặc nội suy tô bóng; mặt giao nhau có thể che sai.
bool fartherFace(const PaintedFace &first, const PaintedFace &second)
{
    return first.depth > second.depth;
}
void paintFaces(FrameBuffer &image, std::vector<PaintedFace> &faces)
{
    std::stable_sort(faces.begin(), faces.end(), fartherFace);
    for (const PaintedFace &face : faces)
    {
        fillPolygonScanline(image, face.polygon, face.color);
        for (size_t edge = 0; edge < face.polygon.size(); edge++)
        {
            Point2D start = face.polygon[edge];
            Point2D end = face.polygon[(edge + 1) % face.polygon.size()];
            drawLineBresenham(image, int(start.x), int(start.y), int(end.x), int(end.y),
                              tint(face.color, 0.94));
        }
    }
}

void drawGame(FrameBuffer &image, const Game &game)
{
    image.clear({4, 9, 24});
    // Nền màu theo hàng pixel; trang trí RGB, không phải shader.
    for (int y = 0; y < image.height; y++)
    {
        int band = std::max(0, 12 - std::abs(y - image.height / 3) / 9);
        Color rowColor = {uint8_t(4 + band / 3), uint8_t(9 + band / 2), uint8_t(24 + band)};
        std::fill(image.pixels.begin() + y * image.width,
                  image.pixels.begin() + (y + 1) * image.width, rowColor);
    }
    for (int index = 0; index < 100; index++)
    {
        image.putPixel(index * 173 % image.width,
                       (index * 79 + int(game.elapsed * 15)) % image.height, {80, 110, 150});
    }
    std::vector<PaintedFace> faces;
    static const Mesh ship = createPlayer();
    static const Mesh rockMesh = createRock();
    drawMesh(image, ship, translate3D(game.player.x, 0, game.player.z), game.perspective,
             {60, 230, 255}, faces);
    // Hai ngọn lửa là hộp kéo dài, co giãn theo thời gian bằng ma trận.
    Mesh flames;
    double length = 0.3 + 0.08 * std::sin(game.elapsed * 40);
    addBox(flames, {-0.58, -1.35, -0.07}, {0.12, length, 0.12}, {65, 220, 255});
    addBox(flames, {0.58, -1.35, -0.07}, {0.12, length, 0.12}, {65, 220, 255});
    drawMesh(image, flames, translate3D(game.player.x, 0, game.player.z), game.perspective,
             {90, 230, 255}, faces);
    for (const Asteroid &rock : game.asteroids)
    {
        Matrix4 rotation = combine3D(rotateX(rock.angle), rotateZ(rock.angle));
        Matrix4 model =
            combine3D(rotation, translate3D(rock.position.x, rock.position.y, rock.position.z));
        Color color = {220, 170, 115};
        if (rock.falling)
        {
            color = {255, 85, 45};
        }
        drawMesh(image, rockMesh, model, game.perspective, color, faces);
        if (rock.falling)
        {
            // Mảnh vỡ dùng lại cùng mesh, thu nhỏ rồi dịch ra khỏi tâm.
            for (int piece = 0; piece < 4; piece++)
            {
                double angle = piece * PI / 2 + rock.angle;
                double spread = rock.fallTime * 2;
                Matrix4 fragment = combine3D(
                    scale3D(0.15, 0.15, 0.15),
                    translate3D(rock.position.x + std::cos(angle) * spread, rock.position.y,
                                rock.position.z + std::sin(angle) * spread));
                drawMesh(image, rockMesh, fragment, game.perspective, {255, 155, 65}, faces);
            }
        }
    }
    Mesh laser;
    laser.vertices = {{-0.06, 0, 0}, {0.06, 0, 0}, {0.035, 0.8, 0}, {-0.035, 0.8, 0}};
    laser.faces = {{0, 1, 2}, {0, 2, 3}};
    for (const Bullet &bullet : game.bullets)
    {
        drawMesh(image, laser, translate3D(bullet.position.x, bullet.position.y, bullet.position.z),
                 game.perspective, {150, 255, 220}, faces);
    }

    paintFaces(image, faces);

    fillPolygonScanline(image, {{12, 12}, {218, 12}, {218, 63}, {12, 63}}, {8, 24, 42});
    drawLineBresenham(image, 12, 12, 218, 12, {25, 125, 165});
    drawLineBresenham(image, 12, 63, 218, 63, {18, 65, 95});
    // Chương 3: Scanline tô các ô máu, Midpoint vẽ tâm ngắm.
    for (int index = 0; index < game.health; index++)
    {
        double x = 20 + index * 36;
        fillPolygonScanline(image, {{x, 40}, {x + 26, 40}, {x + 26, 50}, {x, 50}}, {60, 220, 240});
    }
    Point2D aim = aimPosition(image, game);
    int aimX = int(std::round(aim.x));
    int aimY = int(std::round(aim.y));
    drawCircleMidpoint(image, aimX, aimY, 8, {90, 220, 240});
    drawLineMidpoint(image, aimX - 14, aimY, aimX + 14, aimY, {90, 220, 240});
}

// Chiếu điểm trên đường đạn, cách tàu 12 đơn vị về phía trước.
// Tâm ngắm dùng cùng camera và phép chiếu với mesh, không cộng pixel tùy ý.
Point2D aimPosition(const FrameBuffer &image, const Game &game)
{
    Point3D target = {game.player.x, 12, game.player.z};
    Point3D camera = transform3D(target, cameraMatrix(-PI / 2, 0.12, 9));
    Point2D projected;
    if (game.perspective)
    {
        projectPerspective(camera, 520, projected);
    }
    else
    {
        projected = projectOrthographic(camera);
        projected.x *= 30;
        projected.y *= 30;
    }
    return {image.width / 2.0 + projected.x, image.height * 0.56 - projected.y};
}
