#include "UI.h"
#include <cctype>
void drawText(FrameBuffer &image, int x, int y, const std::string &text, Color color, int scale)
{
    // Font bitmap 5x7 tự lưu, mỗi byte là một cột, bit thấp ở trên.
    static const unsigned char glyphs[36][5] = {
        {126, 17, 17, 17, 126}, {127, 73, 73, 73, 54}, {62, 65, 65, 65, 34},  {127, 65, 65, 34, 28},
        {127, 73, 73, 73, 65},  {127, 9, 9, 9, 1},     {62, 65, 73, 73, 122}, {127, 8, 8, 8, 127},
        {0, 65, 127, 65, 0},    {32, 64, 65, 63, 1},   {127, 8, 20, 34, 65},  {127, 64, 64, 64, 64},
        {127, 2, 12, 2, 127},   {127, 4, 8, 16, 127},  {62, 65, 65, 65, 62},  {127, 9, 9, 9, 6},
        {62, 65, 81, 33, 94},   {127, 9, 25, 41, 70},  {70, 73, 73, 73, 49},  {1, 1, 127, 1, 1},
        {63, 64, 64, 64, 63},   {31, 32, 64, 32, 31},  {63, 64, 56, 64, 63},  {99, 20, 8, 20, 99},
        {7, 8, 112, 8, 7},      {97, 81, 73, 69, 67},  {62, 81, 73, 69, 62},  {0, 66, 127, 64, 0},
        {98, 81, 73, 73, 70},   {34, 65, 73, 73, 54},  {24, 20, 18, 127, 16}, {39, 69, 69, 69, 57},
        {60, 74, 73, 73, 48},   {1, 113, 9, 5, 3},     {54, 73, 73, 73, 54},  {6, 73, 73, 41, 30}};
    int origin = x;
    for (unsigned char character : text)
    {
        character = uint8_t(std::toupper(character));
        if (character == '\n')
        {
            y += 10 * scale;
            x = origin;
            continue;
        }
        int index = character >= 'A' && character <= 'Z'   ? character - 'A'
                    : character >= '0' && character <= '9' ? 26 + character - '0'
                                                           : -1;
        for (int column = 0; column < 5; column++)
        {
            for (int row = 0; row < 7; row++)
            {
                bool on = index >= 0 ? ((glyphs[index][column] >> row) & 1) : false;
                if (character == '-')
                {
                    on = row == 3;
                }
                if (character == '.')
                {
                    on = row == 6 && column == 2;
                }
                if (character == ':')
                {
                    on = (row == 2 || row == 5) && column == 2;
                }
                if (character == '>')
                {
                    on = column == 3 - std::abs(row - 3);
                }
                if (character == '+')
                {
                    on = row == 3 || column == 2;
                }
                if (character == '/')
                {
                    on = column == 4 - row * 4 / 7;
                }
                if (on)
                {
                    for (int dy = 0; dy < scale; dy++)
                    {
                        for (int dx = 0; dx < scale; dx++)
                        {
                            image.putPixel(x + column * scale + dx, y + row * scale + dy, color);
                        }
                    }
                }
            }
        }
        x += 6 * scale;
    }
}
void drawPanel(FrameBuffer &image, int x, int y, int width, int height, Color color)
{
    fillPolygonScanline(image,
                        {{double(x), double(y)},
                         {double(x + width), double(y)},
                         {double(x + width), double(y + height)},
                         {double(x), double(y + height)}},
                        color);
    drawLineBresenham(image, x, y, x + width, y, {33, 100, 130});
    drawLineBresenham(image, x, y, x, y + height, {33, 100, 130});
    drawLineBresenham(image, x, y + height, x + width, y + height, {18, 48, 80});
    drawLineBresenham(image, x + width, y, x + width, y + height, {18, 48, 80});
}
void drawStars(FrameBuffer &image, double time)
{
    for (int index = 0; index < 180; index++)
    {
        int x = (index * 179 + index * index * 7) % image.width;
        int y = (int(index * 83 + time * (8 + index % 23))) % image.height;
        int brightness = 60 + index % 130;
        image.putPixel(x, y,
                       {uint8_t(brightness / 2), uint8_t(brightness * 0.7), uint8_t(brightness)});
        if (index % 13 == 0)
        {
            image.putPixel(x, y + 1, {80, 125, 185});
        }
    }
}
std::string modeName(const Renderer &renderer)
{
    std::string visibility = renderer.visibility == Visibility::Wireframe ? "WIREFRAME"
                             : renderer.visibility == Visibility::Painter ? "PAINTER"
                                                                          : "Z-BUFFER";
    return visibility + " / " +
           (renderer.shading == Shading::Lambert   ? "LAMBERT"
            : renderer.shading == Shading::Gouraud ? "GOURAUD"
                                                   : "PHONG");
}
void drawHUD(Renderer &renderer, const Game &game, double fps)
{
    FrameBuffer &image = renderer.image;
    Color cyan = {68, 225, 255}, white = {216, 237, 255};
    drawPanel(image, 16, 14, 210, 64, {7, 18, 36});
    drawText(image, 27, 24, "HULL", white);
    drawText(image, 27, 47, "ENERGY", white);
    fillPolygonScanline(
        image, {{82, 23}, {82.0 + game.health * 1.3, 23}, {82.0 + game.health * 1.3, 33}, {82, 33}},
        game.health < 30 ? Color{255, 65, 90} : cyan);
    fillPolygonScanline(
        image, {{82, 46}, {82.0 + game.energy * 1.3, 46}, {82.0 + game.energy * 1.3, 56}, {82, 56}},
        {162, 101, 255});
    drawText(image, image.width - 210, 22, "SCORE " + std::to_string(game.score), white, 2);
    drawText(image, image.width - 210, 45, "SECTOR 0" + std::to_string(game.level) + " / 03", cyan);
    std::string names[3] = {"ASTEROID FIELD", "ENEMY ATTACK", "FINAL BOSS"};
    drawText(image, 20, image.height - 35, names[game.level - 1], white);
    drawText(image, 20, image.height - 19, modeName(renderer) + "  FPS " + std::to_string(int(fps)),
             cyan);
    int centerX = image.width / 2, centerY = image.height / 2;
    drawLineMidpoint(image, centerX - 9, centerY, centerX - 3, centerY, cyan);
    drawLineMidpoint(image, centerX + 3, centerY, centerX + 9, centerY, cyan);
    drawLineMidpoint(image, centerX, centerY - 9, centerX, centerY - 3, cyan);
    drawEllipseMidpoint(image, centerX, centerY, 2, 2, cyan);
    int radarX = image.width - 65, radarY = image.height - 72;
    drawCircleMidpoint(image, radarX, radarY, 44, {21, 88, 109});
    drawCircleBresenham(image, radarX, radarY, 25, {18, 49, 71});
    Matrix3 matrix = combine2D(rotate2D(game.time), translate2D(radarX, radarY));
    Point2D sweep = transform2D({43, 0}, matrix);
    drawLineBresenham(image, radarX, radarY, int(sweep.x), int(sweep.y), cyan);
    for (const Entity &entity : game.entities)
    {
        Point2D point = {radarX + (entity.position.x - game.player.x) * 5,
                         radarY - entity.position.y};
        Point2D start = {double(radarX), double(radarY)}, end = point;
        if (clipLineCohenSutherland(start, end,
                                    {double(radarX - 30), double(radarY - 36), double(radarX + 30),
                                     double(radarY + 36)}) &&
            regionCode(point, {double(radarX - 30), double(radarY - 36), double(radarX + 30),
                               double(radarY + 36)}) == 0)
        {
            drawCircleMidpoint(image, int(point.x), int(point.y), 2,
                               entity.kind == EntityKind::Energy     ? Color{255, 232, 76}
                               : entity.kind == EntityKind::Gate     ? Color{87, 255, 176}
                               : entity.kind == EntityKind::Asteroid ? Color{255, 157, 76}
                                                                     : Color{255, 86, 105});
        }
    }
    if (game.level == 3)
    {
        drawPanel(image, centerX - 120, 72, 240, 20, {19, 12, 35});
        fillPolygonScanline(image,
                            {{double(centerX - 115), 77},
                             {centerX - 115 + 230.0 * std::max(0, game.bossHealth) / 60, 77},
                             {centerX - 115 + 230.0 * std::max(0, game.bossHealth) / 60, 87},
                             {double(centerX - 115), 87}},
                            {221, 71, 157});
    }
    if (game.state != State::Playing)
    {
        drawPanel(image, centerX - 160, centerY - 44, 320, 94, {7, 15, 32});
        std::string label = game.state == State::Pause     ? "PAUSED"
                            : game.state == State::Victory ? "MISSION COMPLETE"
                                                           : "SIGNAL LOST";
        drawText(image, centerX - 140, centerY - 25, label, cyan, 2);
        drawText(image, centerX - 140, centerY + 12, "ENTER: RESTART   ESC: MENU", white);
        if (game.state == State::Pause)
        {
            drawText(image, centerX - 140, centerY + 29, "P: RESUME", white);
        }
    }
}
void drawMenu(Renderer &renderer, const Game &game)
{
    FrameBuffer &image = renderer.image;
    Color cyan = {67, 226, 255}, white = {200, 219, 239};
    drawText(image, 34, 36, "SPACE", white, 4);
    drawText(image, 34, 77, "ODYSSEY 3D", cyan, 3);
    drawText(image, 36, 111, "A SOFTWARE RENDERED JOURNEY", {132, 144, 181});
    if (game.state == State::Menu)
    {
        const std::string options[5] = {"START GAME", "ALGORITHM LAB", "CONTROLS", "HIGH SCORE",
                                        "EXIT"};
        for (int index = 0; index < 5; index++)
        {
            if (index == game.menuChoice)
            {
                drawPanel(image, 30, 153 + index * 38, 238, 30, {12, 42, 65});
            }
            drawText(image, 42, 163 + index * 38,
                     (index == game.menuChoice ? "> " : "  ") + options[index],
                     index == game.menuChoice ? cyan : white, 2);
        }
        drawText(image, 35, image.height - 35, "W/S: SELECT   ENTER: CONFIRM", white);
    }
    else if (game.state == State::Controls)
    {
        drawPanel(image, 30, 150, image.width - 60, 230, {7, 18, 35});
        drawText(image, 45, 165,
                 "WASD / ARROWS: MOVE     SPACE: FIRE\nP: PAUSE   ESC: MENU   ENTER: RESTART\nV: "
                 "WIREFRAME / PAINTER / Z-BUFFER\nH: LAMBERT / GOURAUD / PHONG\nB: BACK-FACE   O: "
                 "PROJECTION\nR: INTERNAL RESOLUTION   +/-: DETAIL\nJ/K: OBJECT LIMIT   C: BEZIER "
                 "METHOD\nLAB: 1-4 GROUPS   TAB: EXAMPLE\nX/Y/Z: ROTATE   Q/E: CAMERA\nI: NORMALS  "
                 " L: LIGHT\nCURVE LAB: 5-8 SELECT POINT, WASD EDIT\nBRACKETS: PARAMETER T",
                 white, 1);
    }
    else
    {
        drawPanel(image, 30, 160, 270, 110, {7, 18, 35});
        drawText(image, 45, 180, "HIGH SCORE", cyan, 2);
        drawText(image, 45, 220, std::to_string(game.highScore), white, 3);
    }
    drawText(image, 35, image.height - 16, "COMPUTER GRAPHICS / CHAPTERS 1 - 6 / CPU",
             {76, 113, 145});
}
