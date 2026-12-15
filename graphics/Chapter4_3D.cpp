#include "Chapter4_3D.h"
/*
 * Tên thuật toán: identity3D — Tạo ma trận đơn vị 4×4.
 * Chương: 4.
 * Trang slide: 5.
 *
 * Mục đích: Tạo ma trận đơn vị 4×4.
 * Tham số đầu vào:
 * - Không.
 * Giá trị trả về: Matrix4; xem công thức và điều kiện bên dưới.
 * Công thức sử dụng: Iii=1.
 * Ý tưởng:
 * Bước 1: Khởi tạo 0.
 * Bước 2: đặt bốn đường chéo.
 * Bước 3: Trả kết quả hoặc ghi dữ liệu đích.
 * Ứng dụng trong game: Toàn bộ pipeline.
 * Điều kiện và trường hợp đặc biệt: Không có phép chiếu trong ma trận này.
 */
Matrix4 identity3D()
{
    Matrix4 matrix;
    for (int index = 0; index < 4; index++)
    {
        matrix.value[index][index] = 1;
    }
    return matrix;
}
/*
 * Tên thuật toán: combine3D — Kết hợp ma trận vector hàng.
 * Chương: 4.
 * Trang slide: 16.
 *
 * Mục đích: Kết hợp ma trận vector hàng.
 * Tham số đầu vào:
 * - Matrix4 first: Toán hạng/điểm đầu; với ma trận là biến đổi thực hiện trước
 * - Matrix4 second: Toán hạng/điểm thứ hai; với ma trận là biến đổi thực hiện sau
 * Giá trị trả về: Matrix4; xem công thức và điều kiện bên dưới.
 * Công thức sử dụng: Cij=Σ Aik Bkj.
 * Ý tưởng:
 * Bước 1: Ba vòng lặp.
 * Bước 2: trả tích first*second.
 * Bước 3: Trả kết quả hoặc ghi dữ liệu đích.
 * Ứng dụng trong game: Model, camera.
 * Điều kiện và trường hợp đặc biệt: Thứ tự không giao hoán.
 */
Matrix4 combine3D(Matrix4 first, Matrix4 second)
{
    Matrix4 result;
    for (int row = 0; row < 4; row++)
    {
        for (int column = 0; column < 4; column++)
        {
            for (int index = 0; index < 4; index++)
            {
                result.value[row][column] += first.value[row][index] * second.value[index][column];
            }
        }
    }
    return result;
}
/*
 * Tên thuật toán: transform3D — Áp dụng affine 3D lên điểm.
 * Chương: 4.
 * Trang slide: 5–16.
 *
 * Mục đích: Áp dụng affine 3D lên điểm.
 * Tham số đầu vào:
 * - Point3D point: Điểm/vector trong không gian đang xét
 * - Matrix4 matrix: Ma trận affine theo quy ước vector hàng
 * Giá trị trả về: Point3D; xem công thức và điều kiện bên dưới.
 * Công thức sử dụng: Q=[x y z 1]M.
 * Ý tưởng:
 * Bước 1: Lập input.
 * Bước 2: nhân từng cột; trả xyz.
 * Bước 3: Trả kết quả hoặc ghi dữ liệu đích.
 * Ứng dụng trong game: Mọi đỉnh.
 * Điều kiện và trường hợp đặc biệt: API affine; phép chiếu được xử lý riêng.
 */
Point3D transform3D(Point3D point, Matrix4 matrix)
{
    double input[4] = {point.x, point.y, point.z, 1};
    double output[4] = {};
    for (int column = 0; column < 4; column++)
    {
        for (int row = 0; row < 4; row++)
        {
            output[column] += input[row] * matrix.value[row][column];
        }
    }
    return {output[0], output[1], output[2]};
}
/*
 * Tên thuật toán: translate3D — Tịnh tiến 3D.
 * Chương: 4.
 * Trang slide: 6.
 *
 * Mục đích: Tịnh tiến 3D.
 * Tham số đầu vào:
 * - double tx: Độ dời X, cùng đơn vị điểm
 * - double ty: Độ dời Y, cùng đơn vị điểm
 * - double tz: Độ dời Z, cùng đơn vị điểm
 * Giá trị trả về: Matrix4; xem công thức và điều kiện bên dưới.
 * Công thức sử dụng: M30=tx; M31=ty; M32=tz.
 * Ý tưởng:
 * Bước 1: Đơn vị.
 * Bước 2: đặt hàng cuối.
 * Bước 3: Trả kết quả hoặc ghi dữ liệu đích.
 * Ứng dụng trong game: Vị trí đối tượng.
 * Điều kiện và trường hợp đặc biệt: Độ dời theo đơn vị thế giới.
 */
