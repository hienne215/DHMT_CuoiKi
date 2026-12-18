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

// Chương 4, trang 24–26: mô hình mặt đa giác bằng đỉnh và chỉ số tam giác.
Mesh createPlayer()
{
    Mesh mesh;
    mesh.vertices = {{0, 1.4, 0}, {-1.1, -0.8, 0}, {1.1, -0.8, 0}, {0, -0.4, 0.4}};
    mesh.faces = {{0, 1, 2}, {0, 3, 1}, {0, 2, 3}, {1, 3, 2}};
    return mesh;
}
Mesh createRock()
{
    Mesh mesh;
    mesh.vertices = {{0, 0, 0.8},  {0, 0, -0.7}, {-0.8, 0, 0},
                     {0, -0.7, 0}, {0.7, 0, 0},  {0, 0.9, 0}};
    mesh.faces = {{0, 2, 3}, {0, 3, 4}, {0, 4, 5}, {0, 5, 2},
                  {1, 3, 2}, {1, 4, 3}, {1, 5, 4}, {1, 2, 5}};
    return mesh;
}

// Pipeline basic: model -> camera -> chiếu -> xén cạnh 2D -> Bresenham.
// Không dùng chương 5–6; khung dây cố ý hiện cả cạnh trước và sau.
// Camera nhìn theo +y thế giới; đỉnh sau/gần mắt bị bỏ trước khi chia z.
void drawMesh(FrameBuffer &image, const Mesh &mesh, Matrix4 model, bool perspective, Color color)
{
    Matrix4 view = cameraMatrix(-PI / 2, 0.12, 9);
    for (Triangle face : mesh.faces)
    {
        int indices[3] = {face.first, face.second, face.third};
        for (int edge = 0; edge < 3; edge++)
        {
            Point3D first = transform3D(mesh.vertices[indices[edge]], model);
            Point3D second = transform3D(mesh.vertices[indices[(edge + 1) % 3]], model);
            first = transform3D(first, view);
            second = transform3D(second, view);
            if (first.z < 0.2 || second.z < 0.2)
            {
                continue;
            }
            Point2D start, end;
            if (perspective)
            {
                if (!projectPerspective(first, 520, start) || !projectPerspective(second, 520, end))
                {
                    continue;
                }
            }
            else
            {
                start = projectOrthographic(first);
                end = projectOrthographic(second);
                start.x *= 30;
                start.y *= 30;
                end.x *= 30;
                end.y *= 30;
            }
            start = {image.width / 2.0 + start.x, image.height * 0.56 - start.y};
            end = {image.width / 2.0 + end.x, image.height * 0.56 - end.y};
            Rect window = {0, 0, double(image.width - 1), double(image.height - 1)};
            if (clipLineCohenSutherland(start, end, window))
            {
                drawLineBresenham(image, int(start.x), int(start.y), int(end.x), int(end.y), color);
            }
        }
    }
}

void drawGame(FrameBuffer &image, const Game &game)
{
    image.clear({4, 9, 24});
    for (int index = 0; index < 100; index++)
    {
        image.putPixel(index * 173 % image.width,
                       (index * 79 + int(game.elapsed * 15)) % image.height, {80, 110, 150});
    }
    Mesh ship = createPlayer();
    Mesh rockMesh = createRock();
    drawMesh(image, ship, translate3D(game.player.x, 0, game.player.z), game.perspective,
             {60, 230, 255});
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
        drawMesh(image, rockMesh, model, game.perspective, color);
    }
    Mesh laser;
    laser.vertices = {{0, 0, 0}, {0, 0.8, 0}};
    laser.faces = {{0, 1, 0}};
    for (const Bullet &bullet : game.bullets)
    {
        drawMesh(image, laser, translate3D(bullet.position.x, bullet.position.y, bullet.position.z),
                 game.perspective, {150, 255, 220});
    }

    // Chương 3: Scanline tô các ô máu, Midpoint vẽ tâm ngắm.
    for (int index = 0; index < game.health; index++)
    {
        double x = 20 + index * 36;
        fillPolygonScanline(image, {{x, 40}, {x + 26, 40}, {x + 26, 50}, {x, 50}}, {60, 220, 240});
    }
    drawCircleMidpoint(image, image.width / 2, image.height / 2, 8, {60, 160, 180});
    drawLineMidpoint(image, image.width / 2 - 14, image.height / 2, image.width / 2 + 14,
                     image.height / 2, {60, 160, 180});
}
