#include "Renderer.h"
Renderer::Renderer(int width, int height) : image(width, height)
{
    focal = width * 0.65;
}
void Renderer::begin()
{
    image.clear({3, 7, 19});
    faces.clear();
    normalLines.clear();
    Point3D cameraOrigin = transform3D({}, view);
    Point3D transformedLight = transform3D(lightDirection, view);
    cameraLight = normalize(subtract(transformedLight, cameraOrigin));
}
bool Renderer::screen(Point3D cameraPoint, Point2D &point) const
{
    if (cameraPoint.z < nearPlane)
    {
        return false;
    }
    if (perspective)
    {
        if (!projectPerspective(cameraPoint, focal, point))
        {
            return false;
        }
    }
    else
    {
        point = projectOrthographic(cameraPoint);
        point.x *= orthoScale;
        point.y *= orthoScale;
    }
    point = {image.width * 0.5 + point.x, image.height * 0.53 - point.y};
    return true;
}
void Renderer::submit(const Mesh &mesh, Matrix4 model, Color color, bool emissive, bool faceted)
{
    std::vector<Point3D> world;
    for (Point3D point : mesh.vertices)
    {
        world.push_back(transform3D(point, model));
    }
    Vector3D axisX = {model.value[0][0], model.value[0][1], model.value[0][2]};
    Vector3D axisY = {model.value[1][0], model.value[1][1], model.value[1][2]};
    Vector3D axisZ = {model.value[2][0], model.value[2][1], model.value[2][2]};
    double orientation = dot(cross(axisX, axisY), axisZ) < 0 ? -1 : 1;
    std::vector<Vector3D> vertexNormals(world.size());
    for (Triangle face : mesh.faces)
    {
        Vector3D edgeAB = subtract(world[face.second], world[face.first]);
        Vector3D edgeAC = subtract(world[face.third], world[face.first]);
        Vector3D normal = normalize(cross(edgeAB, edgeAC));
        normal = multiply(normal, orientation);
        vertexNormals[face.first] = add(vertexNormals[face.first], normal);
        vertexNormals[face.second] = add(vertexNormals[face.second], normal);
        vertexNormals[face.third] = add(vertexNormals[face.third], normal);
    }
    // Ghép pháp tuyến tại đường nối u=0,2pi và các cực trùng nhau của mặt tham số.
    for (size_t first = 0; first < world.size(); first++)
    {
        Vector3D normal = vertexNormals[first];
        for (size_t second = first + 1; second < world.size(); second++)
        {
            if (dot(subtract(world[first], world[second]), subtract(world[first], world[second])) <
                1e-14)
            {
                normal = add(normal, vertexNormals[second]);
            }
        }
        for (size_t second = first + 1; second < world.size(); second++)
        {
            if (dot(subtract(world[first], world[second]), subtract(world[first], world[second])) <
                1e-14)
            {
                vertexNormals[second] = {};
            }
        }
        vertexNormals[first] = normal;
    }
    for (size_t first = 0; first < world.size(); first++)
    {
        if (dot(vertexNormals[first], vertexNormals[first]) < EPS)
        {
            for (size_t second = 0; second < first; second++)
            {
                if (dot(subtract(world[first], world[second]),
                        subtract(world[first], world[second])) < 1e-14)
                {
                    vertexNormals[first] = vertexNormals[second];
                    break;
                }
            }
        }
    }
    Point3D cameraOrigin = transform3D({}, view);
    for (Triangle triangle : mesh.faces)
    {
        int indices[3] = {triangle.first, triangle.second, triangle.third};
        Vector3D edgeAB = subtract(world[indices[1]], world[indices[0]]);
        Vector3D edgeAC = subtract(world[indices[2]], world[indices[0]]);
        Vector3D worldNormal = normalize(cross(edgeAB, edgeAC));
        worldNormal = multiply(worldNormal, orientation);
        if (dot(worldNormal, worldNormal) < EPS)
        {
            continue;
        }
        Vector3D normal = subtract(transform3D(worldNormal, view), cameraOrigin);
        std::vector<RenderVertex> polygon;
        for (int index : indices)
        {
            Vector3D vertexNormal = normalize(
                subtract(transform3D(normalize(vertexNormals[index]), view), cameraOrigin));
            polygon.push_back({transform3D(world[index], view), vertexNormal,
                               shadeLambert(vertexNormal, cameraLight)});
        }
        if (backface && isBackFace(polygon[0].position, normal, perspective))
        {
            continue;
        }
        polygon = clipNearPlane(polygon, nearPlane);
        for (size_t index = 1; index + 1 < polygon.size(); index++)
        {
            RenderVertex clipped[3] = {polygon[0], polygon[index], polygon[index + 1]};
            RenderFace face;
            face.color = color;
            face.flatIntensity = shadeLambert(normal, cameraLight);
            face.emissive = emissive;
            face.faceted = faceted;
            bool valid = true;
            for (int vertex = 0; vertex < 3; vertex++)
            {
                Point2D point;
                if (!screen(clipped[vertex].position, point))
                {
                    valid = false;
                    break;
                }
                face.vertices[vertex] = {point.x, point.y, clipped[vertex].position.z,
                                         clipped[vertex].normal, clipped[vertex].intensity};
                face.depth += clipped[vertex].position.z / 3;
            }
            if (valid)
            {
                faces.push_back(face);
            }
        }
    }
    if (normals)
    {
        for (size_t index = 0; index < world.size(); index += 3)
        {
            Point2D first, second;
            if (screen(transform3D(world[index], view), first) &&
                screen(transform3D(
                           add(world[index], multiply(normalize(vertexNormals[index]), 0.4)), view),
                       second))
            {
                if (clipLineCohenSutherland(
                        first, second, {0, 0, double(image.width - 1), double(image.height - 1)}))
                {
                    normalLines.push_back(first);
                    normalLines.push_back(second);
                }
            }
        }
    }
}
void Renderer::flush()
{
    if (visibility == Visibility::Painter)
    {
        sortFacesByDepth(faces);
    }
    for (const RenderFace &face : faces)
    {
        if (visibility != Visibility::Wireframe)
        {
            drawTriangleZBuffer(image, face, shading, cameraLight,
                                visibility == Visibility::ZBuffer, perspective);
        }
        else
        {
            for (int edge = 0; edge < 3; edge++)
            {
                ScreenVertex start = face.vertices[edge], end = face.vertices[(edge + 1) % 3];
                Point2D first = {start.x, start.y}, second = {end.x, end.y};
                if (clipLineCohenSutherland(
                        first, second, {0, 0, double(image.width - 1), double(image.height - 1)}))
                {
                    drawLineBresenham(image, int(first.x), int(first.y), int(second.x),
                                      int(second.y), face.color);
                }
            }
        }
    }
    for (size_t index = 0; index + 1 < normalLines.size(); index += 2)
    {
        drawLineBresenham(image, int(normalLines[index].x), int(normalLines[index].y),
                          int(normalLines[index + 1].x), int(normalLines[index + 1].y),
                          {255, 182, 70});
    }
}
