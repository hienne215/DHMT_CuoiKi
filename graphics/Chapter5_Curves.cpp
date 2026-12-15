#include "Chapter5_Curves.h"
/*
 * Tên thuật toán: bezierCasteljau — Tính điểm Bézier bằng nội suy lặp.
 * Chương: 5.
 * Trang slide: 6–9.
 *
 * Mục đích: Tính điểm Bézier bằng nội suy lặp.
 * Tham số đầu vào:
 * - const std::vector<Point3D>& control: Các điểm kiểm soát Bézier P0..Pn
 * - double t: Tham số nội suy [0,1] trong các lời gọi game/Lab
 * Giá trị trả về: Point3D; xem công thức và điều kiện bên dưới.
 * Công thức sử dụng: Pi^r=(1-t)Pi^(r-1)+tP(i+1)^(r-1).
 * Ý tưởng:
 * Bước 1: Sao chép điểm.
 * Bước 2: giảm số điểm mỗi thế hệ; lấy điểm cuối.
 * Bước 3: Trả kết quả hoặc ghi dữ liệu đích.
 * Ứng dụng trong game: Địch, Boss, vật phẩm.
 * Điều kiện và trường hợp đặc biệt: control rỗng trả gốc; t game/Lab thuộc [0,1].
 */
Point3D bezierCasteljau(const std::vector<Point3D> &control, double t)
{
    if (control.empty())
    {
        return {};
    }
    std::vector<Point3D> points = control;
    for (int remaining = int(points.size()) - 1; remaining > 0; remaining--)
    {
        for (int index = 0; index < remaining; index++)
        {
            Point3D first = points[index];
            Point3D second = points[index + 1];
            points[index].x = (1 - t) * first.x + t * second.x;
            points[index].y = (1 - t) * first.y + t * second.y;
            points[index].z = (1 - t) * first.z + t * second.z;
        }
    }
    return points[0];
}
/*
 * Tên thuật toán: bernsteinBasis — Tính hàm trộn Bernstein.
 * Chương: 5.
 * Trang slide: 10–14.
 *
 * Mục đích: Tính hàm trộn Bernstein.
 * Tham số đầu vào:
 * - int degree: Bậc đa thức không âm
 * - int index: Chỉ số phần tử; với Bernstein thuộc [0,degree]
 * - double t: Tham số nội suy [0,1] trong các lời gọi game/Lab
 * Giá trị trả về: double; xem công thức và điều kiện bên dưới.
 * Công thức sử dụng: Bnk=C(n,k)t^k(1-t)^(n-k).
 * Ý tưởng:
 * Bước 1: Tính tổ hợp dạng tích.
 * Bước 2: nhân lũy thừa.
 * Bước 3: Trả kết quả hoặc ghi dữ liệu đích.
 * Ứng dụng trong game: bezierBernstein.
 * Điều kiện và trường hợp đặc biệt: index ngoài [0,degree] trả 0; ưu tiên bậc thấp trong game.
 */
double bernsteinBasis(int degree, int index, double t)
{
    if (index < 0 || index > degree)
    {
        return 0;
    }
    double coefficient = 1;
    for (int factor = 1; factor <= index; factor++)
    {
        coefficient *= double(degree - factor + 1) / factor;
    }
    return coefficient * std::pow(t, index) * std::pow(1 - t, degree - index);
}
/*
 * Tên thuật toán: bezierBernstein — Tính Bézier bằng tổng đa thức Bernstein.
 * Chương: 5.
 * Trang slide: 10–15.
 *
 * Mục đích: Tính Bézier bằng tổng đa thức Bernstein.
 * Tham số đầu vào:
 * - const std::vector<Point3D>& control: Các điểm kiểm soát Bézier P0..Pn
 * - double t: Tham số nội suy [0,1] trong các lời gọi game/Lab
 * Giá trị trả về: Point3D; xem công thức và điều kiện bên dưới.
 * Công thức sử dụng: P=Σ Bnk Pk.
 * Ý tưởng:
 * Bước 1: Khởi tạo điểm 0.
 * Bước 2: cộng từng điểm nhân hàm trộn.
 * Bước 3: Trả kết quả hoặc ghi dữ liệu đích.
 * Ứng dụng trong game: Đường bay và Lab.
 * Điều kiện và trường hợp đặc biệt: Tránh giai thừa số nguyên; có test so Casteljau.
 */
