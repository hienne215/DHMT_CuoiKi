#include "Chapter3_2D.h"

/*
 * Tên thuật toán: drawLineBresenham — Vẽ đoạn thẳng trên lưới nguyên.
 * Chương: 3.
 * Trang slide: 12–16.
 *
 * Mục đích: Vẽ đoạn thẳng trên lưới nguyên.
 * Tham số đầu vào:
 * - FrameBuffer& image: Framebuffer đích; tọa độ pixel, gốc trên trái; bị ghi màu/độ sâu
 * - int x1: Hoành độ đầu đoạn, pixel nguyên
 * - int y1: Tung độ đầu đoạn, pixel nguyên
 * - int x2: Hoành độ cuối đoạn, pixel nguyên
 * - int y2: Tung độ cuối đoạn, pixel nguyên
 * - Color color: Màu RGB 0..255 mỗi kênh
 * Giá trị trả về: Không; cập nhật dữ liệu đích.
 * Công thức sử dụng: p=2dy-dx; Δp=2dy hoặc 2(dy-dx).
 * Ý tưởng:
 * Bước 1: Đổi octant.
 * Bước 2: khởi tạo p; chọn pixel và cập nhật p.
 * Bước 3: Trả kết quả hoặc ghi dữ liệu đích.
 * Ứng dụng trong game: Cạnh wireframe, HUD.
 * Điều kiện và trường hợp đặc biệt: Hoán đổi trục cho dốc đứng; step=-1 cho dốc âm; điểm trùng vẽ một pixel.
 */
void drawLineBresenham(FrameBuffer &image, int x1, int y1, int x2, int y2, Color color)
{
    // Hoán đổi x,y đưa đường dốc về trường hợp 0<=|m|<=1 của slide.
    bool steep = std::abs(y2 - y1) > std::abs(x2 - x1);
    if (steep)
    {
        std::swap(x1, y1);
        std::swap(x2, y2);
    }
    if (x1 > x2)
    {
        std::swap(x1, x2);
        std::swap(y1, y2);
    }
    int dx = x2 - x1;
    int dy = std::abs(y2 - y1);
    int step = 1;
    if (y2 < y1)
    {
        step = -1;
    }
    int p = 2 * dy - dx;
    for (int x = x1, y = y1; x <= x2; x++)
    {
        if (steep)
        {
            image.putPixel(y, x, color);
        }
        else
        {
            image.putPixel(x, y, color);
        }
        if (p >= 0)
        {
            y += step;
            p += 2 * (dy - dx);
        }
        else
        {
            p += 2 * dy;
        }
    }
}
/*
 * Tên thuật toán: drawLineMidpoint — Chọn pixel bằng dấu hàm ẩn tại trung điểm.
 * Chương: 3.
 * Trang slide: 17–18.
 *
 * Mục đích: Chọn pixel bằng dấu hàm ẩn tại trung điểm.
 * Tham số đầu vào:
 * - FrameBuffer& image: Framebuffer đích; tọa độ pixel, gốc trên trái; bị ghi màu/độ sâu
 * - int x1: Hoành độ đầu đoạn, pixel nguyên
 * - int y1: Tung độ đầu đoạn, pixel nguyên
 * - int x2: Hoành độ cuối đoạn, pixel nguyên
 * - int y2: Tung độ cuối đoạn, pixel nguyên
 * - Color color: Màu RGB 0..255 mỗi kênh
 * Giá trị trả về: Không; cập nhật dữ liệu đích.
 * Công thức sử dụng: p=F(x+1,y+1/2)=dy-dx/2.
 * Ý tưởng:
 * Bước 1: Đổi octant.
 * Bước 2: tính p; tăng y khi p>=0.
 * Bước 3: Trả kết quả hoặc ghi dữ liệu đích.
 * Ứng dụng trong game: Tâm ngắm, Lab.
 * Điều kiện và trường hợp đặc biệt: Nhân p với 2 thu đúng biến quyết định trong slide.
 */