Matrix4 translate3D(double tx, double ty, double tz)
{
    Matrix4 matrix = identity3D();
    matrix.value[3][0] = tx;
    matrix.value[3][1] = ty;
    matrix.value[3][2] = tz;
    return matrix;
}
/*
 * Tên thuật toán: scale3D — Tỷ lệ 3D quanh gốc.
 * Chương: 4.
 * Trang slide: 9–10.
 *
 * Mục đích: Tỷ lệ 3D quanh gốc.
 * Tham số đầu vào:
 * - double sx: Hệ số tỷ lệ trục X, không đơn vị
 * - double sy: Hệ số tỷ lệ trục Y, không đơn vị
 * - double sz: Hệ số tỷ lệ trục Z, không đơn vị
 * Giá trị trả về: Matrix4; xem công thức và điều kiện bên dưới.
 * Công thức sử dụng: diag(sx,sy,sz,1).
 * Ý tưởng:
 * Bước 1: Đơn vị.
 * Bước 2: đổi ba phần tử đường chéo.
 * Bước 3: Trả kết quả hoặc ghi dữ liệu đích.
 * Ứng dụng trong game: Mô hình Boss, phi thuyền.
 * Điều kiện và trường hợp đặc biệt: Normal được tính lại từ đỉnh world để đúng khi tỷ lệ không đều.
 */
Matrix4 scale3D(double sx, double sy, double sz)
{
    Matrix4 matrix = identity3D();
    matrix.value[0][0] = sx;
    matrix.value[1][1] = sy;
    matrix.value[2][2] = sz;
    return matrix;
}
/*
 * Tên thuật toán: reflect3D — Đối xứng qua các mặt tọa độ.
 * Chương: 4.
 * Trang slide: 7–8.
 *
 * Mục đích: Đối xứng qua các mặt tọa độ.
 * Tham số đầu vào:
 * - bool flipX: Có đảo dấu tọa độ X hay không
 * - bool flipY: Có đảo dấu tọa độ Y hay không
 * - bool flipZ: Có đảo dấu tọa độ Z hay không
 * Giá trị trả về: Matrix4; xem công thức và điều kiện bên dưới.
 * Công thức sử dụng: Tỷ lệ trục bị lật bằng -1.
 * Ý tưởng:
 * Bước 1: Chọn dấu ba trục.
 * Bước 2: gọi scale3D.
 * Bước 3: Trả kết quả hoặc ghi dữ liệu đích.
 * Ứng dụng trong game: Lab 3D.
 * Điều kiện và trường hợp đặc biệt: Renderer xét dấu định thức để giữ pháp tuyến hướng ngoài.
 */
Matrix4 reflect3D(bool flipX, bool flipY, bool flipZ)
{
    return scale3D(flipX ? -1 : 1, flipY ? -1 : 1, flipZ ? -1 : 1);
}
/*
 * Tên thuật toán: rotateX — Quay quanh X.
 * Chương: 4.
 * Trang slide: 11–12.
 *
 * Mục đích: Quay quanh X.
 * Tham số đầu vào:
 * - double theta: Góc radian; quay dương theo quy tắc bàn tay phải ở thế giới
 * Giá trị trả về: Matrix4; xem công thức và điều kiện bên dưới.
 * Công thức sử dụng: y'=y cosθ-z sinθ; z'=y sinθ+z cosθ.
 * Ý tưởng:
 * Bước 1: Đặt cos và sin theo vector hàng.
 * Bước 2: Áp dụng công thức lên các phần tử đầu vào.
 * Bước 3: Trả kết quả hoặc ghi dữ liệu đích.
 * Ứng dụng trong game: Động cơ, Lab.
 * Điều kiện và trường hợp đặc biệt: theta radian, thuận tay phải.
 */