Point3D bezierBernstein(const std::vector<Point3D> &control, double t)
{
    Point3D point;
    for (int index = 0; index < int(control.size()); index++)
    {
        point =
            add(point, multiply(control[index], bernsteinBasis(int(control.size()) - 1, index, t)));
    }
    return point;
}
/*
 * Tên thuật toán: connectGrid — Nối lưới tham số thành tam giác.
 * Chương: 5.
 * Trang slide: 30–31; bổ sung mesh.
 *
 * Mục đích: Nối lưới tham số thành tam giác.
 * Tham số đầu vào:
 * - Mesh& mesh: Lưới đỉnh và chỉ số mặt hợp lệ
 * - int rows: Số ô theo v, vertices có rows+1 hàng
 * - int columns: Số ô theo u, vertices có columns+1 cột
 * Giá trị trả về: Không; cập nhật dữ liệu đích.
 * Công thức sử dụng: first=row*(columns+1)+column.
 * Ý tưởng:
 * Bước 1: Duyệt ô.
 * Bước 2: thêm hai mặt theo cùng winding.
 * Bước 3: Trả kết quả hoặc ghi dữ liệu đích.
 * Ứng dụng trong game: Các mặt cong.
 * Điều kiện và trường hợp đặc biệt: vertices phải có (rows+1)(columns+1) phần tử; cực sinh mặt suy biến được renderer bỏ.
 */
void connectGrid(Mesh &mesh, int rows, int columns)
{
    for (int row = 0; row < rows; row++)
    {
        for (int column = 0; column < columns; column++)
        {
            int first = row * (columns + 1) + column, second = first + 1,
                third = first + columns + 1, fourth = third + 1;
            mesh.faces.push_back({first, second, third});
            mesh.faces.push_back({second, fourth, third});
        }
    }
}
/*
 * Tên thuật toán: createEllipsoid — Tạo lưới mặt ellipsoid.
 * Chương: 5.
 * Trang slide: 29.
 *
 * Mục đích: Tạo lưới mặt ellipsoid.
 * Tham số đầu vào:
 * - double a: Bán trục X; pixel ở ellipse, đơn vị thế giới ở ellipsoid
 * - double b: Bán trục Y; pixel ở ellipse, đơn vị thế giới ở ellipsoid
 * - double c: Bán trục Z, đơn vị thế giới
 * - int steps: Số mẫu; hàm dựng mặt chặn vào miền an toàn
 * Giá trị trả về: Mesh; xem công thức và điều kiện bên dưới.
 * Công thức sử dụng: (a cosu cosv,b sinu cosv,c sinv).
 * Ý tưởng:
 * Bước 1: Lấy mẫu v,u.
 * Bước 2: thêm đỉnh; nối ô.
 * Bước 3: Trả kết quả hoặc ghi dữ liệu đích.
 * Ứng dụng trong game: Đá và buồng lái.
 * Điều kiện và trường hợp đặc biệt: steps chặn [4,64]; bán trục dương trong game.
 */
