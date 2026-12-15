#include "AlgorithmLab.h"
#include <sstream>
#include <iomanip>
void AlgorithmLab::key(unsigned char key)
{
    if (key >= '1' && key <= '4')
    {
        group = key - '0';
        example = 0;
    }
    if (key == '\t')
    {
        example = (example + 1) % 7;
    }
    if (key == 'x')
    {
        angleX += 0.15;
    }
    if (key == 'y')
    {
        angleY += 0.15;
    }
    if (key == 'z')
    {
        angleZ += 0.15;
    }
    if (key == 'q')
    {
        cameraDistance = std::max(3.0, cameraDistance - 0.5);
    }
    if (key == 'e')
    {
        cameraDistance = std::min(25.0, cameraDistance + 0.5);
    }
    if (key == '=')
    {
        size = std::min(2.5, size + 0.1);
    }
    if (key == '_')
    {
        size = std::max(0.2, size - 0.1);
    }
    if (key == '[')
    {
        t = std::max(0.0, t - 0.02);
    }
    if (key == ']')
    {
        t = std::min(1.0, t + 0.02);
    }
    if (key == 'c')
    {
        bernstein = !bernstein;
    }
    if (key >= '5' && key <= '8')
    {
        selectedPoint = key - '5';
    }
    if (key == 'a')
    {
        control[selectedPoint].x -= 0.2;
    }
    if (key == 'd')
    {
        control[selectedPoint].x += 0.2;
    }
    if (key == 'w')
    {
        control[selectedPoint].z += 0.2;
    }
    if (key == 's')
    {
        control[selectedPoint].z -= 0.2;
    }
}
void drawLab2D(FrameBuffer &image, int example, double time)
{
    Color cyan = {60, 220, 255}, pink = {247, 93, 176}, orange = {255, 181, 67};
    const std::string names[7] = {"BRESENHAM VS MIDPOINT LINE", "BRESENHAM VS MIDPOINT CIRCLE",
                                  "MIDPOINT ELLIPSE",           "COHEN-SUTHERLAND / BINARY",
                                  "SUTHERLAND-HODGMAN",         "SCANLINE / BOUNDARY FILL",
                                  "HOMOGENEOUS 2D TRANSFORM"};
    drawText(image, 24, 104, names[example], cyan, 1);
    if (example < 3)
    {
        FrameBuffer pixels(110, 60);
        pixels.clear({7, 16, 31});
        if (example == 0)
        {
            drawLineBresenham(pixels, 5, 45, 50, 8, cyan);
            drawLineMidpoint(pixels, 60, 45, 105, 8, pink);
        }
        if (example == 1)
        {
            drawCircleBresenham(pixels, 27, 29, 22, cyan);
            drawCircleMidpoint(pixels, 82, 29, 22, pink);
        }
        if (example == 2)
        {
            drawEllipseMidpoint(pixels, 28, 29, 24, 14, cyan);
            drawEllipseMidpoint(pixels, 82, 29, 12, 23, pink);
        }
        int scale = std::min(5, (image.width - 48) / 110);
        for (int y = 0; y < pixels.height; y++)
        {
            for (int x = 0; x < pixels.width; x++)
            {
                for (int dy = 0; dy < scale - 1; dy++)
                {
                    for (int dx = 0; dx < scale - 1; dx++)
                    {
                        image.putPixel(24 + x * scale + dx, 135 + y * scale + dy,
                                       pixels.getPixel(x, y));
                    }
                }
            }
        }
    }
    else if (example == 3 || example == 4)
    {
        Rect window = {140, 170, 440, 330};
        drawPanel(image, 140, 170, 300, 160, {7, 19, 33});
        if (example == 3)
        {
            for (int index = 0; index < 9; index++)
            {
                Point2D first = {70.0 + index * 60, 135}, second = {460.0 - index * 35, 360};
                drawLineBresenham(image, int(first.x), int(first.y), int(second.x), int(second.y),
                                  {56, 39, 65});
                bool accepted = index % 2 ? clipLineCohenSutherland(first, second, window)
                                          : clipLineBinarySubdivision(first, second, window);
                if (accepted)
                {
                    drawLineBresenham(image, int(first.x), int(first.y), int(second.x),
                                      int(second.y), index % 2 ? cyan : pink);
                }
            }
        }
        else
        {
            std::vector<Point2D> polygon = {{80, 210},  {250, 135}, {500, 230},
                                            {270, 280}, {340, 370}, {110, 310}};
            for (size_t index = 0; index < polygon.size(); index++)
            {
                drawLineBresenham(image, int(polygon[index].x), int(polygon[index].y),
                                  int(polygon[(index + 1) % polygon.size()].x),
                                  int(polygon[(index + 1) % polygon.size()].y), pink);
            }
            fillPolygonScanline(image, clipPolygonSutherlandHodgman(polygon, window),
                                {20, 100, 132});
        }
        drawText(image, 25, 390, "DIM: BEFORE   CYAN/PINK: AFTER   WINDOW 140 170 440 330", orange);
    }
    else if (example == 5)
    {
        fillPolygonScanline(image, {{60, 180}, {250, 160}, {180, 240}, {250, 330}, {60, 300}},
                            cyan);
        drawCircleMidpoint(image, 390, 245, 75, pink);
        boundaryFill(image, 390, 245, {100, 44, 140}, pink);
        drawText(image, 60, 350, "EVEN-ODD SCANLINE", cyan);
        drawText(image, 315, 350, "STACK BOUNDARY FILL", pink);
    }
    else
    {
        Matrix3 matrix = combine2D(scale2D(1.4, 0.8), rotate2D(time * 0.4));
        matrix = combine2D(matrix, translate2D(image.width / 2, image.height / 2 + 30));
        std::vector<Point2D> polygon;
        for (Point2D point : std::vector<Point2D>{{-75, -55}, {75, -55}, {75, 55}, {-75, 55}})
        {
            polygon.push_back(transform2D(point, matrix));
        }
        fillPolygonScanline(image, polygon, {28, 112, 151});
        drawText(image, 25, 365, "Q = P . SCALE . ROTATE . TRANSLATE", orange);
    }
}
void AlgorithmLab::draw(Renderer &renderer, const Models &models, double time)
{
    renderer.view = cameraMatrix(-PI / 2, 0.08, cameraDistance);
    renderer.begin();
    drawStars(renderer.image, time);
    if (group == 1)
    {
        drawLab2D(renderer.image, example, time);
    }
    else
    {
        Matrix4 model = combine3D(scale3D(size, size, size), rotateX(angleX));
        model = combine3D(model, rotateY(angleY));
        model = combine3D(model, rotateZ(angleZ));
        if (group == 2)
        {
            if (example == 1)
            {
                model = combine3D(model, rotateAxis({0, 0, 0}, {1, 1, 1}, time * 0.4));
            }
            if (example == 2)
            {
                model = combine3D(reflect3D(true, false, false), model);
            }
            renderer.submit(models.ship, model, {58, 225, 255});
        }
        if (group == 3 && example == 0)
        {
            Point2D previous;
            bool hasPrevious = false;
            for (int sample = 0; sample <= 100; sample++)
            {
                double parameter = sample / 100.0;
                Point3D curve = bernstein ? bezierBernstein(control, parameter)
                                          : bezierCasteljau(control, parameter);
                Point2D point;
                if (renderer.screen(transform3D(curve, renderer.view), point))
                {
                    if (hasPrevious)
                    {
                        drawLineBresenham(renderer.image, int(previous.x), int(previous.y),
                                          int(point.x), int(point.y), {62, 232, 255});
                    }
                    previous = point;
                    hasPrevious = true;
                }
            }
            for (int index = 0; index < 4; index++)
            {
                Point2D point, next;
                if (renderer.screen(transform3D(control[index], renderer.view), point))
                {
                    drawCircleMidpoint(renderer.image, int(point.x), int(point.y),
                                       index == selectedPoint ? 6 : 4, {255, 171, 83});
                    drawText(renderer.image, int(point.x) + 8, int(point.y),
                             "P" + std::to_string(index), {255, 193, 103});
                    if (index < 3 &&
                        renderer.screen(transform3D(control[index + 1], renderer.view), next))
                    {
                        drawLineBresenham(renderer.image, int(point.x), int(point.y), int(next.x),
                                          int(next.y), {86, 58, 100});
                    }
                }
            }
            Point3D current = bernstein ? bezierBernstein(control, t) : bezierCasteljau(control, t);
            renderer.submit(models.orb, translate3D(current.x, current.y, current.z),
                            {255, 121, 76});
        }
        else if (group == 3)
        {
            Mesh surface;
            if (example == 1)
            {
                surface = createSphere(1.6, models.steps);
            }
            if (example == 2)
            {
                surface = createCylinder(1.1, 2.4, models.steps);
            }
            if (example == 3)
            {
                surface = createCone(1.3, 2.6, models.steps);
            }
            if (example == 4)
            {
                surface = createEllipsoid(2, 1, 1.5, models.steps);
            }
            if (example == 5)
            {
                surface = models.station;
            }
            if (example == 6)
            {
                surface = createRuledSurface({-2, 0, -1}, {2, 0, 1}, {-2, 2, 1}, {2, 2, -1},
                                             models.steps);
            }
            renderer.submit(surface, model, {128, 144, 255});
        }
        if (group == 4)
        {
            Mesh sphere = createSphere(1.5, models.steps);
            if (example % 2 == 0)
            {
                renderer.submit(sphere, model, {106, 182, 255});
            }
            else
            {
                // Tam giác giao nhau: độ sâu trung bình giống nhau, Painter không thể tách che khuất.
                Mesh crossing;
                crossing.vertices = {{-2, -1, -1.5}, {2, 2, -1.5}, {0, 0, 2},
                                     {-2, 2, 1.3},   {2, -1, 1.3}, {0, 0, -2}};
                crossing.faces = {{0, 1, 2}, {3, 4, 5}};
                bool saved = renderer.backface;
                renderer.backface = false;
                renderer.submit(crossing, model, {229, 114, 191});
                renderer.backface = saved;
            }
        }
        renderer.flush();
    }
    FrameBuffer &image = renderer.image;
    drawPanel(image, 12, 12, image.width - 24, 74, {6, 17, 33});
    drawText(image, 24, 24, "ALGORITHM LAB / CHAPTER " + std::to_string(group + 2), {84, 226, 255},
             2);
    std::ostringstream parameters;
    parameters << std::fixed << std::setprecision(2) << "X " << angleX << "  Y " << angleY << "  Z "
               << angleZ << "  SCALE " << size << "  CAMERA " << cameraDistance;
    drawText(image, 24, 49, parameters.str(), {204, 223, 242});
    drawText(image, 24, 66,
             modeName(renderer) + (renderer.backface ? "  CULL ON" : "  CULL OFF") +
                 (renderer.perspective ? "  PERSPECTIVE" : "  ORTHOGRAPHIC"),
             {145, 164, 204});
    if (group == 3)
    {
        const std::string names[7] = {"BEZIER",    "SPHERE",     "CYLINDER",     "CONE",
                                      "ELLIPSOID", "REVOLUTION", "RULED SURFACE"};
        drawText(image, 24, 104,
                 names[example] + "  STEPS " + std::to_string(models.steps) + "  T " +
                     std::to_string(t).substr(0, 4) + (bernstein ? " BERNSTEIN" : " CASTELJAU"),
                 {255, 184, 88});
    }
    if (group == 2)
    {
        drawText(image, 24, 104, "3D TRANSFORMS / TAB: COMPOSED - ARBITRARY AXIS - REFLECTION",
                 {255, 184, 88});
    }
    if (group == 4)
    {
        drawText(image, 24, 104,
                 "LIGHT " + std::to_string(renderer.lightDirection.x).substr(0, 5) +
                     " / H: SHADING V: DEPTH B: CULL I: NORMALS L: LIGHT",
                 {255, 184, 88});
    }
    drawText(image, 24, image.height - 26,
             "1-4: GROUP   TAB: EXAMPLE   X/Y/Z: ROTATE   Q/E: CAMERA   +/-: DETAIL",
             {172, 195, 223});
    drawText(image, 24, image.height - 13,
             "ESC: MENU   O: PROJECTION   C: BEZIER   5-8: POINT   WASD: EDIT   [/]: T",
             {88, 139, 171});
}