void drawLineMidpoint(FrameBuffer &image, int x1, int y1, int x2, int y2, Color color)
{
    bool steep = std::abs(y2 - y1) > std::abs(x2 - x1);
    if (steep)
    {
        std::swap(x1, y1);
        std::swap(x2, y2);
    }
    if (x1 > x2)
    {
        std::swap(x1, x2);
        std::swap(y1, y2);
    }
    int dx = x2 - x1;
    int dy = std::abs(y2 - y1);
    int step = 1;
    if (y2 < y1)
    {
        step = -1;
    }
    // p=2F(x+1,y+1/2); cùng truy hồi với Bresenham nhưng suy ra từ hàm ẩn.
    double p = dy - 0.5 * dx;
    int y = y1;
    for (int x = x1; x <= x2; x++)
    {
        if (steep)
        {
            image.putPixel(y, x, color);
        }
        else
        {
            image.putPixel(x, y, color);
        }
        if (p >= 0)
        {
            y += step;
            p += dy - dx;
        }
        else
        {
            p += dy;
        }
    }
}
/*
 * Tên thuật toán: putSymmetricPixels — Phản chiếu một điểm thành 4 hoặc 8 điểm.
 * Chương: 3.
 * Trang slide: 20,30.
 *
 * Mục đích: Phản chiếu một điểm thành 4 hoặc 8 điểm.
 * Tham số đầu vào:
 * - FrameBuffer& image: Framebuffer đích; tọa độ pixel, gốc trên trái; bị ghi màu/độ sâu
 * - int xc: Hoành độ tâm, pixel
 * - int yc: Tung độ tâm, pixel
 * - int x: Hoành độ pixel hoặc điểm xét, theo không gian hàm gọi
 * - int y: Tung độ pixel hoặc điểm xét, theo không gian hàm gọi
 * - Color color: Màu RGB 0..255 mỗi kênh
 * - bool eight: true sinh 8 điểm, false sinh 4 điểm
 * Giá trị trả về: Không; cập nhật dữ liệu đích.
 * Công thức sử dụng: (±x,±y); thêm (±y,±x).
 * Ý tưởng:
 * Bước 1: Vẽ 4 điểm.
 * Bước 2: nếu eight thì đổi x,y.
 * Bước 3: Trả kết quả hoặc ghi dữ liệu đích.
 * Ứng dụng trong game: Tròn, ellipse.
 * Điều kiện và trường hợp đặc biệt: Pixel trùng trên trục được ghi cùng màu.
 */
void putSymmetricPixels(FrameBuffer &image, int xc, int yc, int x, int y, Color color, bool eight)
{
    image.putPixel(xc + x, yc + y, color);
    image.putPixel(xc - x, yc + y, color);
    image.putPixel(xc + x, yc - y, color);
    image.putPixel(xc - x, yc - y, color);
    if (eight)
    {
        putSymmetricPixels(image, xc, yc, y, x, color, false);
    }
}
/*
 * Tên thuật toán: drawCircleBresenham — Raster đường tròn bằng sai số nguyên.
 * Chương: 3.
 * Trang slide: 21–24.
 *
 * Mục đích: Raster đường tròn bằng sai số nguyên.
 * Tham số đầu vào:
 * - FrameBuffer& image: Framebuffer đích; tọa độ pixel, gốc trên trái; bị ghi màu/độ sâu
 * - int xc: Hoành độ tâm, pixel
 * - int yc: Tung độ tâm, pixel
 * - int radius: Bán kính không âm; pixel cho raster, đơn vị thế giới cho mặt/collision
 * - Color color: Màu RGB 0..255 mỗi kênh
 * Giá trị trả về: Không; cập nhật dữ liệu đích.
 * Công thức sử dụng: p=3-2r; Δp=4x+6 hoặc 4(x-y)+10.
 * Ý tưởng:
 * Bước 1: Bắt đầu (0,r).
 * Bước 2: vẽ 8 điểm; cập nhật tới x>y.
 * Bước 3: Trả kết quả hoặc ghi dữ liệu đích.
 * Ứng dụng trong game: Radar, Lab.
 * Điều kiện và trường hợp đặc biệt: r<0 bỏ qua; r=0 vẽ tâm.
 */