Matrix4 rotateX(double theta)
{
    Matrix4 matrix = identity3D();
    matrix.value[1][1] = matrix.value[2][2] = std::cos(theta);
    matrix.value[1][2] = std::sin(theta);
    matrix.value[2][1] = -std::sin(theta);
    return matrix;
}
/*
 * Tên thuật toán: rotateY — Quay quanh Y.
 * Chương: 4.
 * Trang slide: 11–12.
 *
 * Mục đích: Quay quanh Y.
 * Tham số đầu vào:
 * - double theta: Góc radian; quay dương theo quy tắc bàn tay phải ở thế giới
 * Giá trị trả về: Matrix4; xem công thức và điều kiện bên dưới.
 * Công thức sử dụng: x'=x cosθ+z sinθ; z'=-x sinθ+z cosθ.
 * Ý tưởng:
 * Bước 1: Đặt cos và sin theo vector hàng.
 * Bước 2: Áp dụng công thức lên các phần tử đầu vào.
 * Bước 3: Trả kết quả hoặc ghi dữ liệu đích.
 * Ứng dụng trong game: Độ nghiêng tàu, Lab.
 * Điều kiện và trường hợp đặc biệt: theta radian.
 */
Matrix4 rotateY(double theta)
{
    Matrix4 matrix = identity3D();
    matrix.value[0][0] = matrix.value[2][2] = std::cos(theta);
    matrix.value[0][2] = -std::sin(theta);
    matrix.value[2][0] = std::sin(theta);
    return matrix;
}
/*
 * Tên thuật toán: rotateZ — Quay quanh Z.
 * Chương: 4.
 * Trang slide: 11–12.
 *
 * Mục đích: Quay quanh Z.
 * Tham số đầu vào:
 * - double theta: Góc radian; quay dương theo quy tắc bàn tay phải ở thế giới
 * Giá trị trả về: Matrix4; xem công thức và điều kiện bên dưới.
 * Công thức sử dụng: x'=x cosθ-y sinθ; y'=x sinθ+y cosθ.
 * Ý tưởng:
 * Bước 1: Đặt cos và sin theo vector hàng.
 * Bước 2: Áp dụng công thức lên các phần tử đầu vào.
 * Bước 3: Trả kết quả hoặc ghi dữ liệu đích.
 * Ứng dụng trong game: Menu và vật quay.
 * Điều kiện và trường hợp đặc biệt: theta radian.
 */
Matrix4 rotateZ(double theta)
{
    Matrix4 matrix = identity3D();
    matrix.value[0][0] = matrix.value[1][1] = std::cos(theta);
    matrix.value[0][1] = std::sin(theta);
    matrix.value[1][0] = -std::sin(theta);
    return matrix;
}
/*
 * Tên thuật toán: rotateAxis — Quay quanh đường thẳng qua hai điểm.
 * Chương: 4.
 * Trang slide: 13–14.
 *
 * Mục đích: Quay quanh đường thẳng qua hai điểm.
 * Tham số đầu vào:
 * - Point3D first: Toán hạng/điểm đầu; với ma trận là biến đổi thực hiện trước
 * - Point3D second: Toán hạng/điểm thứ hai; với ma trận là biến đổi thực hiện sau
 * - double theta: Góc radian; quay dương theo quy tắc bàn tay phải ở thế giới
 * Giá trị trả về: Matrix4; xem công thức và điều kiện bên dưới.
 * Công thức sử dụng: T(-P0)Rx(phi)Ry(-a)Rz(theta)Ry(a)Rx(-phi)T(P0).
 * Ý tưởng:
 * Bước 1: Dịch trục.
 * Bước 2: căn về Z; quay; hoàn tác.
 * Bước 3: Trả kết quả hoặc ghi dữ liệu đích.
 * Ứng dụng trong game: Lab trục bất kỳ.
 * Điều kiện và trường hợp đặc biệt: d=sqrt(ky²+kz²), a=atan2(kx,d); trục 0 trả đơn vị; sửa lỗi cos trong slide.
 */
