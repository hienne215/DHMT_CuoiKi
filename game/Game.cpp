#include "Game.h"
#include <fstream>
void Game::loadScore()
{
    std::ifstream input("highscore.txt");
    input >> highScore;
    highScore = std::max(0, highScore);
}
void Game::saveScore()
{
    if (score > highScore)
    {
        highScore = score;
        std::ofstream output("highscore.txt");
        output << highScore;
    }
}
void Game::start()
{
    state = State::Playing;
    player = {};
    health = 100;
    energy = 100;
    score = 0;
    level = 1;
    bossHealth = 60;
    time = levelTime = spawnTimer = fireTimer = enemyFireTimer = gateTimer = invincible = 0;
    entities.clear();
    shots.clear();
    explosions.clear();
    wrecks.clear();
    std::fill(keys, keys + 256, false);
    random.seed(2026);
}
void Game::finish(State result)
{
    state = result;
    saveScore();
    std::fill(keys, keys + 256, false);
}
void Game::spawn(EntityKind kind)
{
    std::uniform_real_distribution<double> horizontal(-4.8, 4.8), vertical(-2.1, 2.1);
    Entity entity;
    entity.kind = kind;
    entity.position = {horizontal(random), 42, vertical(random)};
    if (kind == EntityKind::Energy)
    {
        entity.radius = 0.4;
    }
    if (kind == EntityKind::Gate)
    {
        entity.radius = 2;
        entity.position.z = 0;
    }
    entity.path = {entity.position,
                   {horizontal(random), 32, vertical(random)},
                   {horizontal(random), 14, vertical(random)},
                   {horizontal(random), -8, vertical(random)}};
    entities.push_back(entity);
}
void Game::update(double dt)
{
    if (state != State::Playing)
    {
        return;
    }
    dt = std::clamp(dt, 0.0, 0.05);
    time += dt;
    levelTime += dt;
    fireTimer -= dt;
    enemyFireTimer -= dt;
    gateTimer -= dt;
    spawnTimer -= dt;
    invincible -= dt;
    double horizontalDirection = 0;
    double verticalDirection = 0;
    if (keys['d'])
    {
        horizontalDirection += 1;
    }
    if (keys['a'])
    {
        horizontalDirection -= 1;
    }
    if (keys['w'])
    {
        verticalDirection += 1;
    }
    if (keys['s'])
    {
        verticalDirection -= 1;
    }
    player.x += horizontalDirection * 5 * dt;
    player.z += verticalDirection * 4 * dt;
    player.x = std::clamp(player.x, -5.3, 5.3);
    player.z = std::clamp(player.z, -2.5, 2.5);
    if (keys[' '] && fireTimer <= 0 && energy > 0)
    {
        shots.push_back({{player.x, 0.9, player.z}, {player.x, 0.9, player.z}, false});
        fireTimer = 0.14;
        energy--;
    }
    if (int(time * 12) != int((time - dt) * 12))
    {
        energy = std::min(100, energy + 1);
    }
    if (spawnTimer <= 0 && int(entities.size()) < objectLimit)
    {
        spawn(level == 1 ? EntityKind::Asteroid : EntityKind::Enemy);
        if (int(time) % 4 == 0)
        {
            spawn(EntityKind::Energy);
        }
        spawnTimer = level == 1 ? 1.1 : 1.7;
    }
    if (gateTimer <= 0)
    {
        spawn(EntityKind::Gate);
        gateTimer = 10;
    }
    for (Entity &entity : entities)
    {
        entity.age += dt;
        if (entity.kind == EntityKind::Enemy || entity.kind == EntityKind::Energy)
        {
            double t = std::min(1.0, entity.age / 8);
            if (bernstein)
            {
                entity.position = bezierBernstein(entity.path, t);
            }
            else
            {
                entity.position = bezierCasteljau(entity.path, t);
            }
        }
        else
        {
            entity.position.y -= dt * 7;
        }
        if (entity.kind == EntityKind::Gate)
        {
            if (std::abs(entity.position.y) < 0.3 &&
                std::hypot(player.x - entity.position.x, player.z - entity.position.z) < 1.7)
            {
                score += 100;
                energy = 100;
                entity.position.y = -20;
            }
        }
        else if (spheresCollide(player, 0.45, entity.position, entity.radius))
        {
            if (entity.kind == EntityKind::Energy)
            {
                energy = 100;
                health = std::min(100, health + 10);
                score += 25;
            }
            else if (invincible <= 0)
            {
                health -= 20;
                invincible = 0.8;
                explosions.push_back({entity.position});
            }
            entity.position.y = -20;
        }
    }
    if (level == 3)
    {
        std::vector<Point3D> control = {{-2, 19, -1}, {4, 20, 2}, {-4, 21, 1}, {2, 19, -1}};
        double t = (std::sin(time * 0.3) + 1) / 2;
        boss = bernstein ? bezierBernstein(control, t) : bezierCasteljau(control, t);
    }
    if (level >= 2 && enemyFireTimer <= 0)
    {
        if (level == 3 && bossHealth > 0)
        {
            shots.push_back({boss, boss, true});
        }
        for (const Entity &entity : entities)
        {
            if (entity.kind == EntityKind::Enemy && entity.position.y > 3)
            {
                shots.push_back({entity.position, entity.position, true});
            }
        }
        enemyFireTimer = 1.5;
    }
    for (Shot &shot : shots)
    {
        shot.previous = shot.position;
        shot.position.y += (shot.hostile ? -17 : 32) * dt;
        if (shot.hostile)
        {
            if (segmentHitsSphere(shot.previous, shot.position, player, 0.6))
            {
                if (invincible <= 0)
                {
                    health -= 10;
                    invincible = 0.5;
                }
                shot.position.y = -30;
            }
        }
        else
        {
            for (Entity &entity : entities)
            {
                if ((entity.kind == EntityKind::Enemy || entity.kind == EntityKind::Asteroid) &&
                    entity.health > 0 &&
                    segmentHitsSphere(shot.previous, shot.position, entity.position,
                                      entity.radius + 0.2))
                {
                    entity.health--;
                    shot.position.y = 80;
                    if (entity.health <= 0)
                    {
                        score += entity.kind == EntityKind::Enemy ? 100 : 50;
                        wrecks.push_back({entity.kind, entity.position});
                        explosions.push_back({entity.position});
                        entity.position.y = -20;
                    }
                    break;
                }
            }
            if (level == 3 && bossHealth > 0 && shot.position.y < 70 &&
                segmentHitsSphere(shot.previous, shot.position, boss, 1.8))
            {
                bossHealth--;
                score += 10;
                shot.position.y = 80;
                explosions.push_back({boss});
                if (bossHealth == 0)
                {
                    wrecks.push_back({EntityKind::Enemy, boss, 0, true});
                }
            }
        }
    }
    for (int index = int(entities.size()) - 1; index >= 0; index--)
    {
        if (entities[index].position.y < -10 || entities[index].health <= 0)
        {
            entities.erase(entities.begin() + index);
        }
    }
    for (int index = int(shots.size()) - 1; index >= 0; index--)
    {
        if (shots[index].position.y < -15 || shots[index].position.y > 60)
        {
            shots.erase(shots.begin() + index);
        }
    }
    for (Wreck &wreck : wrecks)
    {
        wreck.age += dt;
        // Hoạt họa rơi có gia tốc, dùng đơn vị thế giới/giây để thấy rõ khi bị hạ.
        wreck.position.z -= (2 + 9 * wreck.age) * dt;
        wreck.position.y -= 2 * dt;
    }
    for (int index = int(wrecks.size()) - 1; index >= 0; index--)
    {
        if (wrecks[index].age >= 1.2)
        {
            explosions.push_back({wrecks[index].position});
            wrecks.erase(wrecks.begin() + index);
        }
    }
    for (Explosion &explosion : explosions)
    {
        explosion.age += dt;
    }
    for (int index = int(explosions.size()) - 1; index >= 0; index--)
    {
        if (explosions[index].age > 0.6)
        {
            explosions.erase(explosions.begin() + index);
        }
    }
    if (health <= 0)
    {
        finish(State::GameOver);
    }
    else if (level == 3 && bossHealth <= 0 && wrecks.empty())
    {
        finish(State::Victory);
    }
    else if (level < 3 && levelTime >= 25)
    {
        level++;
        levelTime = 0;
        entities.clear();
        shots.clear();
        spawnTimer = 0;
    }
}
void drawWorld(Renderer &renderer, const Game &game, const Models &models)
{
    renderer.submit(models.planet, translate3D(-14, 48, 7), {43, 65, 109});
    renderer.submit(models.station, combine3D(rotateZ(game.time * 0.2), translate3D(13, 48, 4)),
                    {75, 96, 135});
    Matrix4 ship =
        combine3D(rotateY(-game.player.x * 0.04), translate3D(game.player.x, 0, game.player.z));
    renderer.submit(models.ship, ship,
                    game.invincible > 0 ? Color{255, 255, 255} : Color{44, 222, 255});
    for (int engine = 0; engine < 2; engine++)
    {
        double x = game.player.x + (engine == 0 ? -0.45 : 0.45);
        Matrix4 flame = combine3D(scale3D(0.4, 1.7 + 0.3 * std::sin(game.time * 35), 0.4),
                                  translate3D(x, -1.15, game.player.z - 0.1));
        renderer.submit(models.orb, flame, {155, 240, 255}, true);
    }
    for (const Entity &entity : game.entities)
    {
        if (entity.kind == EntityKind::Asteroid)
        {
            Matrix4 tumble = combine3D(rotateX(entity.age * 0.35),
                                       rotateZ(entity.age * 0.5 + entity.position.x));
            tumble = combine3D(
                tumble, translate3D(entity.position.x, entity.position.y, entity.position.z));
            renderer.submit(models.rock, tumble, {193, 175, 153}, false, true);
        }
        if (entity.kind == EntityKind::Energy)
        {
            Point3D center = entity.position;
            center.z += std::sin(game.time * 3) * 0.12;
            Matrix4 crystal =
                combine3D(rotateZ(game.time * 1.8), translate3D(center.x, center.y, center.z));
            renderer.submit(models.crystal, crystal, {255, 216, 45}, false, true);
            for (int spark = 0; spark < 3; spark++)
            {
                double angle = game.time * 2 + spark * 2 * PI / 3;
                Matrix4 sparkle =
                    combine3D(scale3D(0.17, 0.17, 0.17),
                              translate3D(center.x + 0.6 * std::cos(angle), center.y - 0.1,
                                          center.z + 0.75 * std::sin(angle)));
                renderer.submit(models.orb, sparkle, {255, 248, 160}, true);
            }
        }
        if (entity.kind == EntityKind::Enemy)
        {
            Matrix4 enemy =
                combine3D(rotateY(std::sin(entity.age * 2) * 0.18),
                          translate3D(entity.position.x, entity.position.y, entity.position.z));
            renderer.submit(models.enemy, enemy, {255, 58, 49}, false, true);
            Matrix4 cockpit = combine3D(
                scale3D(0.45, 0.8, 0.3),
                translate3D(entity.position.x, entity.position.y - 0.35, entity.position.z + 0.18));
            renderer.submit(models.orb, cockpit, {255, 211, 114}, true);
        }
        if (entity.kind == EntityKind::Gate)
        {
            Matrix4 frame =
                combine3D(rotateX(PI / 2),
                          translate3D(entity.position.x, entity.position.y, entity.position.z));
            renderer.submit(models.ring, frame, {23, 90, 127}, false, true);
            Matrix4 inner = combine3D(scale3D(0.94, 0.94, 0.4), rotateX(PI / 2));
            renderer.submit(
                models.ring,
                combine3D(inner, translate3D(entity.position.x, entity.position.y - 0.12,
                                             entity.position.z)),
                {40, 255, 209}, true);
            for (int beacon = 0; beacon < 8; beacon++)
            {
                double angle = beacon * PI / 4;
                Matrix4 marker = combine3D(scale3D(0.35, 0.35, 0.35),
                                           translate3D(entity.position.x + 2 * std::cos(angle),
                                                       entity.position.y - 0.2,
                                                       entity.position.z + 2 * std::sin(angle)));
                renderer.submit(models.orb, marker, {196, 255, 243}, true);
            }
        }
    }
    for (const Shot &shot : game.shots)
    {
        renderer.submit(models.laser,
                        combine3D(rotateX(-PI / 2),
                                  translate3D(shot.position.x, shot.position.y, shot.position.z)),
                        shot.hostile ? Color{255, 65, 45} : Color{115, 255, 242}, true);
    }
    for (const Explosion &explosion : game.explosions)
    {
        double size = 1 + explosion.age * 6;
        renderer.submit(models.orb,
                        combine3D(scale3D(size, size, size),
                                  translate3D(explosion.position.x, explosion.position.y,
                                              explosion.position.z)),
                        {255, 158, 48}, true);
    }
    for (const Wreck &wreck : game.wrecks)
    {
        Matrix4 model = combine3D(rotateX(wreck.age * 4), rotateY(wreck.age * 3));
        model = combine3D(model, rotateZ(PI + wreck.age * 2));
        model = combine3D(model, translate3D(wreck.position.x, wreck.position.y, wreck.position.z));
        if (wreck.isBoss)
        {
            drawBoss(renderer, models, wreck.position, game.time + wreck.age * 4);
        }
        else
        {
            renderer.submit(wreck.kind == EntityKind::Asteroid ? models.rock : models.enemy, model,
                            {255, 125, 65}, false, true);
        }
        for (int spark = 0; spark < 3; spark++)
        {
            Matrix4 trail =
                combine3D(scale3D(0.5, 0.5, 0.5),
                          translate3D(wreck.position.x + std::sin(wreck.age * 9 + spark) * 0.2,
                                      wreck.position.y, wreck.position.z + spark * 0.35));
            renderer.submit(models.orb, trail, {255, 190, 55});
        }
    }
    if (game.level == 3 && game.bossHealth > 0)
    {
        drawBoss(renderer, models, game.boss, game.time);
    }
}
/* Hiệu ứng hỗ trợ từ framebuffer RGB và phép chiếu, không phải thuật toán slide mới.
 * renderer: đích; position: tâm thế giới; radius: bán kính thế giới dương;
 * color: màu RGB cộng; strength: cường độ 0..1. Không trả về.
 * Chiếu tâm/bán kính, cộng RGB giảm dần ra mép và kiểm depth để tránh xuyên vật.
 * Đây là phần trang trí bổ sung; mô hình vẫn raster bằng các thuật toán chương 3–6.
 */