void drawCircleBresenham(FrameBuffer &image, int xc, int yc, int radius, Color color)
{
    if (radius < 0)
    {
        return;
    }
    int x = 0, y = radius, p = 3 - 2 * radius;
    while (x <= y)
    {
        putSymmetricPixels(image, xc, yc, x, y, color, true);
        if (p < 0)
        {
            p += 4 * x + 6;
        }
        else
        {
            p += 4 * (x - y) + 10;
            y--;
        }
        x++;
    }
}
/*
 * Tên thuật toán: drawCircleMidpoint — Raster đường tròn qua trung điểm.
 * Chương: 3.
 * Trang slide: 25–28.
 *
 * Mục đích: Raster đường tròn qua trung điểm.
 * Tham số đầu vào:
 * - FrameBuffer& image: Framebuffer đích; tọa độ pixel, gốc trên trái; bị ghi màu/độ sâu
 * - int xc: Hoành độ tâm, pixel
 * - int yc: Tung độ tâm, pixel
 * - int radius: Bán kính không âm; pixel cho raster, đơn vị thế giới cho mặt/collision
 * - Color color: Màu RGB 0..255 mỗi kênh
 * Giá trị trả về: Không; cập nhật dữ liệu đích.
 * Công thức sử dụng: p=1.25-r; Δp=2x+3 hoặc 2(x-y)+5.
 * Ý tưởng:
 * Bước 1: Bắt đầu (0,r).
 * Bước 2: đối xứng; chọn y hoặc y-1.
 * Bước 3: Trả kết quả hoặc ghi dữ liệu đích.
 * Ứng dụng trong game: Radar, vật chỉ thị.
 * Điều kiện và trường hợp đặc biệt: Dùng double tránh lỗi 5/4 chia nguyên.
 */
void drawCircleMidpoint(FrameBuffer &image, int xc, int yc, int radius, Color color)
{
    if (radius < 0)
    {
        return;
    }
    int x = 0, y = radius;
    double p = 1.25 - radius;
    while (x <= y)
    {
        putSymmetricPixels(image, xc, yc, x, y, color, true);
        if (p < 0)
        {
            p += 2 * x + 3;
        }
        else
        {
            p += 2 * (x - y) + 5;
            y--;
        }
        x++;
    }
}
/*
 * Tên thuật toán: drawEllipseMidpoint — Raster ellipse hai nhánh độc lập.
 * Chương: 3.
 * Trang slide: 39–44.
 *
 * Mục đích: Raster ellipse hai nhánh độc lập.
 * Tham số đầu vào:
 * - FrameBuffer& image: Framebuffer đích; tọa độ pixel, gốc trên trái; bị ghi màu/độ sâu
 * - int xc: Hoành độ tâm, pixel
 * - int yc: Tung độ tâm, pixel
 * - int a: Bán trục X; pixel ở ellipse, đơn vị thế giới ở ellipsoid
 * - int b: Bán trục Y; pixel ở ellipse, đơn vị thế giới ở ellipsoid
 * - Color color: Màu RGB 0..255 mỗi kênh
 * Giá trị trả về: Không; cập nhật dữ liệu đích.
 * Công thức sử dụng: F=b²x²+a²y²-a²b²; p1=b²-a²b+a²/4.
 * Ý tưởng:
 * Bước 1: Từ (0,b) đến x0.
 * Bước 2: từ (a,0) đến y0; đối xứng 4 điểm.
 * Bước 3: Trả kết quả hoặc ghi dữ liệu đích.
 * Ứng dụng trong game: Tâm ngắm và Lab.
 * Điều kiện và trường hợp đặc biệt: a hoặc b bằng 0 chuyển thành đoạn; âm bỏ qua.
 */
