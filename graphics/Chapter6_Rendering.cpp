#include "Chapter6_Rendering.h"
/*
 * Tên thuật toán: isBackFace — Nhận biết mặt quay lưng.
 * Chương: 6.
 * Trang slide: 11–13.
 *
 * Mục đích: Nhận biết mặt quay lưng.
 * Tham số đầu vào:
 * - Point3D point: Điểm/vector trong không gian đang xét
 * - Vector3D normal: Pháp tuyến mặt/đỉnh; được chuẩn hóa khi tính ánh sáng
 * - bool perspective: true: phối cảnh; false: trực giao
 * Giá trị trả về: bool; xem công thức và điều kiện bên dưới.
 * Công thức sử dụng: N.V<=0 loại, V hướng từ mặt về mắt.
 * Ý tưởng:
 * Bước 1: Chọn view phối cảnh/trực giao.
 * Bước 2: dot với normal.
 * Bước 3: Trả kết quả hoặc ghi dữ liệu đích.
 * Ứng dụng trong game: Renderer.
 * Điều kiện và trường hợp đặc biệt: Normal đã chuyển từ world, không cross trực tiếp trong hệ camera trái.
 */
bool isBackFace(Point3D point, Vector3D normal, bool perspective)
{
    Vector3D view = perspective ? multiply(point, -1) : Vector3D{0, 0, -1};
    return dot(normal, view) <= 0;
}
/*
 * Tên thuật toán: shadeLambert — Cường độ phản xạ khuếch tán.
 * Chương: 6.
 * Trang slide: 24–27.
 *
 * Mục đích: Cường độ phản xạ khuếch tán.
 * Tham số đầu vào:
 * - Vector3D normal: Pháp tuyến mặt/đỉnh; được chuẩn hóa khi tính ánh sáng
 * - Vector3D lightDirection: Vector hướng từ bề mặt về nguồn sáng định hướng
 * Giá trị trả về: double; xem công thức và điều kiện bên dưới.
 * Công thức sử dụng: I=0.18+0.82*max(0,N.L).
 * Ý tưởng:
 * Bước 1: Chuẩn hóa N,L.
 * Bước 2: dot; cộng môi trường trang 25.
 * Bước 3: Trả kết quả hoặc ghi dữ liệu đích.
 * Ứng dụng trong game: Mọi chế độ bóng.
 * Điều kiện và trường hợp đặc biệt: Không có phản xạ gương; N=0 cho mức ambient.
 */
double shadeLambert(Vector3D normal, Vector3D lightDirection)
{
    // Ia*ka=0.18; Is*kd=0.82. Môi trường có trong slide trang 25.
    return 0.18 + 0.82 * std::max(0.0, dot(normalize(normal), normalize(lightDirection)));
}
/*
 * Tên thuật toán: shadeGouraud — Nội suy cường độ đỉnh.
 * Chương: 6.
 * Trang slide: 28–31.
 *
 * Mục đích: Nội suy cường độ đỉnh.
 * Tham số đầu vào:
 * - const double intensities[3]: Mảng 3 cường độ đỉnh, thường [0,1]
 * - const double weights[3]: Mảng 3 trọng số tổng bằng 1, đã chỉnh phối cảnh nếu cần
 * Giá trị trả về: double; xem công thức và điều kiện bên dưới.
 * Công thức sử dụng: I=Σ wi Ii.
 * Ý tưởng:
 * Bước 1: Nhân ba cường độ với ba trọng số.
 * Bước 2: Áp dụng công thức lên các phần tử đầu vào.
 * Bước 3: Trả kết quả hoặc ghi dữ liệu đích.
 * Ứng dụng trong game: Gouraud pixel.
 * Điều kiện và trường hợp đặc biệt: weights đã hiệu chỉnh phối cảnh ở raster.
 */
