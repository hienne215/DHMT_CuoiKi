#include "Models.h"
void appendMesh(Mesh &target, const Mesh &source, Matrix4 transform)
{
    int offset = int(target.vertices.size());
    for (Point3D point : source.vertices)
    {
        target.vertices.push_back(transform3D(point, transform));
    }
    for (Triangle face : source.faces)
    {
        target.faces.push_back({face.first + offset, face.second + offset, face.third + offset});
    }
}
Mesh createShip(int steps)
{
    Mesh mesh;
    Mesh hull;
    hull.vertices = {
        {0, 1.45, 0}, {-0.34, -0.9, 0}, {0.34, -0.9, 0}, {0, -0.45, 0.28}, {0, -0.45, -0.2}};
    hull.faces = {{0, 1, 3}, {0, 3, 2}, {0, 4, 1}, {0, 2, 4}, {1, 2, 3}, {1, 4, 2}};
    appendMesh(mesh, hull, identity3D());
    appendMesh(mesh, createEllipsoid(0.22, 0.45, 0.30, steps), translate3D(0, 0.05, 0.16));
    Mesh leftWing = createRuledSurface({-0.2, -0.7, 0}, {-1.3, -0.9, -0.12}, {-0.2, 0.5, 0},
                                       {-0.85, -0.35, 0.04}, 1);
    Mesh rightWing = createRuledSurface({0.2, 0.5, 0}, {0.85, -0.35, 0.04}, {0.2, -0.7, 0},
                                        {1.3, -0.9, -0.12}, 1);
    // Đảo winding để pháp tuyến cánh hướng lên, đúng phía camera người chơi.
    for (int index = 0; index < 2; index++)
    {
        std::swap(leftWing.faces[index].second, leftWing.faces[index].third);
        std::swap(rightWing.faces[index].second, rightWing.faces[index].third);
    }
    appendMesh(mesh, leftWing, identity3D());
    appendMesh(mesh, rightWing, identity3D());
    Matrix4 engine = combine3D(rotateX(PI / 2), translate3D(-0.45, -0.45, -0.1));
    appendMesh(mesh, createCylinder(0.16, 0.65, 8), engine);
    engine = combine3D(rotateX(PI / 2), translate3D(0.45, -0.45, -0.1));
    appendMesh(mesh, createCylinder(0.16, 0.65, 8), engine);
    return mesh;
}
/* Tạo vật phẩm bát diện từ 6 đỉnh và 8 tam giác, chương 4 trang 24–26.
 * Không có tham số; trả Mesh khép kín với pháp tuyến hướng ngoài.
 * Dáng nhọn phân biệt vật phẩm với thiên thạch, không cần nhãn chữ.
 */
Mesh createCrystal()
{
    Mesh mesh;
    mesh.vertices = {{0, 0, 0.68}, {0, 0, -0.68}, {-0.38, 0, 0},
                     {0, -0.3, 0}, {0.38, 0, 0},  {0, 0.3, 0}};
    mesh.faces = {{0, 2, 3}, {0, 3, 4}, {0, 4, 5}, {0, 5, 2},
                  {1, 3, 2}, {1, 4, 3}, {1, 5, 4}, {1, 2, 5}};
    return mesh;
}
/* Tạo phi thuyền địch cánh quặp bằng polygon mesh và đối xứng X.
 * Chương 4 trang 7, 24–26; không có tham số, trả Mesh.
 * Hai cánh có winding đối nhau trước phản chiếu để cùng hướng ra ngoài.
 */
Mesh createEnemyShip()
{
    Mesh mesh;
    mesh.vertices = {
        {0, -1.1, 0}, {-0.3, 0.6, 0}, {0.3, 0.6, 0}, {0, 0.25, 0.32}, {0, 0.25, -0.22}};
    mesh.faces = {{0, 3, 1}, {0, 2, 3}, {0, 1, 4}, {0, 4, 2}, {1, 3, 2}, {1, 2, 4}};
    Mesh wing;
    wing.vertices = {
        {0.22, 0.5, 0.1}, {1.25, 0.9, 0.18}, {0.95, -0.65, -0.15}, {0.45, -0.25, -0.05}};
    wing.faces = {{0, 2, 1}, {0, 3, 2}};
    appendMesh(mesh, wing, identity3D());
    for (Triangle &face : wing.faces)
    {
        std::swap(face.second, face.third);
    }
    appendMesh(mesh, wing, reflect3D(true, false, false));
    return mesh;
}
void Models::rebuild(int detail)
{
    steps = std::clamp(detail, 6, 24);
    ship = createShip(steps);
    enemy = createEnemyShip();
    crystal = createCrystal();
    rock = createEllipsoid(0.9, 0.72, 0.8, std::min(steps, 10));
    for (Point3D &point : rock.vertices)
    {
        double factor =
            1 + 0.22 * std::sin(point.x * 17 + point.z * 9) + 0.08 * std::cos(point.y * 13);
        point = multiply(point, factor);
    }
    orb = createSphere(0.28, steps);
    planet = createSphere(4, steps);
    station = createRevolution({{0.4, -0.8}, {1, -0.4}, {0.5, 0}, {1, 0.4}, {0.4, 0.8}}, steps);
    laser = createCone(0.07, 0.8, 6);
    std::vector<Point2D> profile;
    for (int index = 0; index <= 8; index++)
    {
        double angle = 2 * PI * index / 8;
        profile.push_back({2 + 0.2 * std::cos(angle), 0.2 * std::sin(angle)});
    }
    ring = createRevolution(profile, steps);
}
void drawBoss(Renderer &renderer, const Models &models, Point3D position, double time)
{
    Matrix4 base =
        combine3D(scale3D(1.7, 1.7, 1.7), translate3D(position.x, position.y, position.z));
    renderer.submit(models.station, combine3D(rotateY(time * 0.7), base), {179, 88, 255});
    renderer.submit(models.orb, combine3D(scale3D(3, 3, 3), base), {255, 102, 75});
    for (int index = 0; index < 4; index++)
    {
        double angle = time + index * PI / 2;
        Matrix4 part = combine3D(scale3D(0.65, 0.65, 0.65), rotateX(PI));
        part = combine3D(part, translate3D(std::cos(angle) * 2, 0, std::sin(angle) * 2));
        renderer.submit(models.ship,
                        combine3D(part, translate3D(position.x, position.y, position.z)),
                        {229, 63, 130});
    }
}