void drawEllipseMidpoint(FrameBuffer &image, int xc, int yc, int a, int b, Color color)
{
    if (a < 0 || b < 0)
    {
        return;
    }
    if (a == 0 || b == 0)
    {
        drawLineBresenham(image, xc - a, yc - b, xc + a, yc + b, color);
        return;
    }
    double a2 = double(a) * a, b2 = double(b) * b;
    double x0 = a2 / std::sqrt(a2 + b2), y0 = b2 / std::sqrt(a2 + b2);
    int x = 0, y = b;
    double p = b2 - a2 * b + 0.25 * a2;
    while (x <= x0)
    {
        putSymmetricPixels(image, xc, yc, x, y, color, false);
        if (p < 0)
        {
            p += (2 * x + 3) * b2;
        }
        else
        {
            p += (2 * x + 3) * b2 - 2 * a2 * (y - 1);
            y--;
        }
        x++;
    }
    x = a;
    y = 0;
    p = a2 - a * b2 + 0.25 * b2;
    while (y <= y0)
    {
        putSymmetricPixels(image, xc, yc, x, y, color, false);
        if (p < 0)
        {
            p += (2 * y + 3) * a2;
        }
        else
        {
            p += (2 * y + 3) * a2 - 2 * b2 * (x - 1);
            x--;
        }
        y++;
    }
}
/*
 * Tên thuật toán: regionCode — Mã hóa vị trí điểm so với cửa sổ.
 * Chương: 3.
 * Trang slide: 54–56.
 *
 * Mục đích: Mã hóa vị trí điểm so với cửa sổ.
 * Tham số đầu vào:
 * - Point2D point: Điểm/vector trong không gian đang xét
 * - Rect window: Cửa sổ xmin<=xmax, ymin<=ymax; biên bao gồm
 * Giá trị trả về: int; xem công thức và điều kiện bên dưới.
 * Công thức sử dụng: code=left|right|ymin|ymax.
 * Ý tưởng:
 * Bước 1: So từng tọa độ.
 * Bước 2: OR bit tương ứng.
 * Bước 3: Trả kết quả hoặc ghi dữ liệu đích.
 * Ứng dụng trong game: Các hàm xén và radar.
 * Điều kiện và trường hợp đặc biệt: Biên thuộc bên trong; màn hình y xuống nên gọi bit y-min/y-max.
 */
int regionCode(Point2D point, Rect window)
{
    int code = 0;
    if (point.x < window.xmin)
    {
        code |= 1;
    }
    if (point.x > window.xmax)
    {
        code |= 2;
    }
    if (point.y < window.ymin)
    {
        code |= 4;
    }
    if (point.y > window.ymax)
    {
        code |= 8;
    }
    return code;
}
/*
 * Tên thuật toán: clipLineCohenSutherland — Xén đoạn chính xác với hình chữ nhật.
 * Chương: 3.
 * Trang slide: 54–61.
 *
 * Mục đích: Xén đoạn chính xác với hình chữ nhật.
 * Tham số đầu vào:
 * - Point2D& first: Toán hạng/điểm đầu; với ma trận là biến đổi thực hiện trước
 * - Point2D& second: Toán hạng/điểm thứ hai; với ma trận là biến đổi thực hiện sau
 * - Rect window: Cửa sổ xmin<=xmax, ymin<=ymax; biên bao gồm
 * Giá trị trả về: bool; xem công thức và điều kiện bên dưới.
 * Công thức sử dụng: OR=0 nhận; AND!=0 loại; giao qua phương trình tham số.
 * Ý tưởng:
 * Bước 1: Tính mã.
 * Bước 2: nhận/loại; thay đầu ngoài bằng giao biên.
 * Bước 3: Trả kết quả hoặc ghi dữ liệu đích.
 * Ứng dụng trong game: Wireframe và radar.
 * Điều kiện và trường hợp đặc biệt: Giữ thứ tự đầu mút; chia 0 không xảy ra ở biên không thể bị cắt; tối đa 16 bước.
 */
bool clipLineCohenSutherland(Point2D &first, Point2D &second, Rect window)
{
    for (int iteration = 0; iteration < 16; iteration++)
    {
        int code1 = regionCode(first, window), code2 = regionCode(second, window);
        if ((code1 | code2) == 0)
        {
            return true;
        }
        if ((code1 & code2) != 0)
        {
            return false;
        }
        int code = code1 != 0 ? code1 : code2;
        Point2D point;
        double dx = second.x - first.x, dy = second.y - first.y;
        if (code & 1)
        {
            point.x = window.xmin;
            point.y = first.y + dy * (point.x - first.x) / dx;
        }
        else if (code & 2)
        {
            point.x = window.xmax;
            point.y = first.y + dy * (point.x - first.x) / dx;
        }
        else if (code & 4)
        {
            point.y = window.ymin;
            point.x = first.x + dx * (point.y - first.y) / dy;
        }
        else
        {
            point.y = window.ymax;
            point.x = first.x + dx * (point.y - first.y) / dy;
        }
        if (code == code1)
        {
            first = point;
        }
        else
        {
            second = point;
        }
    }
    return false;
}
/*
 * Tên thuật toán: clipLineBinarySubdivision — Xén đoạn bằng trung điểm và mã vùng.
 * Chương: 3.
 * Trang slide: 62–70.
 *
 * Mục đích: Xén đoạn bằng trung điểm và mã vùng.
 * Tham số đầu vào:
 * - Point2D& first: Toán hạng/điểm đầu; với ma trận là biến đổi thực hiện trước
 * - Point2D& second: Toán hạng/điểm thứ hai; với ma trận là biến đổi thực hiện sau
 * - Rect window: Cửa sổ xmin<=xmax, ymin<=ymax; biên bao gồm
 * Giá trị trả về: bool; xem công thức và điều kiện bên dưới.
 * Công thức sử dụng: M=(A+B)/2.
 * Ý tưởng:
 * Bước 1: Lấy đoạn từ stack.
 * Bước 2: nhận/loại; chia đôi đoạn còn nghi vấn.
 * Bước 3: Trả kết quả hoặc ghi dữ liệu đích.
 * Ứng dụng trong game: Lab xén 2D.
 * Điều kiện và trường hợp đặc biệt: Độ chính xác 1e-6 pixel thay ngưỡng 2 pixel của slide, tối đa 48 mức.
 */