double shadeGouraud(const double intensities[3], const double weights[3])
{
    return weights[0] * intensities[0] + weights[1] * intensities[1] + weights[2] * intensities[2];
}
/*
 * Tên thuật toán: shadePhong — Nội suy pháp tuyến rồi tính ánh sáng.
 * Chương: 6.
 * Trang slide: 32–33.
 *
 * Mục đích: Nội suy pháp tuyến rồi tính ánh sáng.
 * Tham số đầu vào:
 * - const Vector3D normals[3]: Mảng 3 pháp tuyến đỉnh
 * - const double weights[3]: Mảng 3 trọng số tổng bằng 1, đã chỉnh phối cảnh nếu cần
 * - Vector3D lightDirection: Vector hướng từ bề mặt về nguồn sáng định hướng
 * Giá trị trả về: double; xem công thức và điều kiện bên dưới.
 * Công thức sử dụng: N=normalize(Σ wi Ni); I=Lambert(N,L).
 * Ý tưởng:
 * Bước 1: Cộng normal có trọng số.
 * Bước 2: chuẩn hóa; tính I.
 * Bước 3: Trả kết quả hoặc ghi dữ liệu đích.
 * Ứng dụng trong game: Phong pixel.
 * Điều kiện và trường hợp đặc biệt: Phân biệt shading Phong với reflection model Phong.
 */
double shadePhong(const Vector3D normals[3], const double weights[3], Vector3D lightDirection)
{
    Vector3D normal;
    for (int index = 0; index < 3; index++)
    {
        normal = add(normal, multiply(normals[index], weights[index]));
    }
    return shadeLambert(normalize(normal), lightDirection);
}
/*
 * Tên thuật toán: fartherFace — So sánh hai mặt theo độ sâu trung bình.
 * Chương: 6.
 * Trang slide: 14–16.
 *
 * Mục đích: So sánh hai mặt theo độ sâu trung bình.
 * Tham số đầu vào:
 * - const RenderFace& first: Toán hạng/điểm đầu; với ma trận là biến đổi thực hiện trước
 * - const RenderFace& second: Toán hạng/điểm thứ hai; với ma trận là biến đổi thực hiện sau
 * Giá trị trả về: bool; xem công thức và điều kiện bên dưới.
 * Công thức sử dụng: first.depth>second.depth.
 * Ý tưởng:
 * Bước 1: So một giá trị.
 * Bước 2: Áp dụng công thức lên các phần tử đầu vào.
 * Bước 3: Trả kết quả hoặc ghi dữ liệu đích.
 * Ứng dụng trong game: sortFacesByDepth.
 * Điều kiện và trường hợp đặc biệt: Comparator chặt; bằng nhau giữ thứ tự stable_sort.
 */
bool fartherFace(const RenderFace &first, const RenderFace &second)
{
    return first.depth > second.depth;
}
/*
 * Tên thuật toán: sortFacesByDepth — Sắp tam giác xa đến gần.
 * Chương: 6.
 * Trang slide: 14–16.
 *
 * Mục đích: Sắp tam giác xa đến gần.
 * Tham số đầu vào:
 * - std::vector<RenderFace>& faces: Danh sách tam giác màn hình, bị sắp xếp tại chỗ
 * Giá trị trả về: Không; cập nhật dữ liệu đích.
 * Công thức sử dụng: depth=(z1+z2+z3)/3.
 * Ý tưởng:
 * Bước 1: stable_sort với comparator giảm dần.
 * Bước 2: Áp dụng công thức lên các phần tử đầu vào.
 * Bước 3: Trả kết quả hoặc ghi dữ liệu đích.
 * Ứng dụng trong game: Painter.
 * Điều kiện và trường hợp đặc biệt: Không giải quyết giao nhau hoặc che khuất tuần hoàn.
 */