void drawGlow(Renderer &renderer, Point3D position, double radius, Color color, double strength)
{
    Point3D camera = transform3D(position, renderer.view);
    Point2D center, edge;
    if (!renderer.screen(camera, center))
    {
        return;
    }
    Point3D offset = camera;
    offset.x += radius;
    if (!renderer.screen(offset, edge))
    {
        return;
    }
    double pixels = std::clamp(std::abs(edge.x - center.x), 2.0, 90.0);
    FrameBuffer &image = renderer.image;
    int xmin = std::max(0, int(center.x - pixels)),
        xmax = std::min(image.width - 1, int(center.x + pixels));
    int ymin = std::max(0, int(center.y - pixels)),
        ymax = std::min(image.height - 1, int(center.y + pixels));
    for (int y = ymin; y <= ymax; y++)
    {
        for (int x = xmin; x <= xmax; x++)
        {
            if (image.depth[y * image.width + x] < camera.z - 0.7)
            {
                continue;
            }
            double dx = (x - center.x) / pixels, dy = (y - center.y) / pixels;
            double fade = std::max(0.0, 1 - dx * dx - dy * dy);
            double intensity = fade * fade * strength;
            Color old = image.getPixel(x, y);
            image.putPixel(x, y,
                           {uint8_t(std::min(255.0, old.r + color.r * intensity)),
                            uint8_t(std::min(255.0, old.g + color.g * intensity)),
                            uint8_t(std::min(255.0, old.b + color.b * intensity))});
        }
    }
}
/* Ghi quầng sáng sau raster 3D, trước HUD; không thêm chữ hoặc sửa gameplay.
 * renderer: ảnh đích, game: vị trí hiện tại của vật phẩm/cổng/đạn/tàu.
 * Không trả về; gọi lại phép chiếu CPU và drawGlow, không dùng shader GPU.
 */
void drawWorldEffects(Renderer &renderer, const Game &game)
{
    for (const Entity &entity : game.entities)
    {
        if (entity.kind == EntityKind::Energy)
        {
            drawGlow(renderer, entity.position, 1.1, {255, 174, 20}, 0.3);
        }
        if (entity.kind == EntityKind::Gate)
        {
            for (int beacon = 0; beacon < 8; beacon++)
            {
                double angle = beacon * PI / 4;
                drawGlow(renderer,
                         {entity.position.x + 2 * std::cos(angle), entity.position.y - 0.2,
                          entity.position.z + 2 * std::sin(angle)},
                         0.38, {30, 255, 195}, 0.38);
            }
        }
    }
    for (int engine = 0; engine < 2; engine++)
    {
        drawGlow(renderer,
                 {game.player.x + (engine == 0 ? -0.45 : 0.45), -1.25, game.player.z - 0.1}, 0.35,
                 {50, 180, 255}, 0.4);
    }
    for (const Shot &shot : game.shots)
    {
        drawGlow(renderer, shot.position, 0.2,
                 shot.hostile ? Color{255, 70, 35} : Color{90, 255, 225}, 0.45);
    }
}