bool clipLineBinarySubdivision(Point2D &first, Point2D &second, Rect window)
{
    struct Segment
    {
        Point2D first, second;
        int level;
    };
    std::vector<Segment> stack = {{first, second, 0}};
    std::vector<Point2D> accepted;
    while (!stack.empty())
    {
        Segment segment = stack.back();
        stack.pop_back();
        int code1 = regionCode(segment.first, window), code2 = regionCode(segment.second, window);
        if (code1 & code2)
        {
            continue;
        }
        if ((code1 | code2) == 0)
        {
            accepted.push_back(segment.first);
            accepted.push_back(segment.second);
            continue;
        }
        Point2D midpoint = {(segment.first.x + segment.second.x) / 2,
                            (segment.first.y + segment.second.y) / 2};
        // Sai số nhỏ hơn 1e-6 pixel; giữ điểm trong, không làm tràn vùng xén.
        if (segment.level >= 48 || std::abs(segment.first.x - segment.second.x) +
                                           std::abs(segment.first.y - segment.second.y) <
                                       1e-6)
        {
            if (code1 == 0)
            {
                accepted.push_back(segment.first);
            }
            if (code2 == 0)
            {
                accepted.push_back(segment.second);
            }
            if (regionCode(midpoint, window) == 0)
            {
                accepted.push_back(midpoint);
            }
            continue;
        }
        stack.push_back({midpoint, segment.second, segment.level + 1});
        stack.push_back({segment.first, midpoint, segment.level + 1});
    }
    if (accepted.empty())
    {
        return false;
    }
    first = accepted.front();
    second = accepted.back();
    return true;
}
/*
 * Tên thuật toán: clipPolygonSutherlandHodgman — Xén đa giác bằng bốn nửa mặt phẳng.
 * Chương: 3.
 * Trang slide: 73–76.
 *
 * Mục đích: Xén đa giác bằng bốn nửa mặt phẳng.
 * Tham số đầu vào:
 * - std::vector<Point2D> polygon: Danh sách đỉnh biên có thứ tự; đơn giản, không tự cắt
 * - Rect window: Cửa sổ xmin<=xmax, ymin<=ymax; biên bao gồm
 * Giá trị trả về: std::vector<Point2D>; xem công thức và điều kiện bên dưới.
 * Công thức sử dụng: P=A+t(B-A) tại biên.
 * Ý tưởng:
 * Bước 1: Duyệt trái/phải/ymin/ymax.
 * Bước 2: sinh giao khi đổi trong/ngoài; giữ đỉnh trong.
 * Bước 3: Trả kết quả hoặc ghi dữ liệu đích.
 * Ứng dụng trong game: Lab đa giác.
 * Điều kiện và trường hợp đặc biệt: Cửa sổ lồi; đa giác đơn; không cung cấp phân rã nhiều thành phần rời.
 */