void sortFacesByDepth(std::vector<RenderFace> &faces)
{
    std::stable_sort(faces.begin(), faces.end(), fartherFace);
}
/*
 * Tên thuật toán: clipNearPlane — Xén polygon trong hệ camera trước chiếu.
 * Chương: 4.
 * Trang slide: bổ sung kỹ thuật.
 *
 * Mục đích: Xén polygon trong hệ camera trước chiếu.
 * Tham số đầu vào:
 * - const std::vector<RenderVertex>& polygon: Danh sách đỉnh biên có thứ tự; đơn giản, không tự cắt
 * - double nearPlane: Khoảng cách mặt phẳng gần camera, dương, mặc định 0.2
 * Giá trị trả về: std::vector<RenderVertex>; xem công thức và điều kiện bên dưới.
 * Công thức sử dụng: t=(near-zA)/(zB-zA).
 * Ý tưởng:
 * Bước 1: Duyệt cạnh.
 * Bước 2: sinh giao khi đổi phía; nội suy cả normal và intensity.
 * Bước 3: Trả kết quả hoặc ghi dữ liệu đích.
 * Ứng dụng trong game: Pipeline 3D.
 * Điều kiện và trường hợp đặc biệt: Tách biệt xén 2D; tam giác có thể thành tứ giác.
 */
std::vector<RenderVertex> clipNearPlane(const std::vector<RenderVertex> &polygon, double nearPlane)
{
    std::vector<RenderVertex> output;
    if (polygon.empty())
    {
        return output;
    }
    RenderVertex previous = polygon.back();
    for (RenderVertex current : polygon)
    {
        bool inside = current.position.z >= nearPlane, wasInside = previous.position.z >= nearPlane;
        if (inside != wasInside)
        {
            double t =
                (nearPlane - previous.position.z) / (current.position.z - previous.position.z);
            RenderVertex intersection;
            intersection.position =
                add(previous.position, multiply(subtract(current.position, previous.position), t));
            intersection.position.z = nearPlane;
            intersection.normal =
                add(multiply(previous.normal, 1 - t), multiply(current.normal, t));
            intersection.intensity = (1 - t) * previous.intensity + t * current.intensity;
            output.push_back(intersection);
        }
        if (inside)
        {
            output.push_back(current);
        }
        previous = current;
    }
    return output;
}
/*
 * Tên thuật toán: edgeFunction — Diện tích có hướng gấp đôi của tam giác 2D.
 * Chương: 6.
 * Trang slide: bổ sung raster.
 *
 * Mục đích: Diện tích có hướng gấp đôi của tam giác 2D.
 * Tham số đầu vào:
 * - ScreenVertex first: Toán hạng/điểm đầu; với ma trận là biến đổi thực hiện trước
 * - ScreenVertex second: Toán hạng/điểm thứ hai; với ma trận là biến đổi thực hiện sau
 * - double x: Hoành độ pixel hoặc điểm xét, theo không gian hàm gọi
 * - double y: Tung độ pixel hoặc điểm xét, theo không gian hàm gọi
 * Giá trị trả về: double; xem công thức và điều kiện bên dưới.
 * Công thức sử dụng: (bx-ax)(y-ay)-(by-ay)(x-ax).
 * Ý tưởng:
 * Bước 1: Tính hai tích và hiệu.
 * Bước 2: Áp dụng công thức lên các phần tử đầu vào.
 * Bước 3: Trả kết quả hoặc ghi dữ liệu đích.
 * Ứng dụng trong game: Barycentric.
 * Điều kiện và trường hợp đặc biệt: Dấu nhất quán với area của mặt.
 */