Matrix4 rotateAxis(Point3D first, Point3D second, double theta)
{
    Vector3D axis = subtract(second, first);
    double length = std::sqrt(dot(axis, axis));
    if (length < EPS)
    {
        return identity3D();
    }
    double d = std::sqrt(axis.y * axis.y + axis.z * axis.z);
    double phi = d < EPS ? 0 : std::atan2(axis.y, axis.z);
    double angle = std::atan2(axis.x, d);
    Matrix4 matrix = translate3D(-first.x, -first.y, -first.z);
    matrix = combine3D(matrix, rotateX(phi));
    matrix = combine3D(matrix, rotateY(-angle));
    matrix = combine3D(matrix, rotateZ(theta));
    matrix = combine3D(matrix, rotateY(angle));
    matrix = combine3D(matrix, rotateX(-phi));
    return combine3D(matrix, translate3D(first.x, first.y, first.z));
}
/*
 * Tên thuật toán: cameraMatrix — Đổi thế giới sang camera theo slide.
 * Chương: 4.
 * Trang slide: 38–45.
 *
 * Mục đích: Đổi thế giới sang camera theo slide.
 * Tham số đầu vào:
 * - double theta: Góc radian; quay dương theo quy tắc bàn tay phải ở thế giới
 * - double phi: Góc nâng camera, radian
 * - double distance: Khoảng cách camera hoặc D của phép chiếu; dương
 * Giá trị trả về: Matrix4; xem công thức và điều kiện bên dưới.
 * Công thức sử dụng: x0=-x sinθ+y cosθ; z0=-x cosθ cosφ-y sinθ cosφ-z sinφ+R.
 * Ý tưởng:
 * Bước 1: Tạo ba cột cơ sở.
 * Bước 2: đặt khoảng cách ở hàng cuối.
 * Bước 3: Trả kết quả hoặc ghi dữ liệu đích.
 * Ứng dụng trong game: Camera game và Lab.
 * Điều kiện và trường hợp đặc biệt: Camera trái, z trước mắt dương; mục tiêu ở O.
 */
Matrix4 cameraMatrix(double theta, double phi, double distance)
{
    Matrix4 matrix = identity3D();
    // Công thức trang 45: cột X0, Y0, Z0, camera nhìn về O.
    matrix.value[0][0] = -std::sin(theta);
    matrix.value[1][0] = std::cos(theta);
    matrix.value[2][0] = 0;
    matrix.value[0][1] = -std::cos(theta) * std::sin(phi);
    matrix.value[1][1] = -std::sin(theta) * std::sin(phi);
    matrix.value[2][1] = std::cos(phi);
    matrix.value[0][2] = -std::cos(theta) * std::cos(phi);
    matrix.value[1][2] = -std::sin(theta) * std::cos(phi);
    matrix.value[2][2] = -std::sin(phi);
    matrix.value[3][2] = distance;
    return matrix;
}
/*
 * Tên thuật toán: projectPerspective — Chiếu điểm camera lên mặt ảnh.
 * Chương: 4.
 * Trang slide: 46–48.
 *
 * Mục đích: Chiếu điểm camera lên mặt ảnh.
 * Tham số đầu vào:
 * - Point3D point: Điểm/vector trong không gian đang xét
 * - double distance: Khoảng cách camera hoặc D của phép chiếu; dương
 * - Point2D& projected: Tham chiếu đầu ra điểm 2D; chỉ dùng khi bool trả về true
 * Giá trị trả về: bool; xem công thức và điều kiện bên dưới.
 * Công thức sử dụng: x'=D*x/z; y'=D*y/z.
 * Ý tưởng:
 * Bước 1: Kiểm z.
 * Bước 2: chia phối cảnh; kiểm hữu hạn.
 * Bước 3: Trả kết quả hoặc ghi dữ liệu đích.
 * Ứng dụng trong game: Game.
 * Điều kiện và trường hợp đặc biệt: Trả false cho sau mắt hoặc z=0; renderer near-clip trước khi gọi.
 */
bool projectPerspective(Point3D point, double distance, Point2D &projected)
{
    if (!std::isfinite(point.z) || point.z < EPS)
    {
        return false;
    }
    projected = {distance * point.x / point.z, distance * point.y / point.z};
    return std::isfinite(projected.x) && std::isfinite(projected.y);
}
/*
 * Tên thuật toán: projectOrthographic — Chiếu trực giao lên xy.
 * Chương: 4.
 * Trang slide: 31,48.
 *
 * Mục đích: Chiếu trực giao lên xy.
 * Tham số đầu vào:
 * - Point3D point: Điểm/vector trong không gian đang xét
 * Giá trị trả về: Point2D; xem công thức và điều kiện bên dưới.
 * Công thức sử dụng: x'=x; y'=y.
 * Ý tưởng:
 * Bước 1: Bỏ z.
 * Bước 2: viewport nhân orthoScale riêng.
 * Bước 3: Trả kết quả hoặc ghi dữ liệu đích.
 * Ứng dụng trong game: Lab so phép chiếu.
 * Điều kiện và trường hợp đặc biệt: Không thay đổi kích thước khi z thay đổi.
 */
Point2D projectOrthographic(Point3D point)
{
    return {point.x, point.y};
}