std::vector<Point2D> clipPolygonSutherlandHodgman(std::vector<Point2D> polygon, Rect window)
{
    for (int edge = 0; edge < 4; edge++)
    {
        std::vector<Point2D> output;
        if (polygon.empty())
        {
            break;
        }
        int mask = 1 << edge;
        Point2D previous = polygon.back();
        for (Point2D current : polygon)
        {
            bool inside = (regionCode(current, window) & mask) == 0;
            bool wasInside = (regionCode(previous, window) & mask) == 0;
            if (inside != wasInside)
            {
                double boundary = edge == 0   ? window.xmin
                                  : edge == 1 ? window.xmax
                                  : edge == 2 ? window.ymin
                                              : window.ymax;
                double start = edge < 2 ? previous.x : previous.y;
                double end = edge < 2 ? current.x : current.y;
                double t = (boundary - start) / (end - start);
                output.push_back({previous.x + t * (current.x - previous.x),
                                  previous.y + t * (current.y - previous.y)});
            }
            if (inside)
            {
                output.push_back(current);
            }
            previous = current;
        }
        polygon = output;
    }
    return polygon;
}
/*
 * Tên thuật toán: fillPolygonScanline — Tô đa giác theo quy tắc chẵn lẻ.
 * Chương: 3.
 * Trang slide: 80–82.
 *
 * Mục đích: Tô đa giác theo quy tắc chẵn lẻ.
 * Tham số đầu vào:
 * - FrameBuffer& image: Framebuffer đích; tọa độ pixel, gốc trên trái; bị ghi màu/độ sâu
 * - const std::vector<Point2D>& polygon: Danh sách đỉnh biên có thứ tự; đơn giản, không tự cắt
 * - Color color: Màu RGB 0..255 mỗi kênh
 * Giá trị trả về: Không; cập nhật dữ liệu đích.
 * Công thức sử dụng: x=xa+(y-ya)(xb-xa)/(yb-ya).
 * Ý tưởng:
 * Bước 1: Lấy scan=y+0.5.
 * Bước 2: tìm giao cạnh nửa mở; sắp xếp; tô từng cặp.
 * Bước 3: Trả kết quả hoặc ghi dữ liệu đích.
 * Ứng dụng trong game: Panel và thanh trạng thái.
 * Điều kiện và trường hợp đặc biệt: Hỗ trợ đa giác đơn lõm; bỏ cạnh ngang; chặn pixel ngoài ảnh.
 */
void fillPolygonScanline(FrameBuffer &image, const std::vector<Point2D> &polygon, Color color)
{
    if (polygon.size() < 3)
    {
        return;
    }
    double minimumY = polygon[0].y;
    double maximumY = polygon[0].y;
    for (Point2D point : polygon)
    {
        minimumY = std::min(minimumY, point.y);
        maximumY = std::max(maximumY, point.y);
    }
    int firstRow = int(std::clamp(std::floor(minimumY), 0.0, double(image.height)));
    int lastRow = int(std::clamp(std::ceil(maximumY), -1.0, double(image.height - 1)));
    std::vector<double> intersections;
    intersections.reserve(polygon.size());
    // Chỉ quét các hàng có thể cắt đa giác; giữ nguyên quy tắc scanline của slide.
    for (int y = firstRow; y <= lastRow; y++)
    {
        intersections.clear();
        double scan = y + 0.5;
        Point2D previous = polygon.back();
        for (Point2D current : polygon)
        {
            // Nửa mở: bỏ cạnh ngang, tránh đếm đỉnh hai lần.
            if ((previous.y <= scan && current.y > scan) ||
                (current.y <= scan && previous.y > scan))
            {
                intersections.push_back(previous.x + (scan - previous.y) *
                                                         (current.x - previous.x) /
                                                         (current.y - previous.y));
            }
            previous = current;
        }
        std::sort(intersections.begin(), intersections.end());
        for (size_t index = 0; index + 1 < intersections.size(); index += 2)
        {
            for (int x = std::max(0, int(std::ceil(intersections[index] - 0.5)));
                 x <= std::min(image.width - 1, int(std::floor(intersections[index + 1] - 0.5)));
                 x++)
            {
                image.putPixel(x, y, color);
            }
        }
    }
}
/*
 * Tên thuật toán: boundaryFill — Loang bốn láng giềng bằng stack.
 * Chương: 3.
 * Trang slide: 83–88.
 *
 * Mục đích: Loang bốn láng giềng bằng stack.
 * Tham số đầu vào:
 * - FrameBuffer& image: Framebuffer đích; tọa độ pixel, gốc trên trái; bị ghi màu/độ sâu
 * - int x: Hoành độ pixel hoặc điểm xét, theo không gian hàm gọi
 * - int y: Tung độ pixel hoặc điểm xét, theo không gian hàm gọi
 * - Color fill: Màu tô RGB
 * - Color boundary: Màu biên RGB, khác màu tô
 * Giá trị trả về: Không; cập nhật dữ liệu đích.
 * Công thức sử dụng: pixel!=boundary && pixel!=fill.
 * Ý tưởng:
 * Bước 1: Đẩy seed.
 * Bước 2: pop; tô nếu hợp lệ; đẩy 4 láng giềng.
 * Bước 3: Trả kết quả hoặc ghi dữ liệu đích.
 * Ứng dụng trong game: Lab Boundary Fill.
 * Điều kiện và trường hợp đặc biệt: Vùng cần biên kín; vector thay ngăn xếp lời gọi; bộ nhớ O(số pixel).
 */