double edgeFunction(ScreenVertex first, ScreenVertex second, double x, double y)
{
    return (second.x - first.x) * (y - first.y) - (second.y - first.y) * (x - first.x);
}
/*
 * Tên thuật toán: drawTriangleZBuffer — Raster tam giác và so độ sâu từng pixel.
 * Chương: 6.
 * Trang slide: 17–20; bổ sung nội suy phối cảnh.
 *
 * Mục đích: Raster tam giác và so độ sâu từng pixel.
 * Tham số đầu vào:
 * - FrameBuffer& image: Framebuffer đích; tọa độ pixel, gốc trên trái; bị ghi màu/độ sâu
 * - const RenderFace& face: Tam giác màn hình gồm vị trí, z, normal, cường độ và màu
 * - Shading shading: Lambert/Gouraud/Phong
 * - Vector3D lightDirection: Vector hướng từ bề mặt về nguồn sáng định hướng
 * - bool useDepth: true kiểm và cập nhật depth; false vẽ chồng Painter
 * - bool perspective: true: phối cảnh; false: trực giao
 * Giá trị trả về: Không; cập nhật dữ liệu đích.
 * Công thức sử dụng: wi=(lambda_i/zi)/Σ(lambda_j/zj); depth=1/Σ(lambda_i/zi).
 * Ý tưởng:
 * Bước 1: Bounding box.
 * Bước 2: barycentric; chỉnh phối cảnh; shading; depth test; ghi pixel.
 * Bước 3: Trả kết quả hoặc ghi dữ liệu đích.
 * Ứng dụng trong game: Renderer CPU.
 * Điều kiện và trường hợp đặc biệt: Trực giao dùng lambda và z tuyến tính; bỏ area=0, z không hợp lệ.
 */
void drawTriangleZBuffer(FrameBuffer &image, const RenderFace &face, Shading shading,
                         Vector3D lightDirection, bool useDepth, bool perspective)
{
    const ScreenVertex *vertices = face.vertices;
    double area = edgeFunction(vertices[0], vertices[1], vertices[2].x, vertices[2].y);
    if (!std::isfinite(area) || std::abs(area) < EPS)
    {
        return;
    }
    for (int index = 0; index < 3; index++)
    {
        if (vertices[index].z <= 0 || !std::isfinite(vertices[index].z))
        {
            return;
        }
    }
    int xmin =
        int(std::max(0.0, std::floor(std::min({vertices[0].x, vertices[1].x, vertices[2].x}))));
    int xmax = int(std::min(double(image.width - 1),
                            std::ceil(std::max({vertices[0].x, vertices[1].x, vertices[2].x}))));
    int ymin =
        int(std::max(0.0, std::floor(std::min({vertices[0].y, vertices[1].y, vertices[2].y}))));
    int ymax = int(std::min(double(image.height - 1),
                            std::ceil(std::max({vertices[0].y, vertices[1].y, vertices[2].y}))));
    double intensities[3] = {vertices[0].intensity, vertices[1].intensity, vertices[2].intensity};
    Vector3D normals[3] = {vertices[0].normal, vertices[1].normal, vertices[2].normal};
    for (int y = ymin; y <= ymax; y++)
    {
        for (int x = xmin; x <= xmax; x++)
        {
            double weights[3];
            weights[0] = edgeFunction(vertices[1], vertices[2], x + 0.5, y + 0.5) / area;
            weights[1] = edgeFunction(vertices[2], vertices[0], x + 0.5, y + 0.5) / area;
            weights[2] = 1 - weights[0] - weights[1];
            if (weights[0] < -EPS || weights[1] < -EPS || weights[2] < -EPS)
            {
                continue;
            }
            double depth = 0;
            if (perspective)
            {
                double inverse = 0;
                for (int index = 0; index < 3; index++)
                {
                    weights[index] /= vertices[index].z;
                    inverse += weights[index];
                }
                if (inverse <= EPS)
                {
                    continue;
                }
                depth = 1 / inverse;
                for (int index = 0; index < 3; index++)
                {
                    weights[index] /= inverse;
                }
            }
            else
            {
                for (int index = 0; index < 3; index++)
                {
                    depth += weights[index] * vertices[index].z;
                }
            }
            int pixel = y * image.width + x;
            if (!std::isfinite(depth) || (useDepth && depth >= image.depth[pixel]))
            {
                continue;
            }
            double intensity = face.flatIntensity;
            if (!face.faceted && shading == Shading::Gouraud)
            {
                intensity = shadeGouraud(intensities, weights);
            }
            if (!face.faceted && shading == Shading::Phong)
            {
                intensity = shadePhong(normals, weights, lightDirection);
            }
            if (face.emissive)
            {
                intensity = 1;
            }
            image.putPixel(x, y, tint(face.color, intensity));
            if (useDepth)
            {
                image.depth[pixel] = depth;
            }
        }
    }
}