Mesh createEllipsoid(double a, double b, double c, int steps)
{
    Mesh mesh;
    steps = std::clamp(steps, 4, 64);
    int rows = steps / 2;
    for (int row = 0; row <= rows; row++)
    {
        double v = -PI / 2 + PI * row / rows;
        for (int column = 0; column <= steps; column++)
        {
            double u = 2 * PI * column / steps;
            mesh.vertices.push_back(
                {a * std::cos(u) * std::cos(v), b * std::sin(u) * std::cos(v), c * std::sin(v)});
        }
    }
    connectGrid(mesh, rows, steps);
    return mesh;
}
/*
 * Tên thuật toán: createSphere — Tạo mặt cầu.
 * Chương: 5.
 * Trang slide: 27–28.
 *
 * Mục đích: Tạo mặt cầu.
 * Tham số đầu vào:
 * - double radius: Bán kính không âm; pixel cho raster, đơn vị thế giới cho mặt/collision
 * - int steps: Số mẫu; hàm dựng mặt chặn vào miền an toàn
 * Giá trị trả về: Mesh; xem công thức và điều kiện bên dưới.
 * Công thức sử dụng: a=b=c=radius.
 * Ý tưởng:
 * Bước 1: Gọi cùng bộ lấy mẫu ellipsoid với ba bán trục bằng nhau.
 * Bước 2: Áp dụng công thức lên các phần tử đầu vào.
 * Bước 3: Trả kết quả hoặc ghi dữ liệu đích.
 * Ứng dụng trong game: Hành tinh, năng lượng, Lab.
 * Điều kiện và trường hợp đặc biệt: Không dùng glutSolidSphere; radius đơn vị thế giới.
 */
Mesh createSphere(double radius, int steps)
{
    return createEllipsoid(radius, radius, radius, steps);
}
/*
 * Tên thuật toán: createRevolution — Quay đường sinh quanh Z.
 * Chương: 5.
 * Trang slide: 26,30–31.
 *
 * Mục đích: Quay đường sinh quanh Z.
 * Tham số đầu vào:
 * - const std::vector<Point2D>& profile: Các cặp (bán kính,cao độ) của đường sinh
 * - int steps: Số mẫu; hàm dựng mặt chặn vào miền an toàn
 * Giá trị trả về: Mesh; xem công thức và điều kiện bên dưới.
 * Công thức sử dụng: (X(v)cosu,X(v)sinu,Z(v)).
 * Ý tưởng:
 * Bước 1: Duyệt profile.
 * Bước 2: quay từng điểm qua u; nối lưới.
 * Bước 3: Trả kết quả hoặc ghi dữ liệu đích.
 * Ứng dụng trong game: Trạm, cổng.
 * Điều kiện và trường hợp đặc biệt: Profile là cặp (bán kính,cao độ), cần ít nhất 2 điểm.
 */
Mesh createRevolution(const std::vector<Point2D> &profile, int steps)
{
    Mesh mesh;
    if (profile.size() < 2)
    {
        return mesh;
    }
    steps = std::clamp(steps, 4, 64);
    for (Point2D point : profile)
    {
        for (int column = 0; column <= steps; column++)
        {
            double u = 2 * PI * column / steps;
            mesh.vertices.push_back({point.x * std::cos(u), point.x * std::sin(u), point.y});
        }
    }
    connectGrid(mesh, int(profile.size()) - 1, steps);
    return mesh;
}
/*
 * Tên thuật toán: createCylinder — Tạo trụ tròn và nắp.
 * Chương: 5.
 * Trang slide: 21–23.
 *
 * Mục đích: Tạo trụ tròn và nắp.
 * Tham số đầu vào:
 * - double radius: Bán kính không âm; pixel cho raster, đơn vị thế giới cho mặt/collision
 * - double height: Chiều cao trụ/nón hoặc ảnh/panel, theo ngữ cảnh
 * - int steps: Số mẫu; hàm dựng mặt chặn vào miền an toàn
 * Giá trị trả về: Mesh; xem công thức và điều kiện bên dưới.
 * Công thức sử dụng: (r cosu,r sinu,vh).
 * Ý tưởng:
 * Bước 1: Tạo profile gồm trục, đáy, thân, nắp.
 * Bước 2: gọi tròn xoay.
 * Bước 3: Trả kết quả hoặc ghi dữ liệu đích.
 * Ứng dụng trong game: Động cơ.
 * Điều kiện và trường hợp đặc biệt: Hai nắp là bổ sung mô hình hóa; không thay phương trình thân trụ.
 */