void boundaryFill(FrameBuffer &image, int x, int y, Color fill, Color boundary)
{
    std::vector<Point2D> stack = {{double(x), double(y)}};
    while (!stack.empty())
    {
        Point2D point = stack.back();
        stack.pop_back();
        x = int(point.x);
        y = int(point.y);
        if (!image.contains(x, y))
        {
            continue;
        }
        Color old = image.getPixel(x, y);
        if (sameColor(old, fill) || sameColor(old, boundary))
        {
            continue;
        }
        image.putPixel(x, y, fill);
        stack.push_back({double(x - 1), double(y)});
        stack.push_back({double(x + 1), double(y)});
        stack.push_back({double(x), double(y - 1)});
        stack.push_back({double(x), double(y + 1)});
    }
}
/*
 * Tên thuật toán: identity2D — Tạo ma trận đơn vị 3×3.
 * Chương: 3.
 * Trang slide: 120–121.
 *
 * Mục đích: Tạo ma trận đơn vị 3×3.
 * Tham số đầu vào:
 * - Không.
 * Giá trị trả về: Matrix3; xem công thức và điều kiện bên dưới.
 * Công thức sử dụng: Iii=1.
 * Ý tưởng:
 * Bước 1: Khởi tạo 0.
 * Bước 2: đặt đường chéo 1.
 * Bước 3: Trả kết quả hoặc ghi dữ liệu đích.
 * Ứng dụng trong game: Biến đổi HUD.
 * Điều kiện và trường hợp đặc biệt: Không làm thay đổi điểm.
 */
Matrix3 identity2D()
{
    Matrix3 matrix;
    for (int index = 0; index < 3; index++)
    {
        matrix.value[index][index] = 1;
    }
    return matrix;
}
/*
 * Tên thuật toán: combine2D — Kết hợp hai ma trận vector hàng.
 * Chương: 3.
 * Trang slide: 105,123.
 *
 * Mục đích: Kết hợp hai ma trận vector hàng.
 * Tham số đầu vào:
 * - Matrix3 first: Toán hạng/điểm đầu; với ma trận là biến đổi thực hiện trước
 * - Matrix3 second: Toán hạng/điểm thứ hai; với ma trận là biến đổi thực hiện sau
 * Giá trị trả về: Matrix3; xem công thức và điều kiện bên dưới.
 * Công thức sử dụng: Cij=Σ Aik Bkj.
 * Ý tưởng:
 * Bước 1: Ba vòng lặp hàng/cột/chỉ số chung.
 * Bước 2: Áp dụng công thức lên các phần tử đầu vào.
 * Bước 3: Trả kết quả hoặc ghi dữ liệu đích.
 * Ứng dụng trong game: Kim radar, Lab.
 * Điều kiện và trường hợp đặc biệt: first thực hiện trước second.
 */
Matrix3 combine2D(Matrix3 first, Matrix3 second)
{
    Matrix3 result;
    for (int row = 0; row < 3; row++)
    {
        for (int column = 0; column < 3; column++)
        {
            for (int index = 0; index < 3; index++)
            {
                result.value[row][column] += first.value[row][index] * second.value[index][column];
            }
        }
    }
    return result;
}
/*
 * Tên thuật toán: translate2D — Ma trận tịnh tiến 2D.
 * Chương: 3.
 * Trang slide: 112,120–121.
 *
 * Mục đích: Ma trận tịnh tiến 2D.
 * Tham số đầu vào:
 * - double tx: Độ dời X, cùng đơn vị điểm
 * - double ty: Độ dời Y, cùng đơn vị điểm
 * Giá trị trả về: Matrix3; xem công thức và điều kiện bên dưới.
 * Công thức sử dụng: M20=tx; M21=ty.
 * Ý tưởng:
 * Bước 1: Lấy đơn vị.
 * Bước 2: đặt hàng cuối.
 * Bước 3: Trả kết quả hoặc ghi dữ liệu đích.
 * Ứng dụng trong game: Radar.
 * Điều kiện và trường hợp đặc biệt: Đơn vị pixel hoặc không gian gọi.
 */
Matrix3 translate2D(double tx, double ty)
{
    Matrix3 matrix = identity2D();
    matrix.value[2][0] = tx;
    matrix.value[2][1] = ty;
    return matrix;
}
/*
 * Tên thuật toán: scale2D — Ma trận tỷ lệ 2D.
 * Chương: 3.
 * Trang slide: 113,121.
 *
 * Mục đích: Ma trận tỷ lệ 2D.
 * Tham số đầu vào:
 * - double sx: Hệ số tỷ lệ trục X, không đơn vị
 * - double sy: Hệ số tỷ lệ trục Y, không đơn vị
 * Giá trị trả về: Matrix3; xem công thức và điều kiện bên dưới.
 * Công thức sử dụng: x'=sx*x; y'=sy*y.
 * Ý tưởng:
 * Bước 1: Lấy đơn vị.
 * Bước 2: đổi đường chéo.
 * Bước 3: Trả kết quả hoặc ghi dữ liệu đích.
 * Ứng dụng trong game: Lab.
 * Điều kiện và trường hợp đặc biệt: Hệ số 0 làm suy biến; âm phản chiếu.
 */
Matrix3 scale2D(double sx, double sy)
{
    Matrix3 matrix = identity2D();
    matrix.value[0][0] = sx;
    matrix.value[1][1] = sy;
    return matrix;
}
/*
 * Tên thuật toán: rotate2D — Ma trận quay 2D quanh gốc.
 * Chương: 3.
 * Trang slide: 117,121.
 *
 * Mục đích: Ma trận quay 2D quanh gốc.
 * Tham số đầu vào:
 * - double theta: Góc radian; quay dương theo quy tắc bàn tay phải ở thế giới
 * Giá trị trả về: Matrix3; xem công thức và điều kiện bên dưới.
 * Công thức sử dụng: x'=x cosθ-y sinθ; y'=x sinθ+y cosθ.
 * Ý tưởng:
 * Bước 1: Đặt cos đường chéo.
 * Bước 2: sin ở hai vị trí đối dấu.
 * Bước 3: Trả kết quả hoặc ghi dữ liệu đích.
 * Ứng dụng trong game: Radar và Lab.
 * Điều kiện và trường hợp đặc biệt: theta radian; trục màn hình y xuống làm quay dương nhìn theo chiều kim đồng hồ.
 */
Matrix3 rotate2D(double theta)
{
    Matrix3 matrix = identity2D();
    matrix.value[0][0] = matrix.value[1][1] = std::cos(theta);
    matrix.value[0][1] = std::sin(theta);
    matrix.value[1][0] = -std::sin(theta);
    return matrix;
}
/*
 * Tên thuật toán: transform2D — Biến đổi điểm bằng ma trận thuần nhất.
 * Chương: 3.
 * Trang slide: 120–123.
 *
 * Mục đích: Biến đổi điểm bằng ma trận thuần nhất.
 * Tham số đầu vào:
 * - Point2D point: Điểm/vector trong không gian đang xét
 * - Matrix3 matrix: Ma trận affine theo quy ước vector hàng
 * Giá trị trả về: Point2D; xem công thức và điều kiện bên dưới.
 * Công thức sử dụng: Q=[x y 1]M.
 * Ý tưởng:
 * Bước 1: Nhân từng cột.
 * Bước 2: cộng tịnh tiến.
 * Bước 3: Trả kết quả hoặc ghi dữ liệu đích.
 * Ứng dụng trong game: Radar, Lab.
 * Điều kiện và trường hợp đặc biệt: Chỉ dùng ma trận affine.
 */
Point2D transform2D(Point2D point, Matrix3 matrix)
{
    return {point.x * matrix.value[0][0] + point.y * matrix.value[1][0] + matrix.value[2][0],
            point.x * matrix.value[0][1] + point.y * matrix.value[1][1] + matrix.value[2][1]};
}