Mesh createCylinder(double radius, double height, int steps)
{
    // Giữ tham số z=vh; thêm hai đĩa để đóng kín động cơ.
    return createRevolution({{0, 0}, {radius, 0}, {radius, height}, {0, height}}, steps);
}
/*
 * Tên thuật toán: createCone — Tạo mặt nón và nắp.
 * Chương: 5.
 * Trang slide: 24–25.
 *
 * Mục đích: Tạo mặt nón và nắp.
 * Tham số đầu vào:
 * - double radius: Bán kính không âm; pixel cho raster, đơn vị thế giới cho mặt/collision
 * - double height: Chiều cao trụ/nón hoặc ảnh/panel, theo ngữ cảnh
 * - int steps: Số mẫu; hàm dựng mặt chặn vào miền an toàn
 * Giá trị trả về: Mesh; xem công thức và điều kiện bên dưới.
 * Công thức sử dụng: (vR cosu,vR sinu,vh).
 * Ý tưởng:
 * Bước 1: Quay đoạn từ đỉnh (0,0) tới (R,h), thêm nắp.
 * Bước 2: Áp dụng công thức lên các phần tử đầu vào.
 * Bước 3: Trả kết quả hoặc ghi dữ liệu đích.
 * Ứng dụng trong game: Laser, Lab.
 * Điều kiện và trường hợp đặc biệt: Đỉnh nón ở gốc như slide.
 */
Mesh createCone(double radius, double height, int steps)
{
    return createRevolution({{0, 0}, {radius, height}, {0, height}}, steps);
}
/*
 * Tên thuật toán: createRuledSurface — Tạo mặt có quy tắc giữa hai đoạn.
 * Chương: 5.
 * Trang slide: 17–20.
 *
 * Mục đích: Tạo mặt có quy tắc giữa hai đoạn.
 * Tham số đầu vào:
 * - Point3D first: Toán hạng/điểm đầu; với ma trận là biến đổi thực hiện trước
 * - Point3D second: Toán hạng/điểm thứ hai; với ma trận là biến đổi thực hiện sau
 * - Point3D third: Điểm đầu của đường biên thứ hai
 * - Point3D fourth: Điểm cuối của đường biên thứ hai
 * - int steps: Số mẫu; hàm dựng mặt chặn vào miền an toàn
 * Giá trị trả về: Mesh; xem công thức và điều kiện bên dưới.
 * Công thức sử dụng: P(u,v)=(1-v)P0(u)+vP1(u).
 * Ý tưởng:
 * Bước 1: Nội suy hai đường biên theo u.
 * Bước 2: nội suy theo v; nối ô.
 * Bước 3: Trả kết quả hoặc ghi dữ liệu đích.
 * Ứng dụng trong game: Hai cánh tàu.
 * Điều kiện và trường hợp đặc biệt: steps chặn [1,32]; hai phía mặt mỏng có thể bị back-face loại theo hướng.
 */
Mesh createRuledSurface(Point3D first, Point3D second, Point3D third, Point3D fourth, int steps)
{
    Mesh mesh;
    steps = std::clamp(steps, 1, 32);
    for (int row = 0; row <= steps; row++)
    {
        double v = double(row) / steps;
        for (int column = 0; column <= steps; column++)
        {
            double u = double(column) / steps;
            Point3D p0 = add(multiply(first, 1 - u), multiply(second, u));
            Point3D p1 = add(multiply(third, 1 - u), multiply(fourth, u));
            mesh.vertices.push_back(add(multiply(p0, 1 - v), multiply(p1, v)));
        }
    }
    connectGrid(mesh, steps, steps);
    return mesh;
}
