# Giải thích thuật toán và ví dụ tính tay

Các trang và công thức gốc xem SLIDE_MAPPING.md. Tài liệu dùng đúng thuật toán đang được game/Lab gọi. Mỗi mục có bài toán, ý tưởng, công thức, bước, code, biến, ví dụ, độ phức tạp, hạn chế và ứng dụng.

## Các hiệu chỉnh quan trọng

Vector hàng Q=P.M. Không chuyển ngầm sang vector cột. Normal được tính từ đỉnh sau model; ma trận phản chiếu có định thức âm cần đảo dấu normal để giữ mặt ngoài. Camera dùng công thức chương 4 trang 45. Với chiếu phối cảnh, nội suy tuyến tính trên màn hình tương đương nội suy 1/z và thuộc tính/z rồi chia lại. Barycentric là cách tính cùng trọng số affine của nội suy cạnh/dòng quét, giúp xử lý thống nhất tam giác xoay tùy ý.

Trang 14 chương 4: sau Rx(phi), k trở thành (kx,0,d) nên cos(theta)=d/|k|, không phải kz/|k|. Dùng atan2(kx,d) và hoàn tác giữ đúng chuỗi căn trục trong slide. Trang 33 chương 6: nếu AP/PD=m thì t=AP/AD=m/(1+m); không dùng trực tiếp tỷ số đoạn làm trọng số. Các biểu thức 1/4,5/4 trong C++ phải là số thực để không bị chia nguyên.

## drawLineBresenham

1. **Bài toán:** Vẽ đoạn thẳng trên lưới nguyên.
2. **Ý tưởng:** Đổi octant; khởi tạo p; chọn pixel và cập nhật p.
3. **Công thức:** `p=2dy-dx; Δp=2dy hoặc 2(dy-dx)`. Chương 3, trang 12–16; nơi ghi bổ sung là kỹ thuật triển khai, không nhận là nguyên văn slide.
4. **Các bước:** 1) Đổi octant; 2) khởi tạo p; 3) chọn pixel và cập nhật p.
5. **Mã tương ứng:** `graphics/Chapter3_2D.cpp`, hàm `drawLineBresenham`; vị trí dòng cập nhật trong CODE_MAP.md.

```cpp
void drawLineBresenham(FrameBuffer& image,int x1,int y1,int x2,int y2,Color color) {
    // Hoán đổi x,y đưa đường dốc về trường hợp 0<=|m|<=1 của slide.
    bool steep=std::abs(y2-y1)>std::abs(x2-x1);
    if(steep) { std::swap(x1,y1); std::swap(x2,y2); }
    if(x1>x2) { std::swap(x1,x2); std::swap(y1,y2); }
    int dx=x2-x1,dy=std::abs(y2-y1),step=y2>=y1?1:-1;
    int p=2*dy-dx;
    for(int x=x1,y=y1;x<=x2;x++) {
        if(steep) image.putPixel(y,x,color); else image.putPixel(x,y,color);
        if(p>=0) { y+=step; p+=2*(dy-dx); } else p+=2*dy;
```

6. **Đọc các dòng quan trọng:** p=2dy-dx; Δp=2dy hoặc 2(dy-dx); Hoán đổi trục cho dốc đứng; step=-1 cho dốc âm; điểm trùng vẽ một pixel. Tham số và biến cục bộ đối chiếu FUNCTION_REFERENCE.md; vòng lặp đi theo số pixel, số mẫu hoặc các phần tử ma trận đúng như thân hàm.
7. **Ví dụ:** Đoạn (0,0)→(5,3): dx=5,dy=3,p0=1. Vẽ (0,0); p>=0 chọn (1,1), p=-3; tiếp chọn (2,1), p=3; rồi (3,2), p=-1; (4,2), p=5; (5,3).
8. **Độ phức tạp:** O(max(|dx|,|dy|)) thời gian, O(1) bộ nhớ.
9. **Ưu điểm và hạn chế:** Cài đặt trực tiếp, dễ đặt breakpoint và thay tham số. Hoán đổi trục cho dốc đứng; step=-1 cho dốc âm; điểm trùng vẽ một pixel.
10. **Lý do dùng:** Cạnh wireframe, HUD; game và Lab dùng chung hàm.

## drawLineMidpoint

1. **Bài toán:** Chọn pixel bằng dấu hàm ẩn tại trung điểm.
2. **Ý tưởng:** Đổi octant; tính p; tăng y khi p>=0.
3. **Công thức:** `p=F(x+1,y+1/2)=dy-dx/2`. Chương 3, trang 17–18; nơi ghi bổ sung là kỹ thuật triển khai, không nhận là nguyên văn slide.
4. **Các bước:** 1) Đổi octant; 2) tính p; 3) tăng y khi p>=0.
5. **Mã tương ứng:** `graphics/Chapter3_2D.cpp`, hàm `drawLineMidpoint`; vị trí dòng cập nhật trong CODE_MAP.md.

```cpp
void drawLineMidpoint(FrameBuffer& image,int x1,int y1,int x2,int y2,Color color) {
    bool steep=std::abs(y2-y1)>std::abs(x2-x1);
    if(steep) { std::swap(x1,y1); std::swap(x2,y2); }
    if(x1>x2) { std::swap(x1,x2); std::swap(y1,y2); }
    int dx=x2-x1,dy=std::abs(y2-y1),step=y2>=y1?1:-1;
    // p=2F(x+1,y+1/2); cùng truy hồi với Bresenham nhưng suy ra từ hàm ẩn.
    double p=dy-0.5*dx;
    int y=y1;
    for(int x=x1;x<=x2;x++) {
        if(steep) image.putPixel(y,x,color); else image.putPixel(x,y,color);
```

6. **Đọc các dòng quan trọng:** p=F(x+1,y+1/2)=dy-dx/2; Nhân p với 2 thu đúng biến quyết định trong slide. Tham số và biến cục bộ đối chiếu FUNCTION_REFERENCE.md; vòng lặp đi theo số pixel, số mẫu hoặc các phần tử ma trận đúng như thân hàm.
7. **Ví dụ:** Cùng đoạn (0,0)→(5,3): p0=3-2.5=0.5; mọi p bằng một nửa Bresenham nên cùng dấu và cùng pixel.
8. **Độ phức tạp:** O(max(|dx|,|dy|)), O(1).
9. **Ưu điểm và hạn chế:** Cài đặt trực tiếp, dễ đặt breakpoint và thay tham số. Nhân p với 2 thu đúng biến quyết định trong slide.
10. **Lý do dùng:** Tâm ngắm, Lab; game và Lab dùng chung hàm.

## putSymmetricPixels

1. **Bài toán:** Phản chiếu một điểm thành 4 hoặc 8 điểm.
2. **Ý tưởng:** Vẽ 4 điểm; nếu eight thì đổi x,y.
3. **Công thức:** `(±x,±y); thêm (±y,±x)`. Chương 3, trang 20,30; nơi ghi bổ sung là kỹ thuật triển khai, không nhận là nguyên văn slide.
4. **Các bước:** 1) Vẽ 4 điểm; 2) nếu eight thì đổi x,y.
5. **Mã tương ứng:** `graphics/Chapter3_2D.cpp`, hàm `putSymmetricPixels`; vị trí dòng cập nhật trong CODE_MAP.md.

```cpp
void putSymmetricPixels(FrameBuffer& image,int xc,int yc,int x,int y,Color color,bool eight) {
    image.putPixel(xc+x,yc+y,color); image.putPixel(xc-x,yc+y,color);
    image.putPixel(xc+x,yc-y,color); image.putPixel(xc-x,yc-y,color);
    if(eight) putSymmetricPixels(image,xc,yc,y,x,color,false);
}
```

6. **Đọc các dòng quan trọng:** (±x,±y); thêm (±y,±x); Pixel trùng trên trục được ghi cùng màu. Tham số và biến cục bộ đối chiếu FUNCTION_REFERENCE.md; vòng lặp đi theo số pixel, số mẫu hoặc các phần tử ma trận đúng như thân hàm.
7. **Ví dụ:** Thay tham số trong Lab hoặc xem lời gọi cụ thể tại FUNCTION_REFERENCE.md. (±x,±y); thêm (±y,±x); đầu ra được xây dựng trực tiếp theo biểu thức này, không gọi primitive 3D tự động.
8. **Độ phức tạp:** O(1) với số thành phần cố định; nếu hàm thao tác lưới/danh sách thì tỷ lệ theo số phần tử đầu vào như vòng lặp trong code.
9. **Ưu điểm và hạn chế:** Cài đặt trực tiếp, dễ đặt breakpoint và thay tham số. Pixel trùng trên trục được ghi cùng màu.
10. **Lý do dùng:** Tròn, ellipse; game và Lab dùng chung hàm.

## drawCircleBresenham

1. **Bài toán:** Raster đường tròn bằng sai số nguyên.
2. **Ý tưởng:** Bắt đầu (0,r); vẽ 8 điểm; cập nhật tới x>y.
3. **Công thức:** `p=3-2r; Δp=4x+6 hoặc 4(x-y)+10`. Chương 3, trang 21–24; nơi ghi bổ sung là kỹ thuật triển khai, không nhận là nguyên văn slide.
4. **Các bước:** 1) Bắt đầu (0,r); 2) vẽ 8 điểm; 3) cập nhật tới x>y.
5. **Mã tương ứng:** `graphics/Chapter3_2D.cpp`, hàm `drawCircleBresenham`; vị trí dòng cập nhật trong CODE_MAP.md.

```cpp
void drawCircleBresenham(FrameBuffer& image,int xc,int yc,int radius,Color color) {
    if(radius<0) return;
    int x=0,y=radius,p=3-2*radius;
    while(x<=y) {
        putSymmetricPixels(image,xc,yc,x,y,color,true);
        if(p<0) p+=4*x+6;
        else { p+=4*(x-y)+10; y--; }
        x++;
    }
}
```

6. **Đọc các dòng quan trọng:** p=3-2r; Δp=4x+6 hoặc 4(x-y)+10; r<0 bỏ qua; r=0 vẽ tâm. Tham số và biến cục bộ đối chiếu FUNCTION_REFERENCE.md; vòng lặp đi theo số pixel, số mẫu hoặc các phần tử ma trận đúng như thân hàm.
7. **Ví dụ:** r=5,p0=3-10=-7. Sau bước x=0: p=-1,(1,5); sau x=1: p=9,(2,5); giảm y rồi x tăng để đến (3,4).
8. **Độ phức tạp:** O(r), O(1).
9. **Ưu điểm và hạn chế:** Cài đặt trực tiếp, dễ đặt breakpoint và thay tham số. r<0 bỏ qua; r=0 vẽ tâm.
10. **Lý do dùng:** Radar, Lab; game và Lab dùng chung hàm.

## drawCircleMidpoint

1. **Bài toán:** Raster đường tròn qua trung điểm.
2. **Ý tưởng:** Bắt đầu (0,r); đối xứng; chọn y hoặc y-1.
3. **Công thức:** `p=1.25-r; Δp=2x+3 hoặc 2(x-y)+5`. Chương 3, trang 25–28; nơi ghi bổ sung là kỹ thuật triển khai, không nhận là nguyên văn slide.
4. **Các bước:** 1) Bắt đầu (0,r); 2) đối xứng; 3) chọn y hoặc y-1.
5. **Mã tương ứng:** `graphics/Chapter3_2D.cpp`, hàm `drawCircleMidpoint`; vị trí dòng cập nhật trong CODE_MAP.md.

```cpp
void drawCircleMidpoint(FrameBuffer& image,int xc,int yc,int radius,Color color) {
    if(radius<0) return;
    int x=0,y=radius;
    double p=1.25-radius;
    while(x<=y) {
        putSymmetricPixels(image,xc,yc,x,y,color,true);
        if(p<0) p+=2*x+3;
        else { p+=2*(x-y)+5; y--; }
        x++;
    }
```

6. **Đọc các dòng quan trọng:** p=1.25-r; Δp=2x+3 hoặc 2(x-y)+5; Dùng double tránh lỗi 5/4 chia nguyên. Tham số và biến cục bộ đối chiếu FUNCTION_REFERENCE.md; vòng lặp đi theo số pixel, số mẫu hoặc các phần tử ma trận đúng như thân hàm.
7. **Ví dụ:** r=5: (x,y)=(0,5),p=-3.75. Chọn (1,5),p=-0.75; chọn (2,5),p=4.25; giảm y để được (3,4),p=3.25. Mỗi điểm phản chiếu thành 8 điểm.
8. **Độ phức tạp:** O(r), O(1).
9. **Ưu điểm và hạn chế:** Cài đặt trực tiếp, dễ đặt breakpoint và thay tham số. Dùng double tránh lỗi 5/4 chia nguyên.
10. **Lý do dùng:** Radar, vật chỉ thị; game và Lab dùng chung hàm.

## drawEllipseMidpoint

1. **Bài toán:** Raster ellipse hai nhánh độc lập.
2. **Ý tưởng:** Từ (0,b) đến x0; từ (a,0) đến y0; đối xứng 4 điểm.
3. **Công thức:** `F=b²x²+a²y²-a²b²; p1=b²-a²b+a²/4`. Chương 3, trang 39–44; nơi ghi bổ sung là kỹ thuật triển khai, không nhận là nguyên văn slide.
4. **Các bước:** 1) Từ (0,b) đến x0; 2) từ (a,0) đến y0; 3) đối xứng 4 điểm.
5. **Mã tương ứng:** `graphics/Chapter3_2D.cpp`, hàm `drawEllipseMidpoint`; vị trí dòng cập nhật trong CODE_MAP.md.

```cpp
void drawEllipseMidpoint(FrameBuffer& image,int xc,int yc,int a,int b,Color color) {
    if(a<0 || b<0) return;
    if(a==0 || b==0) { drawLineBresenham(image,xc-a,yc-b,xc+a,yc+b,color); return; }
    double a2=double(a)*a,b2=double(b)*b;
    double x0=a2/std::sqrt(a2+b2),y0=b2/std::sqrt(a2+b2);
    int x=0,y=b;
    double p=b2-a2*b+0.25*a2;
    while(x<=x0) {
        putSymmetricPixels(image,xc,yc,x,y,color,false);
        if(p<0) p+=(2*x+3)*b2;
```

6. **Đọc các dòng quan trọng:** F=b²x²+a²y²-a²b²; p1=b²-a²b+a²/4; a hoặc b bằng 0 chuyển thành đoạn; âm bỏ qua. Tham số và biến cục bộ đối chiếu FUNCTION_REFERENCE.md; vòng lặp đi theo số pixel, số mẫu hoặc các phần tử ma trận đúng như thân hàm.
7. **Ví dụ:** a=6,b=4: a²=36,b²=16,p1=16-144+9=-119. Nhánh đầu chọn (1,4),p=-71; (2,4),p=9; lần tiếp giảm y. x0=36/sqrt(52)≈4.99.
8. **Độ phức tạp:** O(a+b), O(1).
9. **Ưu điểm và hạn chế:** Cài đặt trực tiếp, dễ đặt breakpoint và thay tham số. a hoặc b bằng 0 chuyển thành đoạn; âm bỏ qua.
10. **Lý do dùng:** Tâm ngắm và Lab; game và Lab dùng chung hàm.

## regionCode

1. **Bài toán:** Mã hóa vị trí điểm so với cửa sổ.
2. **Ý tưởng:** So từng tọa độ; OR bit tương ứng.
3. **Công thức:** `code=left|right|ymin|ymax`. Chương 3, trang 54–56; nơi ghi bổ sung là kỹ thuật triển khai, không nhận là nguyên văn slide.
4. **Các bước:** 1) So từng tọa độ; 2) OR bit tương ứng.
5. **Mã tương ứng:** `graphics/Chapter3_2D.cpp`, hàm `regionCode`; vị trí dòng cập nhật trong CODE_MAP.md.

```cpp
int regionCode(Point2D point,Rect window) {
    int code=0;
    if(point.x<window.xmin) code|=1;
    if(point.x>window.xmax) code|=2;
    if(point.y<window.ymin) code|=4;
    if(point.y>window.ymax) code|=8;
    return code;
}
```

6. **Đọc các dòng quan trọng:** code=left|right|ymin|ymax; Biên thuộc bên trong; màn hình y xuống nên gọi bit y-min/y-max. Tham số và biến cục bộ đối chiếu FUNCTION_REFERENCE.md; vòng lặp đi theo số pixel, số mẫu hoặc các phần tử ma trận đúng như thân hàm.
7. **Ví dụ:** Thay tham số trong Lab hoặc xem lời gọi cụ thể tại FUNCTION_REFERENCE.md. code=left|right|ymin|ymax; đầu ra được xây dựng trực tiếp theo biểu thức này, không gọi primitive 3D tự động.
8. **Độ phức tạp:** O(1) với số thành phần cố định; nếu hàm thao tác lưới/danh sách thì tỷ lệ theo số phần tử đầu vào như vòng lặp trong code.
9. **Ưu điểm và hạn chế:** Cài đặt trực tiếp, dễ đặt breakpoint và thay tham số. Biên thuộc bên trong; màn hình y xuống nên gọi bit y-min/y-max.
10. **Lý do dùng:** Các hàm xén và radar; game và Lab dùng chung hàm.

## clipLineCohenSutherland

1. **Bài toán:** Xén đoạn chính xác với hình chữ nhật.
2. **Ý tưởng:** Tính mã; nhận/loại; thay đầu ngoài bằng giao biên.
3. **Công thức:** `OR=0 nhận; AND!=0 loại; giao qua phương trình tham số`. Chương 3, trang 54–61; nơi ghi bổ sung là kỹ thuật triển khai, không nhận là nguyên văn slide.
4. **Các bước:** 1) Tính mã; 2) nhận/loại; 3) thay đầu ngoài bằng giao biên.
5. **Mã tương ứng:** `graphics/Chapter3_2D.cpp`, hàm `clipLineCohenSutherland`; vị trí dòng cập nhật trong CODE_MAP.md.

```cpp
bool clipLineCohenSutherland(Point2D& first,Point2D& second,Rect window) {
    for(int iteration=0;iteration<16;iteration++) {
        int code1=regionCode(first,window),code2=regionCode(second,window);
        if((code1|code2)==0) return true;
        if((code1&code2)!=0) return false;
        int code=code1!=0?code1:code2;
        Point2D point;
        double dx=second.x-first.x,dy=second.y-first.y;
        if(code&1) { point.x=window.xmin; point.y=first.y+dy*(point.x-first.x)/dx; }
        else if(code&2) { point.x=window.xmax; point.y=first.y+dy*(point.x-first.x)/dx; }
```

6. **Đọc các dòng quan trọng:** OR=0 nhận; AND!=0 loại; giao qua phương trình tham số; Giữ thứ tự đầu mút; chia 0 không xảy ra ở biên không thể bị cắt; tối đa 16 bước. Tham số và biến cục bộ đối chiếu FUNCTION_REFERENCE.md; vòng lặp đi theo số pixel, số mẫu hoặc các phần tử ma trận đúng như thân hàm.
7. **Ví dụ:** Cửa sổ [10,30]×[10,30], A=(0,20) có code1=1, B=(40,20) code2=2. AND=0 chưa loại. Giao trái (10,20), giao phải (30,20); cả hai mã 0 nên nhận.
8. **Độ phức tạp:** Số bước bị chặn 16, O(1) bộ nhớ.
9. **Ưu điểm và hạn chế:** Cài đặt trực tiếp, dễ đặt breakpoint và thay tham số. Giữ thứ tự đầu mút; chia 0 không xảy ra ở biên không thể bị cắt; tối đa 16 bước.
10. **Lý do dùng:** Wireframe và radar; game và Lab dùng chung hàm.

## clipLineBinarySubdivision

1. **Bài toán:** Xén đoạn bằng trung điểm và mã vùng.
2. **Ý tưởng:** Lấy đoạn từ stack; nhận/loại; chia đôi đoạn còn nghi vấn.
3. **Công thức:** `M=(A+B)/2`. Chương 3, trang 62–70; nơi ghi bổ sung là kỹ thuật triển khai, không nhận là nguyên văn slide.
4. **Các bước:** 1) Lấy đoạn từ stack; 2) nhận/loại; 3) chia đôi đoạn còn nghi vấn.
5. **Mã tương ứng:** `graphics/Chapter3_2D.cpp`, hàm `clipLineBinarySubdivision`; vị trí dòng cập nhật trong CODE_MAP.md.

```cpp
bool clipLineBinarySubdivision(Point2D& first,Point2D& second,Rect window) {
    struct Segment { Point2D first,second; int level; };
    std::vector<Segment> stack={{first,second,0}};
    std::vector<Point2D> accepted;
    while(!stack.empty()) {
        Segment segment=stack.back(); stack.pop_back();
        int code1=regionCode(segment.first,window),code2=regionCode(segment.second,window);
        if(code1&code2) continue;
        if((code1|code2)==0) { accepted.push_back(segment.first); accepted.push_back(segment.second); continue; }
        Point2D midpoint={(segment.first.x+segment.second.x)/2,(segment.first.y+segment.second.y)/2};
```

6. **Đọc các dòng quan trọng:** M=(A+B)/2; Độ chính xác 1e-6 pixel thay ngưỡng 2 pixel của slide, tối đa 48 mức. Tham số và biến cục bộ đối chiếu FUNCTION_REFERENCE.md; vòng lặp đi theo số pixel, số mẫu hoặc các phần tử ma trận đúng như thân hàm.
7. **Ví dụ:** Cửa sổ như trên, A=(0,20),B=(40,20), trung điểm (20,20) trong. Chia nửa trái tiến dần tới x=10 và nửa phải tới x=30; bản cài đặt dùng sai số 1e-6 thay 2 pixel.
8. **Độ phức tạp:** Thường O(log(L/epsilon)) ở biên; stack tối đa 48 mức, phần nhận được gom vào vector.
9. **Ưu điểm và hạn chế:** Cài đặt trực tiếp, dễ đặt breakpoint và thay tham số. Độ chính xác 1e-6 pixel thay ngưỡng 2 pixel của slide, tối đa 48 mức.
10. **Lý do dùng:** Lab xén 2D; game và Lab dùng chung hàm.

## clipPolygonSutherlandHodgman

1. **Bài toán:** Xén đa giác bằng bốn nửa mặt phẳng.
2. **Ý tưởng:** Duyệt trái/phải/ymin/ymax; sinh giao khi đổi trong/ngoài; giữ đỉnh trong.
3. **Công thức:** `P=A+t(B-A) tại biên`. Chương 3, trang 73–76; nơi ghi bổ sung là kỹ thuật triển khai, không nhận là nguyên văn slide.
4. **Các bước:** 1) Duyệt trái/phải/ymin/ymax; 2) sinh giao khi đổi trong/ngoài; 3) giữ đỉnh trong.
5. **Mã tương ứng:** `graphics/Chapter3_2D.cpp`, hàm `clipPolygonSutherlandHodgman`; vị trí dòng cập nhật trong CODE_MAP.md.

```cpp
std::vector<Point2D> clipPolygonSutherlandHodgman(std::vector<Point2D> polygon,Rect window) {
    for(int edge=0;edge<4;edge++) {
        std::vector<Point2D> output;
        if(polygon.empty()) break;
        int mask=1<<edge;
        Point2D previous=polygon.back();
        for(Point2D current:polygon) {
            bool inside=(regionCode(current,window)&mask)==0;
            bool wasInside=(regionCode(previous,window)&mask)==0;
            if(inside!=wasInside) {
```

6. **Đọc các dòng quan trọng:** P=A+t(B-A) tại biên; Cửa sổ lồi; đa giác đơn; không cung cấp phân rã nhiều thành phần rời. Tham số và biến cục bộ đối chiếu FUNCTION_REFERENCE.md; vòng lặp đi theo số pixel, số mẫu hoặc các phần tử ma trận đúng như thân hàm.
7. **Ví dụ:** Thay tham số trong Lab hoặc xem lời gọi cụ thể tại FUNCTION_REFERENCE.md. P=A+t(B-A) tại biên; đầu ra được xây dựng trực tiếp theo biểu thức này, không gọi primitive 3D tự động.
8. **Độ phức tạp:** O(n) với 4 biên cố định; O(n) lưu đỉnh.
9. **Ưu điểm và hạn chế:** Cài đặt trực tiếp, dễ đặt breakpoint và thay tham số. Cửa sổ lồi; đa giác đơn; không cung cấp phân rã nhiều thành phần rời.
10. **Lý do dùng:** Lab đa giác; game và Lab dùng chung hàm.

## fillPolygonScanline

1. **Bài toán:** Tô đa giác theo quy tắc chẵn lẻ.
2. **Ý tưởng:** Lấy scan=y+0.5; tìm giao cạnh nửa mở; sắp xếp; tô từng cặp.
3. **Công thức:** `x=xa+(y-ya)(xb-xa)/(yb-ya)`. Chương 3, trang 80–82; nơi ghi bổ sung là kỹ thuật triển khai, không nhận là nguyên văn slide.
4. **Các bước:** 1) Lấy scan=y+0.5; 2) tìm giao cạnh nửa mở; 3) sắp xếp; 4) tô từng cặp.
5. **Mã tương ứng:** `graphics/Chapter3_2D.cpp`, hàm `fillPolygonScanline`; vị trí dòng cập nhật trong CODE_MAP.md.

```cpp
void fillPolygonScanline(FrameBuffer& image,const std::vector<Point2D>& polygon,Color color) {
    if(polygon.size()<3) return;
    for(int y=0;y<image.height;y++) {
        std::vector<double> intersections;
        double scan=y+0.5;
        Point2D previous=polygon.back();
        for(Point2D current:polygon) {
            // Nửa mở: bỏ cạnh ngang, tránh đếm đỉnh hai lần.
            if((previous.y<=scan && current.y>scan)||(current.y<=scan && previous.y>scan))
                intersections.push_back(previous.x+(scan-previous.y)*(current.x-previous.x)/(current.y-previous.y));
```

6. **Đọc các dòng quan trọng:** x=xa+(y-ya)(xb-xa)/(yb-ya); Hỗ trợ đa giác đơn lõm; bỏ cạnh ngang; chặn pixel ngoài ảnh. Tham số và biến cục bộ đối chiếu FUNCTION_REFERENCE.md; vòng lặp đi theo số pixel, số mẫu hoặc các phần tử ma trận đúng như thân hàm.
7. **Ví dụ:** Hình vuông (10,10),(30,10),(30,30),(10,30). Tại scan=10.5 có x1=10,x2=30; tâm pixel 10.5..29.5 nằm trong. 20 hàng ×20 cột=400 pixel như test.
8. **Độ phức tạp:** O(H*(n+k log k)+số pixel tô), O(k) mỗi dòng; bản dễ hiểu chưa dùng Active Edge Table.
9. **Ưu điểm và hạn chế:** Cài đặt trực tiếp, dễ đặt breakpoint và thay tham số. Hỗ trợ đa giác đơn lõm; bỏ cạnh ngang; chặn pixel ngoài ảnh.
10. **Lý do dùng:** Panel và thanh trạng thái; game và Lab dùng chung hàm.

## boundaryFill

1. **Bài toán:** Loang bốn láng giềng bằng stack.
2. **Ý tưởng:** Đẩy seed; pop; tô nếu hợp lệ; đẩy 4 láng giềng.
3. **Công thức:** `pixel!=boundary && pixel!=fill`. Chương 3, trang 83–88; nơi ghi bổ sung là kỹ thuật triển khai, không nhận là nguyên văn slide.
4. **Các bước:** 1) Đẩy seed; 2) pop; 3) tô nếu hợp lệ; 4) đẩy 4 láng giềng.
5. **Mã tương ứng:** `graphics/Chapter3_2D.cpp`, hàm `boundaryFill`; vị trí dòng cập nhật trong CODE_MAP.md.

```cpp
void boundaryFill(FrameBuffer& image,int x,int y,Color fill,Color boundary) {
    std::vector<Point2D> stack={{double(x),double(y)}};
    while(!stack.empty()) {
        Point2D point=stack.back(); stack.pop_back(); x=int(point.x); y=int(point.y);
        if(!image.contains(x,y)) continue;
        Color old=image.getPixel(x,y);
        if(sameColor(old,fill)||sameColor(old,boundary)) continue;
        image.putPixel(x,y,fill);
        stack.push_back({double(x-1),double(y)}); stack.push_back({double(x+1),double(y)});
        stack.push_back({double(x),double(y-1)}); stack.push_back({double(x),double(y+1)});
```

6. **Đọc các dòng quan trọng:** pixel!=boundary && pixel!=fill; Vùng cần biên kín; vector thay ngăn xếp lời gọi; bộ nhớ O(số pixel). Tham số và biến cục bộ đối chiếu FUNCTION_REFERENCE.md; vòng lặp đi theo số pixel, số mẫu hoặc các phần tử ma trận đúng như thân hàm.
7. **Ví dụ:** Thay tham số trong Lab hoặc xem lời gọi cụ thể tại FUNCTION_REFERENCE.md. pixel!=boundary && pixel!=fill; đầu ra được xây dựng trực tiếp theo biểu thức này, không gọi primitive 3D tự động.
8. **Độ phức tạp:** O(số pixel trong vùng), O(số pixel) stack tường minh.
9. **Ưu điểm và hạn chế:** Cài đặt trực tiếp, dễ đặt breakpoint và thay tham số. Vùng cần biên kín; vector thay ngăn xếp lời gọi; bộ nhớ O(số pixel).
10. **Lý do dùng:** Lab Boundary Fill; game và Lab dùng chung hàm.

## identity2D

1. **Bài toán:** Tạo ma trận đơn vị 3×3.
2. **Ý tưởng:** Khởi tạo 0; đặt đường chéo 1.
3. **Công thức:** `Iii=1`. Chương 3, trang 120–121; nơi ghi bổ sung là kỹ thuật triển khai, không nhận là nguyên văn slide.
4. **Các bước:** 1) Khởi tạo 0; 2) đặt đường chéo 1.
5. **Mã tương ứng:** `graphics/Chapter3_2D.cpp`, hàm `identity2D`; vị trí dòng cập nhật trong CODE_MAP.md.

```cpp
Matrix3 identity2D() { Matrix3 matrix; for(int index=0;index<3;index++) matrix.value[index][index]=1; return matrix; }
```

6. **Đọc các dòng quan trọng:** Iii=1; Không làm thay đổi điểm. Tham số và biến cục bộ đối chiếu FUNCTION_REFERENCE.md; vòng lặp đi theo số pixel, số mẫu hoặc các phần tử ma trận đúng như thân hàm.
7. **Ví dụ:** Thay tham số trong Lab hoặc xem lời gọi cụ thể tại FUNCTION_REFERENCE.md. Iii=1; đầu ra được xây dựng trực tiếp theo biểu thức này, không gọi primitive 3D tự động.
8. **Độ phức tạp:** O(1) với số thành phần cố định; nếu hàm thao tác lưới/danh sách thì tỷ lệ theo số phần tử đầu vào như vòng lặp trong code.
9. **Ưu điểm và hạn chế:** Cài đặt trực tiếp, dễ đặt breakpoint và thay tham số. Không làm thay đổi điểm.
10. **Lý do dùng:** Biến đổi HUD; game và Lab dùng chung hàm.

## combine2D

1. **Bài toán:** Kết hợp hai ma trận vector hàng.
2. **Ý tưởng:** Ba vòng lặp hàng/cột/chỉ số chung.
3. **Công thức:** `Cij=Σ Aik Bkj`. Chương 3, trang 105,123; nơi ghi bổ sung là kỹ thuật triển khai, không nhận là nguyên văn slide.
4. **Các bước:** 1) Ba vòng lặp hàng/cột/chỉ số chung.
5. **Mã tương ứng:** `graphics/Chapter3_2D.cpp`, hàm `combine2D`; vị trí dòng cập nhật trong CODE_MAP.md.

```cpp
Matrix3 combine2D(Matrix3 first,Matrix3 second) {
    Matrix3 result;
    for(int row=0;row<3;row++) for(int column=0;column<3;column++) for(int index=0;index<3;index++) result.value[row][column]+=first.value[row][index]*second.value[index][column];
    return result;
}
```

6. **Đọc các dòng quan trọng:** Cij=Σ Aik Bkj; first thực hiện trước second. Tham số và biến cục bộ đối chiếu FUNCTION_REFERENCE.md; vòng lặp đi theo số pixel, số mẫu hoặc các phần tử ma trận đúng như thân hàm.
7. **Ví dụ:** Thay tham số trong Lab hoặc xem lời gọi cụ thể tại FUNCTION_REFERENCE.md. Cij=Σ Aik Bkj; đầu ra được xây dựng trực tiếp theo biểu thức này, không gọi primitive 3D tự động.
8. **Độ phức tạp:** O(1) với số thành phần cố định; nếu hàm thao tác lưới/danh sách thì tỷ lệ theo số phần tử đầu vào như vòng lặp trong code.
9. **Ưu điểm và hạn chế:** Cài đặt trực tiếp, dễ đặt breakpoint và thay tham số. first thực hiện trước second.
10. **Lý do dùng:** Kim radar, Lab; game và Lab dùng chung hàm.

## translate2D

1. **Bài toán:** Ma trận tịnh tiến 2D.
2. **Ý tưởng:** Lấy đơn vị; đặt hàng cuối.
3. **Công thức:** `M20=tx; M21=ty`. Chương 3, trang 112,120–121; nơi ghi bổ sung là kỹ thuật triển khai, không nhận là nguyên văn slide.
4. **Các bước:** 1) Lấy đơn vị; 2) đặt hàng cuối.
5. **Mã tương ứng:** `graphics/Chapter3_2D.cpp`, hàm `translate2D`; vị trí dòng cập nhật trong CODE_MAP.md.

```cpp
Matrix3 translate2D(double tx,double ty) { Matrix3 matrix=identity2D(); matrix.value[2][0]=tx; matrix.value[2][1]=ty; return matrix; }
```

6. **Đọc các dòng quan trọng:** M20=tx; M21=ty; Đơn vị pixel hoặc không gian gọi. Tham số và biến cục bộ đối chiếu FUNCTION_REFERENCE.md; vòng lặp đi theo số pixel, số mẫu hoặc các phần tử ma trận đúng như thân hàm.
7. **Ví dụ:** Thay tham số trong Lab hoặc xem lời gọi cụ thể tại FUNCTION_REFERENCE.md. M20=tx; M21=ty; đầu ra được xây dựng trực tiếp theo biểu thức này, không gọi primitive 3D tự động.
8. **Độ phức tạp:** O(1) với số thành phần cố định; nếu hàm thao tác lưới/danh sách thì tỷ lệ theo số phần tử đầu vào như vòng lặp trong code.
9. **Ưu điểm và hạn chế:** Cài đặt trực tiếp, dễ đặt breakpoint và thay tham số. Đơn vị pixel hoặc không gian gọi.
10. **Lý do dùng:** Radar; game và Lab dùng chung hàm.

## rotate2D

1. **Bài toán:** Ma trận quay 2D quanh gốc.
2. **Ý tưởng:** Đặt cos đường chéo; sin ở hai vị trí đối dấu.
3. **Công thức:** `x'=x cosθ-y sinθ; y'=x sinθ+y cosθ`. Chương 3, trang 117,121; nơi ghi bổ sung là kỹ thuật triển khai, không nhận là nguyên văn slide.
4. **Các bước:** 1) Đặt cos đường chéo; 2) sin ở hai vị trí đối dấu.
5. **Mã tương ứng:** `graphics/Chapter3_2D.cpp`, hàm `rotate2D`; vị trí dòng cập nhật trong CODE_MAP.md.

```cpp
Matrix3 rotate2D(double theta) {
    Matrix3 matrix=identity2D(); matrix.value[0][0]=matrix.value[1][1]=std::cos(theta);
    matrix.value[0][1]=std::sin(theta); matrix.value[1][0]=-std::sin(theta); return matrix;
}
```

6. **Đọc các dòng quan trọng:** x'=x cosθ-y sinθ; y'=x sinθ+y cosθ; theta radian; trục màn hình y xuống làm quay dương nhìn theo chiều kim đồng hồ. Tham số và biến cục bộ đối chiếu FUNCTION_REFERENCE.md; vòng lặp đi theo số pixel, số mẫu hoặc các phần tử ma trận đúng như thân hàm.
7. **Ví dụ:** Thay tham số trong Lab hoặc xem lời gọi cụ thể tại FUNCTION_REFERENCE.md. x'=x cosθ-y sinθ; y'=x sinθ+y cosθ; đầu ra được xây dựng trực tiếp theo biểu thức này, không gọi primitive 3D tự động.
8. **Độ phức tạp:** O(1) với số thành phần cố định; nếu hàm thao tác lưới/danh sách thì tỷ lệ theo số phần tử đầu vào như vòng lặp trong code.
9. **Ưu điểm và hạn chế:** Cài đặt trực tiếp, dễ đặt breakpoint và thay tham số. theta radian; trục màn hình y xuống làm quay dương nhìn theo chiều kim đồng hồ.
10. **Lý do dùng:** Radar và Lab; game và Lab dùng chung hàm.

## scale2D

1. **Bài toán:** Ma trận tỷ lệ 2D.
2. **Ý tưởng:** Lấy đơn vị; đổi đường chéo.
3. **Công thức:** `x'=sx*x; y'=sy*y`. Chương 3, trang 113,121; nơi ghi bổ sung là kỹ thuật triển khai, không nhận là nguyên văn slide.
4. **Các bước:** 1) Lấy đơn vị; 2) đổi đường chéo.
5. **Mã tương ứng:** `graphics/Chapter3_2D.cpp`, hàm `scale2D`; vị trí dòng cập nhật trong CODE_MAP.md.

```cpp
Matrix3 scale2D(double sx,double sy) { Matrix3 matrix=identity2D(); matrix.value[0][0]=sx; matrix.value[1][1]=sy; return matrix; }
```

6. **Đọc các dòng quan trọng:** x'=sx*x; y'=sy*y; Hệ số 0 làm suy biến; âm phản chiếu. Tham số và biến cục bộ đối chiếu FUNCTION_REFERENCE.md; vòng lặp đi theo số pixel, số mẫu hoặc các phần tử ma trận đúng như thân hàm.
7. **Ví dụ:** Thay tham số trong Lab hoặc xem lời gọi cụ thể tại FUNCTION_REFERENCE.md. x'=sx*x; y'=sy*y; đầu ra được xây dựng trực tiếp theo biểu thức này, không gọi primitive 3D tự động.
8. **Độ phức tạp:** O(1) với số thành phần cố định; nếu hàm thao tác lưới/danh sách thì tỷ lệ theo số phần tử đầu vào như vòng lặp trong code.
9. **Ưu điểm và hạn chế:** Cài đặt trực tiếp, dễ đặt breakpoint và thay tham số. Hệ số 0 làm suy biến; âm phản chiếu.
10. **Lý do dùng:** Lab; game và Lab dùng chung hàm.

## transform2D

1. **Bài toán:** Biến đổi điểm bằng ma trận thuần nhất.
2. **Ý tưởng:** Nhân từng cột; cộng tịnh tiến.
3. **Công thức:** `Q=[x y 1]M`. Chương 3, trang 120–123; nơi ghi bổ sung là kỹ thuật triển khai, không nhận là nguyên văn slide.
4. **Các bước:** 1) Nhân từng cột; 2) cộng tịnh tiến.
5. **Mã tương ứng:** `graphics/Chapter3_2D.cpp`, hàm `transform2D`; vị trí dòng cập nhật trong CODE_MAP.md.

```cpp
Point2D transform2D(Point2D point,Matrix3 matrix) {
    return {point.x*matrix.value[0][0]+point.y*matrix.value[1][0]+matrix.value[2][0],point.x*matrix.value[0][1]+point.y*matrix.value[1][1]+matrix.value[2][1]};
}
```

6. **Đọc các dòng quan trọng:** Q=[x y 1]M; Chỉ dùng ma trận affine. Tham số và biến cục bộ đối chiếu FUNCTION_REFERENCE.md; vòng lặp đi theo số pixel, số mẫu hoặc các phần tử ma trận đúng như thân hàm.
7. **Ví dụ:** Thay tham số trong Lab hoặc xem lời gọi cụ thể tại FUNCTION_REFERENCE.md. Q=[x y 1]M; đầu ra được xây dựng trực tiếp theo biểu thức này, không gọi primitive 3D tự động.
8. **Độ phức tạp:** O(1) với số thành phần cố định; nếu hàm thao tác lưới/danh sách thì tỷ lệ theo số phần tử đầu vào như vòng lặp trong code.
9. **Ưu điểm và hạn chế:** Cài đặt trực tiếp, dễ đặt breakpoint và thay tham số. Chỉ dùng ma trận affine.
10. **Lý do dùng:** Radar, Lab; game và Lab dùng chung hàm.

## identity3D

1. **Bài toán:** Tạo ma trận đơn vị 4×4.
2. **Ý tưởng:** Khởi tạo 0; đặt bốn đường chéo.
3. **Công thức:** `Iii=1`. Chương 4, trang 5; nơi ghi bổ sung là kỹ thuật triển khai, không nhận là nguyên văn slide.
4. **Các bước:** 1) Khởi tạo 0; 2) đặt bốn đường chéo.
5. **Mã tương ứng:** `graphics/Chapter4_3D.cpp`, hàm `identity3D`; vị trí dòng cập nhật trong CODE_MAP.md.

```cpp
Matrix4 identity3D() {
    Matrix4 matrix;
    for(int index=0;index<4;index++) matrix.value[index][index]=1;
    return matrix;
}
```

6. **Đọc các dòng quan trọng:** Iii=1; Không có phép chiếu trong ma trận này. Tham số và biến cục bộ đối chiếu FUNCTION_REFERENCE.md; vòng lặp đi theo số pixel, số mẫu hoặc các phần tử ma trận đúng như thân hàm.
7. **Ví dụ:** Thay tham số trong Lab hoặc xem lời gọi cụ thể tại FUNCTION_REFERENCE.md. Iii=1; đầu ra được xây dựng trực tiếp theo biểu thức này, không gọi primitive 3D tự động.
8. **Độ phức tạp:** O(1) với số thành phần cố định; nếu hàm thao tác lưới/danh sách thì tỷ lệ theo số phần tử đầu vào như vòng lặp trong code.
9. **Ưu điểm và hạn chế:** Cài đặt trực tiếp, dễ đặt breakpoint và thay tham số. Không có phép chiếu trong ma trận này.
10. **Lý do dùng:** Toàn bộ pipeline; game và Lab dùng chung hàm.

## combine3D

1. **Bài toán:** Kết hợp ma trận vector hàng.
2. **Ý tưởng:** Ba vòng lặp; trả tích first*second.
3. **Công thức:** `Cij=Σ Aik Bkj`. Chương 4, trang 16; nơi ghi bổ sung là kỹ thuật triển khai, không nhận là nguyên văn slide.
4. **Các bước:** 1) Ba vòng lặp; 2) trả tích first*second.
5. **Mã tương ứng:** `graphics/Chapter4_3D.cpp`, hàm `combine3D`; vị trí dòng cập nhật trong CODE_MAP.md.

```cpp
Matrix4 combine3D(Matrix4 first,Matrix4 second) {
    Matrix4 result;
    for(int row=0;row<4;row++) for(int column=0;column<4;column++)
        for(int index=0;index<4;index++) result.value[row][column]+=first.value[row][index]*second.value[index][column];
    return result;
}
```

6. **Đọc các dòng quan trọng:** Cij=Σ Aik Bkj; Thứ tự không giao hoán. Tham số và biến cục bộ đối chiếu FUNCTION_REFERENCE.md; vòng lặp đi theo số pixel, số mẫu hoặc các phần tử ma trận đúng như thân hàm.
7. **Ví dụ:** Thay tham số trong Lab hoặc xem lời gọi cụ thể tại FUNCTION_REFERENCE.md. Cij=Σ Aik Bkj; đầu ra được xây dựng trực tiếp theo biểu thức này, không gọi primitive 3D tự động.
8. **Độ phức tạp:** O(1) với số thành phần cố định; nếu hàm thao tác lưới/danh sách thì tỷ lệ theo số phần tử đầu vào như vòng lặp trong code.
9. **Ưu điểm và hạn chế:** Cài đặt trực tiếp, dễ đặt breakpoint và thay tham số. Thứ tự không giao hoán.
10. **Lý do dùng:** Model, camera; game và Lab dùng chung hàm.

## transform3D

1. **Bài toán:** Áp dụng affine 3D lên điểm.
2. **Ý tưởng:** Lập input; nhân từng cột; trả xyz.
3. **Công thức:** `Q=[x y z 1]M`. Chương 4, trang 5–16; nơi ghi bổ sung là kỹ thuật triển khai, không nhận là nguyên văn slide.
4. **Các bước:** 1) Lập input; 2) nhân từng cột; 3) trả xyz.
5. **Mã tương ứng:** `graphics/Chapter4_3D.cpp`, hàm `transform3D`; vị trí dòng cập nhật trong CODE_MAP.md.

```cpp
Point3D transform3D(Point3D point,Matrix4 matrix) {
    double input[4]={point.x,point.y,point.z,1},output[4]{};
    for(int column=0;column<4;column++) for(int row=0;row<4;row++) output[column]+=input[row]*matrix.value[row][column];
    return {output[0],output[1],output[2]};
}
```

6. **Đọc các dòng quan trọng:** Q=[x y z 1]M; API affine; phép chiếu được xử lý riêng. Tham số và biến cục bộ đối chiếu FUNCTION_REFERENCE.md; vòng lặp đi theo số pixel, số mẫu hoặc các phần tử ma trận đúng như thân hàm.
7. **Ví dụ:** Thay tham số trong Lab hoặc xem lời gọi cụ thể tại FUNCTION_REFERENCE.md. Q=[x y z 1]M; đầu ra được xây dựng trực tiếp theo biểu thức này, không gọi primitive 3D tự động.
8. **Độ phức tạp:** O(1) với số thành phần cố định; nếu hàm thao tác lưới/danh sách thì tỷ lệ theo số phần tử đầu vào như vòng lặp trong code.
9. **Ưu điểm và hạn chế:** Cài đặt trực tiếp, dễ đặt breakpoint và thay tham số. API affine; phép chiếu được xử lý riêng.
10. **Lý do dùng:** Mọi đỉnh; game và Lab dùng chung hàm.

## translate3D

1. **Bài toán:** Tịnh tiến 3D.
2. **Ý tưởng:** Đơn vị; đặt hàng cuối.
3. **Công thức:** `M30=tx; M31=ty; M32=tz`. Chương 4, trang 6; nơi ghi bổ sung là kỹ thuật triển khai, không nhận là nguyên văn slide.
4. **Các bước:** 1) Đơn vị; 2) đặt hàng cuối.
5. **Mã tương ứng:** `graphics/Chapter4_3D.cpp`, hàm `translate3D`; vị trí dòng cập nhật trong CODE_MAP.md.

```cpp
Matrix4 translate3D(double tx,double ty,double tz) {
    Matrix4 matrix=identity3D(); matrix.value[3][0]=tx; matrix.value[3][1]=ty; matrix.value[3][2]=tz; return matrix;
}
```

6. **Đọc các dòng quan trọng:** M30=tx; M31=ty; M32=tz; Độ dời theo đơn vị thế giới. Tham số và biến cục bộ đối chiếu FUNCTION_REFERENCE.md; vòng lặp đi theo số pixel, số mẫu hoặc các phần tử ma trận đúng như thân hàm.
7. **Ví dụ:** Thay tham số trong Lab hoặc xem lời gọi cụ thể tại FUNCTION_REFERENCE.md. M30=tx; M31=ty; M32=tz; đầu ra được xây dựng trực tiếp theo biểu thức này, không gọi primitive 3D tự động.
8. **Độ phức tạp:** O(1) với số thành phần cố định; nếu hàm thao tác lưới/danh sách thì tỷ lệ theo số phần tử đầu vào như vòng lặp trong code.
9. **Ưu điểm và hạn chế:** Cài đặt trực tiếp, dễ đặt breakpoint và thay tham số. Độ dời theo đơn vị thế giới.
10. **Lý do dùng:** Vị trí đối tượng; game và Lab dùng chung hàm.

## scale3D

1. **Bài toán:** Tỷ lệ 3D quanh gốc.
2. **Ý tưởng:** Đơn vị; đổi ba phần tử đường chéo.
3. **Công thức:** `diag(sx,sy,sz,1)`. Chương 4, trang 9–10; nơi ghi bổ sung là kỹ thuật triển khai, không nhận là nguyên văn slide.
4. **Các bước:** 1) Đơn vị; 2) đổi ba phần tử đường chéo.
5. **Mã tương ứng:** `graphics/Chapter4_3D.cpp`, hàm `scale3D`; vị trí dòng cập nhật trong CODE_MAP.md.

```cpp
Matrix4 scale3D(double sx,double sy,double sz) {
    Matrix4 matrix=identity3D(); matrix.value[0][0]=sx; matrix.value[1][1]=sy; matrix.value[2][2]=sz; return matrix;
}
```

6. **Đọc các dòng quan trọng:** diag(sx,sy,sz,1); Normal được tính lại từ đỉnh world để đúng khi tỷ lệ không đều. Tham số và biến cục bộ đối chiếu FUNCTION_REFERENCE.md; vòng lặp đi theo số pixel, số mẫu hoặc các phần tử ma trận đúng như thân hàm.
7. **Ví dụ:** Thay tham số trong Lab hoặc xem lời gọi cụ thể tại FUNCTION_REFERENCE.md. diag(sx,sy,sz,1); đầu ra được xây dựng trực tiếp theo biểu thức này, không gọi primitive 3D tự động.
8. **Độ phức tạp:** O(1) với số thành phần cố định; nếu hàm thao tác lưới/danh sách thì tỷ lệ theo số phần tử đầu vào như vòng lặp trong code.
9. **Ưu điểm và hạn chế:** Cài đặt trực tiếp, dễ đặt breakpoint và thay tham số. Normal được tính lại từ đỉnh world để đúng khi tỷ lệ không đều.
10. **Lý do dùng:** Mô hình Boss, phi thuyền; game và Lab dùng chung hàm.

## reflect3D

1. **Bài toán:** Đối xứng qua các mặt tọa độ.
2. **Ý tưởng:** Chọn dấu ba trục; gọi scale3D.
3. **Công thức:** `Tỷ lệ trục bị lật bằng -1`. Chương 4, trang 7–8; nơi ghi bổ sung là kỹ thuật triển khai, không nhận là nguyên văn slide.
4. **Các bước:** 1) Chọn dấu ba trục; 2) gọi scale3D.
5. **Mã tương ứng:** `graphics/Chapter4_3D.cpp`, hàm `reflect3D`; vị trí dòng cập nhật trong CODE_MAP.md.

```cpp
Matrix4 reflect3D(bool flipX,bool flipY,bool flipZ) { return scale3D(flipX?-1:1,flipY?-1:1,flipZ?-1:1); }
```

6. **Đọc các dòng quan trọng:** Tỷ lệ trục bị lật bằng -1; Renderer xét dấu định thức để giữ pháp tuyến hướng ngoài. Tham số và biến cục bộ đối chiếu FUNCTION_REFERENCE.md; vòng lặp đi theo số pixel, số mẫu hoặc các phần tử ma trận đúng như thân hàm.
7. **Ví dụ:** Thay tham số trong Lab hoặc xem lời gọi cụ thể tại FUNCTION_REFERENCE.md. Tỷ lệ trục bị lật bằng -1; đầu ra được xây dựng trực tiếp theo biểu thức này, không gọi primitive 3D tự động.
8. **Độ phức tạp:** O(1) với số thành phần cố định; nếu hàm thao tác lưới/danh sách thì tỷ lệ theo số phần tử đầu vào như vòng lặp trong code.
9. **Ưu điểm và hạn chế:** Cài đặt trực tiếp, dễ đặt breakpoint và thay tham số. Renderer xét dấu định thức để giữ pháp tuyến hướng ngoài.
10. **Lý do dùng:** Lab 3D; game và Lab dùng chung hàm.

## rotateX

1. **Bài toán:** Quay quanh X.
2. **Ý tưởng:** Đặt cos và sin theo vector hàng.
3. **Công thức:** `y'=y cosθ-z sinθ; z'=y sinθ+z cosθ`. Chương 4, trang 11–12; nơi ghi bổ sung là kỹ thuật triển khai, không nhận là nguyên văn slide.
4. **Các bước:** 1) Đặt cos và sin theo vector hàng.
5. **Mã tương ứng:** `graphics/Chapter4_3D.cpp`, hàm `rotateX`; vị trí dòng cập nhật trong CODE_MAP.md.

```cpp
Matrix4 rotateX(double theta) {
    Matrix4 matrix=identity3D(); matrix.value[1][1]=matrix.value[2][2]=std::cos(theta);
    matrix.value[1][2]=std::sin(theta); matrix.value[2][1]=-std::sin(theta); return matrix;
}
```

6. **Đọc các dòng quan trọng:** y'=y cosθ-z sinθ; z'=y sinθ+z cosθ; theta radian, thuận tay phải. Tham số và biến cục bộ đối chiếu FUNCTION_REFERENCE.md; vòng lặp đi theo số pixel, số mẫu hoặc các phần tử ma trận đúng như thân hàm.
7. **Ví dụ:** Thay tham số trong Lab hoặc xem lời gọi cụ thể tại FUNCTION_REFERENCE.md. y'=y cosθ-z sinθ; z'=y sinθ+z cosθ; đầu ra được xây dựng trực tiếp theo biểu thức này, không gọi primitive 3D tự động.
8. **Độ phức tạp:** O(1) với số thành phần cố định; nếu hàm thao tác lưới/danh sách thì tỷ lệ theo số phần tử đầu vào như vòng lặp trong code.
9. **Ưu điểm và hạn chế:** Cài đặt trực tiếp, dễ đặt breakpoint và thay tham số. theta radian, thuận tay phải.
10. **Lý do dùng:** Động cơ, Lab; game và Lab dùng chung hàm.

## rotateY

1. **Bài toán:** Quay quanh Y.
2. **Ý tưởng:** Đặt cos và sin theo vector hàng.
3. **Công thức:** `x'=x cosθ+z sinθ; z'=-x sinθ+z cosθ`. Chương 4, trang 11–12; nơi ghi bổ sung là kỹ thuật triển khai, không nhận là nguyên văn slide.
4. **Các bước:** 1) Đặt cos và sin theo vector hàng.
5. **Mã tương ứng:** `graphics/Chapter4_3D.cpp`, hàm `rotateY`; vị trí dòng cập nhật trong CODE_MAP.md.

```cpp
Matrix4 rotateY(double theta) {
    Matrix4 matrix=identity3D(); matrix.value[0][0]=matrix.value[2][2]=std::cos(theta);
    matrix.value[0][2]=-std::sin(theta); matrix.value[2][0]=std::sin(theta); return matrix;
}
```

6. **Đọc các dòng quan trọng:** x'=x cosθ+z sinθ; z'=-x sinθ+z cosθ; theta radian. Tham số và biến cục bộ đối chiếu FUNCTION_REFERENCE.md; vòng lặp đi theo số pixel, số mẫu hoặc các phần tử ma trận đúng như thân hàm.
7. **Ví dụ:** Thay tham số trong Lab hoặc xem lời gọi cụ thể tại FUNCTION_REFERENCE.md. x'=x cosθ+z sinθ; z'=-x sinθ+z cosθ; đầu ra được xây dựng trực tiếp theo biểu thức này, không gọi primitive 3D tự động.
8. **Độ phức tạp:** O(1) với số thành phần cố định; nếu hàm thao tác lưới/danh sách thì tỷ lệ theo số phần tử đầu vào như vòng lặp trong code.
9. **Ưu điểm và hạn chế:** Cài đặt trực tiếp, dễ đặt breakpoint và thay tham số. theta radian.
10. **Lý do dùng:** Độ nghiêng tàu, Lab; game và Lab dùng chung hàm.

## rotateZ

1. **Bài toán:** Quay quanh Z.
2. **Ý tưởng:** Đặt cos và sin theo vector hàng.
3. **Công thức:** `x'=x cosθ-y sinθ; y'=x sinθ+y cosθ`. Chương 4, trang 11–12; nơi ghi bổ sung là kỹ thuật triển khai, không nhận là nguyên văn slide.
4. **Các bước:** 1) Đặt cos và sin theo vector hàng.
5. **Mã tương ứng:** `graphics/Chapter4_3D.cpp`, hàm `rotateZ`; vị trí dòng cập nhật trong CODE_MAP.md.

```cpp
Matrix4 rotateZ(double theta) {
    Matrix4 matrix=identity3D(); matrix.value[0][0]=matrix.value[1][1]=std::cos(theta);
    matrix.value[0][1]=std::sin(theta); matrix.value[1][0]=-std::sin(theta); return matrix;
}
```

6. **Đọc các dòng quan trọng:** x'=x cosθ-y sinθ; y'=x sinθ+y cosθ; theta radian. Tham số và biến cục bộ đối chiếu FUNCTION_REFERENCE.md; vòng lặp đi theo số pixel, số mẫu hoặc các phần tử ma trận đúng như thân hàm.
7. **Ví dụ:** P=(1,0,0),theta=pi/2: x'=1*0-0*1=0, y'=1*1+0*0=1, z'=0. P.Rz=(0,1,0).
8. **Độ phức tạp:** O(1) với số thành phần cố định; nếu hàm thao tác lưới/danh sách thì tỷ lệ theo số phần tử đầu vào như vòng lặp trong code.
9. **Ưu điểm và hạn chế:** Cài đặt trực tiếp, dễ đặt breakpoint và thay tham số. theta radian.
10. **Lý do dùng:** Menu và vật quay; game và Lab dùng chung hàm.

## rotateAxis

1. **Bài toán:** Quay quanh đường thẳng qua hai điểm.
2. **Ý tưởng:** Dịch trục; căn về Z; quay; hoàn tác.
3. **Công thức:** `T(-P0)Rx(phi)Ry(-a)Rz(theta)Ry(a)Rx(-phi)T(P0)`. Chương 4, trang 13–14; nơi ghi bổ sung là kỹ thuật triển khai, không nhận là nguyên văn slide.
4. **Các bước:** 1) Dịch trục; 2) căn về Z; 3) quay; 4) hoàn tác.
5. **Mã tương ứng:** `graphics/Chapter4_3D.cpp`, hàm `rotateAxis`; vị trí dòng cập nhật trong CODE_MAP.md.

```cpp
Matrix4 rotateAxis(Point3D first,Point3D second,double theta) {
    Vector3D axis=subtract(second,first);
    double length=std::sqrt(dot(axis,axis));
    if(length<EPS) return identity3D();
    double d=std::sqrt(axis.y*axis.y+axis.z*axis.z);
    double phi=d<EPS?0:std::atan2(axis.y,axis.z);
    double angle=std::atan2(axis.x,d);
    Matrix4 matrix=translate3D(-first.x,-first.y,-first.z);
    matrix=combine3D(matrix,rotateX(phi)); matrix=combine3D(matrix,rotateY(-angle));
    matrix=combine3D(matrix,rotateZ(theta)); matrix=combine3D(matrix,rotateY(angle));
```

6. **Đọc các dòng quan trọng:** T(-P0)Rx(phi)Ry(-a)Rz(theta)Ry(a)Rx(-phi)T(P0); d=sqrt(ky²+kz²), a=atan2(kx,d); trục 0 trả đơn vị; sửa lỗi cos trong slide. Tham số và biến cục bộ đối chiếu FUNCTION_REFERENCE.md; vòng lặp đi theo số pixel, số mẫu hoặc các phần tử ma trận đúng như thân hàm.
7. **Ví dụ:** Trục từ (1,0,0) đến (1,0,1), quay pi/2: P=(2,0,0) dịch về (1,0,0), trục đã trùng Z, quay thành (0,1,0), dịch lại thành (1,1,0).
8. **Độ phức tạp:** O(1) với số thành phần cố định; nếu hàm thao tác lưới/danh sách thì tỷ lệ theo số phần tử đầu vào như vòng lặp trong code.
9. **Ưu điểm và hạn chế:** Cài đặt trực tiếp, dễ đặt breakpoint và thay tham số. d=sqrt(ky²+kz²), a=atan2(kx,d); trục 0 trả đơn vị; sửa lỗi cos trong slide.
10. **Lý do dùng:** Lab trục bất kỳ; game và Lab dùng chung hàm.

## cameraMatrix

1. **Bài toán:** Đổi thế giới sang camera theo slide.
2. **Ý tưởng:** Tạo ba cột cơ sở; đặt khoảng cách ở hàng cuối.
3. **Công thức:** `x0=-x sinθ+y cosθ; z0=-x cosθ cosφ-y sinθ cosφ-z sinφ+R`. Chương 4, trang 38–45; nơi ghi bổ sung là kỹ thuật triển khai, không nhận là nguyên văn slide.
4. **Các bước:** 1) Tạo ba cột cơ sở; 2) đặt khoảng cách ở hàng cuối.
5. **Mã tương ứng:** `graphics/Chapter4_3D.cpp`, hàm `cameraMatrix`; vị trí dòng cập nhật trong CODE_MAP.md.

```cpp
Matrix4 cameraMatrix(double theta,double phi,double distance) {
    Matrix4 matrix=identity3D();
    // Công thức trang 45: cột X0, Y0, Z0, camera nhìn về O.
    matrix.value[0][0]=-std::sin(theta); matrix.value[1][0]=std::cos(theta); matrix.value[2][0]=0;
    matrix.value[0][1]=-std::cos(theta)*std::sin(phi); matrix.value[1][1]=-std::sin(theta)*std::sin(phi); matrix.value[2][1]=std::cos(phi);
    matrix.value[0][2]=-std::cos(theta)*std::cos(phi); matrix.value[1][2]=-std::sin(theta)*std::cos(phi); matrix.value[2][2]=-std::sin(phi);
    matrix.value[3][2]=distance; return matrix;
}
```

6. **Đọc các dòng quan trọng:** x0=-x sinθ+y cosθ; z0=-x cosθ cosφ-y sinθ cosφ-z sinφ+R; Camera trái, z trước mắt dương; mục tiêu ở O. Tham số và biến cục bộ đối chiếu FUNCTION_REFERENCE.md; vòng lặp đi theo số pixel, số mẫu hoặc các phần tử ma trận đúng như thân hàm.
7. **Ví dụ:** Thay tham số trong Lab hoặc xem lời gọi cụ thể tại FUNCTION_REFERENCE.md. x0=-x sinθ+y cosθ; z0=-x cosθ cosφ-y sinθ cosφ-z sinφ+R; đầu ra được xây dựng trực tiếp theo biểu thức này, không gọi primitive 3D tự động.
8. **Độ phức tạp:** O(1) với số thành phần cố định; nếu hàm thao tác lưới/danh sách thì tỷ lệ theo số phần tử đầu vào như vòng lặp trong code.
9. **Ưu điểm và hạn chế:** Cài đặt trực tiếp, dễ đặt breakpoint và thay tham số. Camera trái, z trước mắt dương; mục tiêu ở O.
10. **Lý do dùng:** Camera game và Lab; game và Lab dùng chung hàm.

## projectPerspective

1. **Bài toán:** Chiếu điểm camera lên mặt ảnh.
2. **Ý tưởng:** Kiểm z; chia phối cảnh; kiểm hữu hạn.
3. **Công thức:** `x'=D*x/z; y'=D*y/z`. Chương 4, trang 46–48; nơi ghi bổ sung là kỹ thuật triển khai, không nhận là nguyên văn slide.
4. **Các bước:** 1) Kiểm z; 2) chia phối cảnh; 3) kiểm hữu hạn.
5. **Mã tương ứng:** `graphics/Chapter4_3D.cpp`, hàm `projectPerspective`; vị trí dòng cập nhật trong CODE_MAP.md.

```cpp
bool projectPerspective(Point3D point,double distance,Point2D& projected) {
    if(!std::isfinite(point.z)||point.z<EPS) return false;
    projected={distance*point.x/point.z,distance*point.y/point.z};
    return std::isfinite(projected.x)&&std::isfinite(projected.y);
}
```

6. **Đọc các dòng quan trọng:** x'=D*x/z; y'=D*y/z; Trả false cho sau mắt hoặc z=0; renderer near-clip trước khi gọi. Tham số và biến cục bộ đối chiếu FUNCTION_REFERENCE.md; vòng lặp đi theo số pixel, số mẫu hoặc các phần tử ma trận đúng như thân hàm.
7. **Ví dụ:** D=100,P1=(2,1,2)→(100,50); P2=(2,1,4)→(50,25). z tăng gấp đôi làm kích thước ảnh giảm một nửa.
8. **Độ phức tạp:** O(1) với số thành phần cố định; nếu hàm thao tác lưới/danh sách thì tỷ lệ theo số phần tử đầu vào như vòng lặp trong code.
9. **Ưu điểm và hạn chế:** Cài đặt trực tiếp, dễ đặt breakpoint và thay tham số. Trả false cho sau mắt hoặc z=0; renderer near-clip trước khi gọi.
10. **Lý do dùng:** Game; game và Lab dùng chung hàm.

## projectOrthographic

1. **Bài toán:** Chiếu trực giao lên xy.
2. **Ý tưởng:** Bỏ z; viewport nhân orthoScale riêng.
3. **Công thức:** `x'=x; y'=y`. Chương 4, trang 31,48; nơi ghi bổ sung là kỹ thuật triển khai, không nhận là nguyên văn slide.
4. **Các bước:** 1) Bỏ z; 2) viewport nhân orthoScale riêng.
5. **Mã tương ứng:** `graphics/Chapter4_3D.cpp`, hàm `projectOrthographic`; vị trí dòng cập nhật trong CODE_MAP.md.

```cpp
Point2D projectOrthographic(Point3D point) { return {point.x,point.y}; }
```

6. **Đọc các dòng quan trọng:** x'=x; y'=y; Không thay đổi kích thước khi z thay đổi. Tham số và biến cục bộ đối chiếu FUNCTION_REFERENCE.md; vòng lặp đi theo số pixel, số mẫu hoặc các phần tử ma trận đúng như thân hàm.
7. **Ví dụ:** Thay tham số trong Lab hoặc xem lời gọi cụ thể tại FUNCTION_REFERENCE.md. x'=x; y'=y; đầu ra được xây dựng trực tiếp theo biểu thức này, không gọi primitive 3D tự động.
8. **Độ phức tạp:** O(1) với số thành phần cố định; nếu hàm thao tác lưới/danh sách thì tỷ lệ theo số phần tử đầu vào như vòng lặp trong code.
9. **Ưu điểm và hạn chế:** Cài đặt trực tiếp, dễ đặt breakpoint và thay tham số. Không thay đổi kích thước khi z thay đổi.
10. **Lý do dùng:** Lab so phép chiếu; game và Lab dùng chung hàm.

## bezierCasteljau

1. **Bài toán:** Tính điểm Bézier bằng nội suy lặp.
2. **Ý tưởng:** Sao chép điểm; giảm số điểm mỗi thế hệ; lấy điểm cuối.
3. **Công thức:** `Pi^r=(1-t)Pi^(r-1)+tP(i+1)^(r-1)`. Chương 5, trang 6–9; nơi ghi bổ sung là kỹ thuật triển khai, không nhận là nguyên văn slide.
4. **Các bước:** 1) Sao chép điểm; 2) giảm số điểm mỗi thế hệ; 3) lấy điểm cuối.
5. **Mã tương ứng:** `graphics/Chapter5_Curves.cpp`, hàm `bezierCasteljau`; vị trí dòng cập nhật trong CODE_MAP.md.

```cpp
Point3D bezierCasteljau(const std::vector<Point3D>& control,double t) {
    if(control.empty()) return {};
    std::vector<Point3D> points=control;
    for(int remaining=int(points.size())-1;remaining>0;remaining--)
        for(int index=0;index<remaining;index++) points[index]=add(multiply(points[index],1-t),multiply(points[index+1],t));
    return points[0];
}
```

6. **Đọc các dòng quan trọng:** Pi^r=(1-t)Pi^(r-1)+tP(i+1)^(r-1); control rỗng trả gốc; t game/Lab thuộc [0,1]. Tham số và biến cục bộ đối chiếu FUNCTION_REFERENCE.md; vòng lặp đi theo số pixel, số mẫu hoặc các phần tử ma trận đúng như thân hàm.
7. **Ví dụ:** P0=(0,0),P1=(2,2),P2=(4,0),t=0.5. Thế hệ 1: (1,1),(3,1). Thế hệ 2: (2,1). Có kiểm thử số tương ứng.
8. **Độ phức tạp:** O(n²) thời gian, O(n) điểm tạm.
9. **Ưu điểm và hạn chế:** Cài đặt trực tiếp, dễ đặt breakpoint và thay tham số. control rỗng trả gốc; t game/Lab thuộc [0,1].
10. **Lý do dùng:** Địch, Boss, vật phẩm; game và Lab dùng chung hàm.

## bernsteinBasis

1. **Bài toán:** Tính hàm trộn Bernstein.
2. **Ý tưởng:** Tính tổ hợp dạng tích; nhân lũy thừa.
3. **Công thức:** `Bnk=C(n,k)t^k(1-t)^(n-k)`. Chương 5, trang 10–14; nơi ghi bổ sung là kỹ thuật triển khai, không nhận là nguyên văn slide.
4. **Các bước:** 1) Tính tổ hợp dạng tích; 2) nhân lũy thừa.
5. **Mã tương ứng:** `graphics/Chapter5_Curves.cpp`, hàm `bernsteinBasis`; vị trí dòng cập nhật trong CODE_MAP.md.

```cpp
double bernsteinBasis(int degree,int index,double t) {
    if(index<0 || index>degree) return 0;
    double coefficient=1;
    for(int factor=1;factor<=index;factor++) coefficient*=double(degree-factor+1)/factor;
    return coefficient*std::pow(t,index)*std::pow(1-t,degree-index);
}
```

6. **Đọc các dòng quan trọng:** Bnk=C(n,k)t^k(1-t)^(n-k); index ngoài [0,degree] trả 0; ưu tiên bậc thấp trong game. Tham số và biến cục bộ đối chiếu FUNCTION_REFERENCE.md; vòng lặp đi theo số pixel, số mẫu hoặc các phần tử ma trận đúng như thân hàm.
7. **Ví dụ:** Thay tham số trong Lab hoặc xem lời gọi cụ thể tại FUNCTION_REFERENCE.md. Bnk=C(n,k)t^k(1-t)^(n-k); đầu ra được xây dựng trực tiếp theo biểu thức này, không gọi primitive 3D tự động.
8. **Độ phức tạp:** O(k) thời gian, O(1) bộ nhớ.
9. **Ưu điểm và hạn chế:** Cài đặt trực tiếp, dễ đặt breakpoint và thay tham số. index ngoài [0,degree] trả 0; ưu tiên bậc thấp trong game.
10. **Lý do dùng:** bezierBernstein; game và Lab dùng chung hàm.

## bezierBernstein

1. **Bài toán:** Tính Bézier bằng tổng đa thức Bernstein.
2. **Ý tưởng:** Khởi tạo điểm 0; cộng từng điểm nhân hàm trộn.
3. **Công thức:** `P=Σ Bnk Pk`. Chương 5, trang 10–15; nơi ghi bổ sung là kỹ thuật triển khai, không nhận là nguyên văn slide.
4. **Các bước:** 1) Khởi tạo điểm 0; 2) cộng từng điểm nhân hàm trộn.
5. **Mã tương ứng:** `graphics/Chapter5_Curves.cpp`, hàm `bezierBernstein`; vị trí dòng cập nhật trong CODE_MAP.md.

```cpp
Point3D bezierBernstein(const std::vector<Point3D>& control,double t) {
    Point3D point;
    for(int index=0;index<int(control.size());index++) point=add(point,multiply(control[index],bernsteinBasis(int(control.size())-1,index,t)));
    return point;
}
```

6. **Đọc các dòng quan trọng:** P=Σ Bnk Pk; Tránh giai thừa số nguyên; có test so Casteljau. Tham số và biến cục bộ đối chiếu FUNCTION_REFERENCE.md; vòng lặp đi theo số pixel, số mẫu hoặc các phần tử ma trận đúng như thân hàm.
7. **Ví dụ:** Cùng ba điểm, B0=0.25,B1=0.5,B2=0.25. P=0.25*(0,0)+0.5*(2,2)+0.25*(4,0)=(2,1), bằng Casteljau.
8. **Độ phức tạp:** O(n²) trong bản này do tính lại tổ hợp, O(1) ngoài input.
9. **Ưu điểm và hạn chế:** Cài đặt trực tiếp, dễ đặt breakpoint và thay tham số. Tránh giai thừa số nguyên; có test so Casteljau.
10. **Lý do dùng:** Đường bay và Lab; game và Lab dùng chung hàm.

## connectGrid

1. **Bài toán:** Nối lưới tham số thành tam giác.
2. **Ý tưởng:** Duyệt ô; thêm hai mặt theo cùng winding.
3. **Công thức:** `first=row*(columns+1)+column`. Chương 5, trang 30–31; bổ sung mesh; nơi ghi bổ sung là kỹ thuật triển khai, không nhận là nguyên văn slide.
4. **Các bước:** 1) Duyệt ô; 2) thêm hai mặt theo cùng winding.
5. **Mã tương ứng:** `graphics/Chapter5_Curves.cpp`, hàm `connectGrid`; vị trí dòng cập nhật trong CODE_MAP.md.

```cpp
void connectGrid(Mesh& mesh,int rows,int columns) {
    for(int row=0;row<rows;row++) for(int column=0;column<columns;column++) {
        int first=row*(columns+1)+column,second=first+1,third=first+columns+1,fourth=third+1;
        mesh.faces.push_back({first,second,third}); mesh.faces.push_back({second,fourth,third});
    }
}
```

6. **Đọc các dòng quan trọng:** first=row*(columns+1)+column; vertices phải có (rows+1)(columns+1) phần tử; cực sinh mặt suy biến được renderer bỏ. Tham số và biến cục bộ đối chiếu FUNCTION_REFERENCE.md; vòng lặp đi theo số pixel, số mẫu hoặc các phần tử ma trận đúng như thân hàm.
7. **Ví dụ:** Thay tham số trong Lab hoặc xem lời gọi cụ thể tại FUNCTION_REFERENCE.md. first=row*(columns+1)+column; đầu ra được xây dựng trực tiếp theo biểu thức này, không gọi primitive 3D tự động.
8. **Độ phức tạp:** O(rows*columns).
9. **Ưu điểm và hạn chế:** Cài đặt trực tiếp, dễ đặt breakpoint và thay tham số. vertices phải có (rows+1)(columns+1) phần tử; cực sinh mặt suy biến được renderer bỏ.
10. **Lý do dùng:** Các mặt cong; game và Lab dùng chung hàm.

## createEllipsoid

1. **Bài toán:** Tạo lưới mặt ellipsoid.
2. **Ý tưởng:** Lấy mẫu v,u; thêm đỉnh; nối ô.
3. **Công thức:** `(a cosu cosv,b sinu cosv,c sinv)`. Chương 5, trang 29; nơi ghi bổ sung là kỹ thuật triển khai, không nhận là nguyên văn slide.
4. **Các bước:** 1) Lấy mẫu v,u; 2) thêm đỉnh; 3) nối ô.
5. **Mã tương ứng:** `graphics/Chapter5_Curves.cpp`, hàm `createEllipsoid`; vị trí dòng cập nhật trong CODE_MAP.md.

```cpp
Mesh createEllipsoid(double a,double b,double c,int steps) {
    Mesh mesh; steps=std::clamp(steps,4,64); int rows=steps/2;
    for(int row=0;row<=rows;row++) {
        double v=-PI/2+PI*row/rows;
        for(int column=0;column<=steps;column++) {
            double u=2*PI*column/steps;
            mesh.vertices.push_back({a*std::cos(u)*std::cos(v),b*std::sin(u)*std::cos(v),c*std::sin(v)});
        }
    }
    connectGrid(mesh,rows,steps); return mesh;
```

6. **Đọc các dòng quan trọng:** (a cosu cosv,b sinu cosv,c sinv); steps chặn [4,64]; bán trục dương trong game. Tham số và biến cục bộ đối chiếu FUNCTION_REFERENCE.md; vòng lặp đi theo số pixel, số mẫu hoặc các phần tử ma trận đúng như thân hàm.
7. **Ví dụ:** Thay tham số trong Lab hoặc xem lời gọi cụ thể tại FUNCTION_REFERENCE.md. (a cosu cosv,b sinu cosv,c sinv); đầu ra được xây dựng trực tiếp theo biểu thức này, không gọi primitive 3D tự động.
8. **Độ phức tạp:** O(steps²).
9. **Ưu điểm và hạn chế:** Cài đặt trực tiếp, dễ đặt breakpoint và thay tham số. steps chặn [4,64]; bán trục dương trong game.
10. **Lý do dùng:** Đá và buồng lái; game và Lab dùng chung hàm.

## createSphere

1. **Bài toán:** Tạo mặt cầu.
2. **Ý tưởng:** Gọi cùng bộ lấy mẫu ellipsoid với ba bán trục bằng nhau.
3. **Công thức:** `a=b=c=radius`. Chương 5, trang 27–28; nơi ghi bổ sung là kỹ thuật triển khai, không nhận là nguyên văn slide.
4. **Các bước:** 1) Gọi cùng bộ lấy mẫu ellipsoid với ba bán trục bằng nhau.
5. **Mã tương ứng:** `graphics/Chapter5_Curves.cpp`, hàm `createSphere`; vị trí dòng cập nhật trong CODE_MAP.md.

```cpp
Mesh createSphere(double radius,int steps) { return createEllipsoid(radius,radius,radius,steps); }
```

6. **Đọc các dòng quan trọng:** a=b=c=radius; Không dùng glutSolidSphere; radius đơn vị thế giới. Tham số và biến cục bộ đối chiếu FUNCTION_REFERENCE.md; vòng lặp đi theo số pixel, số mẫu hoặc các phần tử ma trận đúng như thân hàm.
7. **Ví dụ:** Thay tham số trong Lab hoặc xem lời gọi cụ thể tại FUNCTION_REFERENCE.md. a=b=c=radius; đầu ra được xây dựng trực tiếp theo biểu thức này, không gọi primitive 3D tự động.
8. **Độ phức tạp:** O(steps²) thời gian và bộ nhớ mesh.
9. **Ưu điểm và hạn chế:** Cài đặt trực tiếp, dễ đặt breakpoint và thay tham số. Không dùng glutSolidSphere; radius đơn vị thế giới.
10. **Lý do dùng:** Hành tinh, năng lượng, Lab; game và Lab dùng chung hàm.

## createRevolution

1. **Bài toán:** Quay đường sinh quanh Z.
2. **Ý tưởng:** Duyệt profile; quay từng điểm qua u; nối lưới.
3. **Công thức:** `(X(v)cosu,X(v)sinu,Z(v))`. Chương 5, trang 26,30–31; nơi ghi bổ sung là kỹ thuật triển khai, không nhận là nguyên văn slide.
4. **Các bước:** 1) Duyệt profile; 2) quay từng điểm qua u; 3) nối lưới.
5. **Mã tương ứng:** `graphics/Chapter5_Curves.cpp`, hàm `createRevolution`; vị trí dòng cập nhật trong CODE_MAP.md.

```cpp
Mesh createRevolution(const std::vector<Point2D>& profile,int steps) {
    Mesh mesh; if(profile.size()<2) return mesh; steps=std::clamp(steps,4,64);
    for(Point2D point:profile) for(int column=0;column<=steps;column++) {
        double u=2*PI*column/steps;
        mesh.vertices.push_back({point.x*std::cos(u),point.x*std::sin(u),point.y});
    }
    connectGrid(mesh,int(profile.size())-1,steps); return mesh;
}
```

6. **Đọc các dòng quan trọng:** (X(v)cosu,X(v)sinu,Z(v)); Profile là cặp (bán kính,cao độ), cần ít nhất 2 điểm. Tham số và biến cục bộ đối chiếu FUNCTION_REFERENCE.md; vòng lặp đi theo số pixel, số mẫu hoặc các phần tử ma trận đúng như thân hàm.
7. **Ví dụ:** Thay tham số trong Lab hoặc xem lời gọi cụ thể tại FUNCTION_REFERENCE.md. (X(v)cosu,X(v)sinu,Z(v)); đầu ra được xây dựng trực tiếp theo biểu thức này, không gọi primitive 3D tự động.
8. **Độ phức tạp:** O(profile.size()*steps).
9. **Ưu điểm và hạn chế:** Cài đặt trực tiếp, dễ đặt breakpoint và thay tham số. Profile là cặp (bán kính,cao độ), cần ít nhất 2 điểm.
10. **Lý do dùng:** Trạm, cổng; game và Lab dùng chung hàm.

## createCylinder

1. **Bài toán:** Tạo trụ tròn và nắp.
2. **Ý tưởng:** Tạo profile gồm trục, đáy, thân, nắp; gọi tròn xoay.
3. **Công thức:** `(r cosu,r sinu,vh)`. Chương 5, trang 21–23; nơi ghi bổ sung là kỹ thuật triển khai, không nhận là nguyên văn slide.
4. **Các bước:** 1) Tạo profile gồm trục, đáy, thân, nắp; 2) gọi tròn xoay.
5. **Mã tương ứng:** `graphics/Chapter5_Curves.cpp`, hàm `createCylinder`; vị trí dòng cập nhật trong CODE_MAP.md.

```cpp
Mesh createCylinder(double radius,double height,int steps) {
    // Giữ tham số z=vh; thêm hai đĩa để đóng kín động cơ.
    return createRevolution({{0,0},{radius,0},{radius,height},{0,height}},steps);
}
```

6. **Đọc các dòng quan trọng:** (r cosu,r sinu,vh); Hai nắp là bổ sung mô hình hóa; không thay phương trình thân trụ. Tham số và biến cục bộ đối chiếu FUNCTION_REFERENCE.md; vòng lặp đi theo số pixel, số mẫu hoặc các phần tử ma trận đúng như thân hàm.
7. **Ví dụ:** Thay tham số trong Lab hoặc xem lời gọi cụ thể tại FUNCTION_REFERENCE.md. (r cosu,r sinu,vh); đầu ra được xây dựng trực tiếp theo biểu thức này, không gọi primitive 3D tự động.
8. **Độ phức tạp:** O(steps).
9. **Ưu điểm và hạn chế:** Cài đặt trực tiếp, dễ đặt breakpoint và thay tham số. Hai nắp là bổ sung mô hình hóa; không thay phương trình thân trụ.
10. **Lý do dùng:** Động cơ; game và Lab dùng chung hàm.

## createCone

1. **Bài toán:** Tạo mặt nón và nắp.
2. **Ý tưởng:** Quay đoạn từ đỉnh (0,0) tới (R,h), thêm nắp.
3. **Công thức:** `(vR cosu,vR sinu,vh)`. Chương 5, trang 24–25; nơi ghi bổ sung là kỹ thuật triển khai, không nhận là nguyên văn slide.
4. **Các bước:** 1) Quay đoạn từ đỉnh (0,0) tới (R,h), thêm nắp.
5. **Mã tương ứng:** `graphics/Chapter5_Curves.cpp`, hàm `createCone`; vị trí dòng cập nhật trong CODE_MAP.md.

```cpp
Mesh createCone(double radius,double height,int steps) {
    return createRevolution({{0,0},{radius,height},{0,height}},steps);
}
```

6. **Đọc các dòng quan trọng:** (vR cosu,vR sinu,vh); Đỉnh nón ở gốc như slide. Tham số và biến cục bộ đối chiếu FUNCTION_REFERENCE.md; vòng lặp đi theo số pixel, số mẫu hoặc các phần tử ma trận đúng như thân hàm.
7. **Ví dụ:** Thay tham số trong Lab hoặc xem lời gọi cụ thể tại FUNCTION_REFERENCE.md. (vR cosu,vR sinu,vh); đầu ra được xây dựng trực tiếp theo biểu thức này, không gọi primitive 3D tự động.
8. **Độ phức tạp:** O(steps).
9. **Ưu điểm và hạn chế:** Cài đặt trực tiếp, dễ đặt breakpoint và thay tham số. Đỉnh nón ở gốc như slide.
10. **Lý do dùng:** Laser, Lab; game và Lab dùng chung hàm.

## createRuledSurface

1. **Bài toán:** Tạo mặt có quy tắc giữa hai đoạn.
2. **Ý tưởng:** Nội suy hai đường biên theo u; nội suy theo v; nối ô.
3. **Công thức:** `P(u,v)=(1-v)P0(u)+vP1(u)`. Chương 5, trang 17–20; nơi ghi bổ sung là kỹ thuật triển khai, không nhận là nguyên văn slide.
4. **Các bước:** 1) Nội suy hai đường biên theo u; 2) nội suy theo v; 3) nối ô.
5. **Mã tương ứng:** `graphics/Chapter5_Curves.cpp`, hàm `createRuledSurface`; vị trí dòng cập nhật trong CODE_MAP.md.

```cpp
Mesh createRuledSurface(Point3D first,Point3D second,Point3D third,Point3D fourth,int steps) {
    Mesh mesh; steps=std::clamp(steps,1,32);
    for(int row=0;row<=steps;row++) {
        double v=double(row)/steps;
        for(int column=0;column<=steps;column++) {
            double u=double(column)/steps;
            Point3D p0=add(multiply(first,1-u),multiply(second,u));
            Point3D p1=add(multiply(third,1-u),multiply(fourth,u));
            mesh.vertices.push_back(add(multiply(p0,1-v),multiply(p1,v)));
        }
```

6. **Đọc các dòng quan trọng:** P(u,v)=(1-v)P0(u)+vP1(u); steps chặn [1,32]; hai phía mặt mỏng có thể bị back-face loại theo hướng. Tham số và biến cục bộ đối chiếu FUNCTION_REFERENCE.md; vòng lặp đi theo số pixel, số mẫu hoặc các phần tử ma trận đúng như thân hàm.
7. **Ví dụ:** Thay tham số trong Lab hoặc xem lời gọi cụ thể tại FUNCTION_REFERENCE.md. P(u,v)=(1-v)P0(u)+vP1(u); đầu ra được xây dựng trực tiếp theo biểu thức này, không gọi primitive 3D tự động.
8. **Độ phức tạp:** O(steps²).
9. **Ưu điểm và hạn chế:** Cài đặt trực tiếp, dễ đặt breakpoint và thay tham số. steps chặn [1,32]; hai phía mặt mỏng có thể bị back-face loại theo hướng.
10. **Lý do dùng:** Hai cánh tàu; game và Lab dùng chung hàm.

## isBackFace

1. **Bài toán:** Nhận biết mặt quay lưng.
2. **Ý tưởng:** Chọn view phối cảnh/trực giao; dot với normal.
3. **Công thức:** `N.V<=0 loại, V hướng từ mặt về mắt`. Chương 6, trang 11–13; nơi ghi bổ sung là kỹ thuật triển khai, không nhận là nguyên văn slide.
4. **Các bước:** 1) Chọn view phối cảnh/trực giao; 2) dot với normal.
5. **Mã tương ứng:** `graphics/Chapter6_Rendering.cpp`, hàm `isBackFace`; vị trí dòng cập nhật trong CODE_MAP.md.

```cpp
bool isBackFace(Point3D point,Vector3D normal,bool perspective) {
    Vector3D view=perspective?multiply(point,-1):Vector3D{0,0,-1};
    return dot(normal,view)<=0;
}
```

6. **Đọc các dòng quan trọng:** N.V<=0 loại, V hướng từ mặt về mắt; Normal đã chuyển từ world, không cross trực tiếp trong hệ camera trái. Tham số và biến cục bộ đối chiếu FUNCTION_REFERENCE.md; vòng lặp đi theo số pixel, số mẫu hoặc các phần tử ma trận đúng như thân hàm.
7. **Ví dụ:** Điểm camera (0,0,4), N=(0,0,-1),V=(0,0,-4). N.V=4>0 nên thấy. Đổi N=(0,0,1) thì dot=-4 nên loại.
8. **Độ phức tạp:** O(1) với số thành phần cố định; nếu hàm thao tác lưới/danh sách thì tỷ lệ theo số phần tử đầu vào như vòng lặp trong code.
9. **Ưu điểm và hạn chế:** Cài đặt trực tiếp, dễ đặt breakpoint và thay tham số. Normal đã chuyển từ world, không cross trực tiếp trong hệ camera trái.
10. **Lý do dùng:** Renderer; game và Lab dùng chung hàm.

## shadeLambert

1. **Bài toán:** Cường độ phản xạ khuếch tán.
2. **Ý tưởng:** Chuẩn hóa N,L; dot; cộng môi trường trang 25.
3. **Công thức:** `I=0.18+0.82*max(0,N.L)`. Chương 6, trang 24–27; nơi ghi bổ sung là kỹ thuật triển khai, không nhận là nguyên văn slide.
4. **Các bước:** 1) Chuẩn hóa N,L; 2) dot; 3) cộng môi trường trang 25.
5. **Mã tương ứng:** `graphics/Chapter6_Rendering.cpp`, hàm `shadeLambert`; vị trí dòng cập nhật trong CODE_MAP.md.

```cpp
double shadeLambert(Vector3D normal,Vector3D lightDirection) {
    // Ia*ka=0.18; Is*kd=0.82. Môi trường có trong slide trang 25.
    return 0.18+0.82*std::max(0.0,dot(normalize(normal),normalize(lightDirection)));
}
```

6. **Đọc các dòng quan trọng:** I=0.18+0.82*max(0,N.L); Không có phản xạ gương; N=0 cho mức ambient. Tham số và biến cục bộ đối chiếu FUNCTION_REFERENCE.md; vòng lặp đi theo số pixel, số mẫu hoặc các phần tử ma trận đúng như thân hàm.
7. **Ví dụ:** N=L=(0,0,1), dot=1, I=0.18+0.82=1. N=(0,0,-1), dot=-1 bị chặn 0, I=0.18.
8. **Độ phức tạp:** O(1) với số thành phần cố định; nếu hàm thao tác lưới/danh sách thì tỷ lệ theo số phần tử đầu vào như vòng lặp trong code.
9. **Ưu điểm và hạn chế:** Cài đặt trực tiếp, dễ đặt breakpoint và thay tham số. Không có phản xạ gương; N=0 cho mức ambient.
10. **Lý do dùng:** Mọi chế độ bóng; game và Lab dùng chung hàm.

## shadeGouraud

1. **Bài toán:** Nội suy cường độ đỉnh.
2. **Ý tưởng:** Nhân ba cường độ với ba trọng số.
3. **Công thức:** `I=Σ wi Ii`. Chương 6, trang 28–31; nơi ghi bổ sung là kỹ thuật triển khai, không nhận là nguyên văn slide.
4. **Các bước:** 1) Nhân ba cường độ với ba trọng số.
5. **Mã tương ứng:** `graphics/Chapter6_Rendering.cpp`, hàm `shadeGouraud`; vị trí dòng cập nhật trong CODE_MAP.md.

```cpp
double shadeGouraud(const double intensities[3],const double weights[3]) {
    return weights[0]*intensities[0]+weights[1]*intensities[1]+weights[2]*intensities[2];
}
```

6. **Đọc các dòng quan trọng:** I=Σ wi Ii; weights đã hiệu chỉnh phối cảnh ở raster. Tham số và biến cục bộ đối chiếu FUNCTION_REFERENCE.md; vòng lặp đi theo số pixel, số mẫu hoặc các phần tử ma trận đúng như thân hàm.
7. **Ví dụ:** I=(0.2,0.6,1), w=(0.2,0.3,0.5): Ipixel=0.04+0.18+0.5=0.72. w được tính theo lambda/z nếu dùng phối cảnh.
8. **Độ phức tạp:** O(1) với số thành phần cố định; nếu hàm thao tác lưới/danh sách thì tỷ lệ theo số phần tử đầu vào như vòng lặp trong code.
9. **Ưu điểm và hạn chế:** Cài đặt trực tiếp, dễ đặt breakpoint và thay tham số. weights đã hiệu chỉnh phối cảnh ở raster.
10. **Lý do dùng:** Gouraud pixel; game và Lab dùng chung hàm.

## shadePhong

1. **Bài toán:** Nội suy pháp tuyến rồi tính ánh sáng.
2. **Ý tưởng:** Cộng normal có trọng số; chuẩn hóa; tính I.
3. **Công thức:** `N=normalize(Σ wi Ni); I=Lambert(N,L)`. Chương 6, trang 32–33; nơi ghi bổ sung là kỹ thuật triển khai, không nhận là nguyên văn slide.
4. **Các bước:** 1) Cộng normal có trọng số; 2) chuẩn hóa; 3) tính I.
5. **Mã tương ứng:** `graphics/Chapter6_Rendering.cpp`, hàm `shadePhong`; vị trí dòng cập nhật trong CODE_MAP.md.

```cpp
double shadePhong(const Vector3D normals[3],const double weights[3],Vector3D lightDirection) {
    Vector3D normal;
    for(int index=0;index<3;index++) normal=add(normal,multiply(normals[index],weights[index]));
    return shadeLambert(normalize(normal),lightDirection);
}
```

6. **Đọc các dòng quan trọng:** N=normalize(Σ wi Ni); I=Lambert(N,L); Phân biệt shading Phong với reflection model Phong. Tham số và biến cục bộ đối chiếu FUNCTION_REFERENCE.md; vòng lặp đi theo số pixel, số mẫu hoặc các phần tử ma trận đúng như thân hàm.
7. **Ví dụ:** N0=(0,0,1),N1=(1,0,0),N2=(0,1,0),w=(1/3,1/3,1/3): Nthô=(1/3,1/3,1/3), Nchuẩn=(1,1,1)/sqrt(3). L=(0,0,1) cho I=0.18+0.82/sqrt(3)≈0.6534. Gouraud với cùng normal cho (1+0.18+0.18)/3≈0.4533.
8. **Độ phức tạp:** O(1) với số thành phần cố định; nếu hàm thao tác lưới/danh sách thì tỷ lệ theo số phần tử đầu vào như vòng lặp trong code.
9. **Ưu điểm và hạn chế:** Cài đặt trực tiếp, dễ đặt breakpoint và thay tham số. Phân biệt shading Phong với reflection model Phong.
10. **Lý do dùng:** Phong pixel; game và Lab dùng chung hàm.

## sortFacesByDepth

1. **Bài toán:** Sắp tam giác xa đến gần.
2. **Ý tưởng:** stable_sort với comparator giảm dần.
3. **Công thức:** `depth=(z1+z2+z3)/3`. Chương 6, trang 14–16; nơi ghi bổ sung là kỹ thuật triển khai, không nhận là nguyên văn slide.
4. **Các bước:** 1) stable_sort với comparator giảm dần.
5. **Mã tương ứng:** `graphics/Chapter6_Rendering.cpp`, hàm `sortFacesByDepth`; vị trí dòng cập nhật trong CODE_MAP.md.

```cpp
void sortFacesByDepth(std::vector<RenderFace>& faces) { std::stable_sort(faces.begin(),faces.end(),fartherFace); }
```

6. **Đọc các dòng quan trọng:** depth=(z1+z2+z3)/3; Không giải quyết giao nhau hoặc che khuất tuần hoàn. Tham số và biến cục bộ đối chiếu FUNCTION_REFERENCE.md; vòng lặp đi theo số pixel, số mẫu hoặc các phần tử ma trận đúng như thân hàm.
7. **Ví dụ:** Tam giác A có z=(1,9,9),trung bình 19/3; B=(5,5,5),trung bình 5. Painter vẽ A rồi B nhưng một phần A ở z gần 1 bị B che sai; test tái hiện sai khác với Z-buffer.
8. **Độ phức tạp:** O(F log F), stable_sort có thể dùng O(F) bộ nhớ phụ.
9. **Ưu điểm và hạn chế:** Cài đặt trực tiếp, dễ đặt breakpoint và thay tham số. Không giải quyết giao nhau hoặc che khuất tuần hoàn.
10. **Lý do dùng:** Painter; game và Lab dùng chung hàm.

## clipNearPlane

1. **Bài toán:** Xén polygon trong hệ camera trước chiếu.
2. **Ý tưởng:** Duyệt cạnh; sinh giao khi đổi phía; nội suy cả normal và intensity.
3. **Công thức:** `t=(near-zA)/(zB-zA)`. Chương 4, trang bổ sung kỹ thuật; nơi ghi bổ sung là kỹ thuật triển khai, không nhận là nguyên văn slide.
4. **Các bước:** 1) Duyệt cạnh; 2) sinh giao khi đổi phía; 3) nội suy cả normal và intensity.
5. **Mã tương ứng:** `graphics/Chapter6_Rendering.cpp`, hàm `clipNearPlane`; vị trí dòng cập nhật trong CODE_MAP.md.

```cpp
std::vector<RenderVertex> clipNearPlane(const std::vector<RenderVertex>& polygon,double nearPlane) {
    std::vector<RenderVertex> output;
    if(polygon.empty()) return output;
    RenderVertex previous=polygon.back();
    for(RenderVertex current:polygon) {
        bool inside=current.position.z>=nearPlane,wasInside=previous.position.z>=nearPlane;
        if(inside!=wasInside) {
            double t=(nearPlane-previous.position.z)/(current.position.z-previous.position.z);
            RenderVertex intersection;
            intersection.position=add(previous.position,multiply(subtract(current.position,previous.position),t));
```

6. **Đọc các dòng quan trọng:** t=(near-zA)/(zB-zA); Tách biệt xén 2D; tam giác có thể thành tứ giác. Tham số và biến cục bộ đối chiếu FUNCTION_REFERENCE.md; vòng lặp đi theo số pixel, số mẫu hoặc các phần tử ma trận đúng như thân hàm.
7. **Ví dụ:** near=0.2, cạnh A có z=0.1,B có z=1: t=(0.2-0.1)/(1-0.1)=1/9. Giao nằm ở near; intensity và normal cũng nội suy với t=1/9 trước khi chia phối cảnh.
8. **Độ phức tạp:** O(n), tam giác có tối đa 4 đỉnh sau xén.
9. **Ưu điểm và hạn chế:** Cài đặt trực tiếp, dễ đặt breakpoint và thay tham số. Tách biệt xén 2D; tam giác có thể thành tứ giác.
10. **Lý do dùng:** Pipeline 3D; game và Lab dùng chung hàm.

## drawTriangleZBuffer

1. **Bài toán:** Raster tam giác và so độ sâu từng pixel.
2. **Ý tưởng:** Bounding box; barycentric; chỉnh phối cảnh; shading; depth test; ghi pixel.
3. **Công thức:** `wi=(lambda_i/zi)/Σ(lambda_j/zj); depth=1/Σ(lambda_i/zi)`. Chương 6, trang 17–20; bổ sung nội suy phối cảnh; nơi ghi bổ sung là kỹ thuật triển khai, không nhận là nguyên văn slide.
4. **Các bước:** 1) Bounding box; 2) barycentric; 3) chỉnh phối cảnh; 4) shading; 5) depth test; 6) ghi pixel.
5. **Mã tương ứng:** `graphics/Chapter6_Rendering.cpp`, hàm `drawTriangleZBuffer`; vị trí dòng cập nhật trong CODE_MAP.md.

```cpp
void drawTriangleZBuffer(FrameBuffer& image,const RenderFace& face,Shading shading,Vector3D lightDirection,bool useDepth,bool perspective) {
    const ScreenVertex* vertices=face.vertices;
    double area=edgeFunction(vertices[0],vertices[1],vertices[2].x,vertices[2].y);
    if(!std::isfinite(area)||std::abs(area)<EPS) return;
    for(int index=0;index<3;index++) if(vertices[index].z<=0||!std::isfinite(vertices[index].z)) return;
    int xmin=int(std::max(0.0,std::floor(std::min({vertices[0].x,vertices[1].x,vertices[2].x}))));
    int xmax=int(std::min(double(image.width-1),std::ceil(std::max({vertices[0].x,vertices[1].x,vertices[2].x}))));
    int ymin=int(std::max(0.0,std::floor(std::min({vertices[0].y,vertices[1].y,vertices[2].y}))));
    int ymax=int(std::min(double(image.height-1),std::ceil(std::max({vertices[0].y,vertices[1].y,vertices[2].y}))));
    double intensities[3]={vertices[0].intensity,vertices[1].intensity,vertices[2].intensity};
```

6. **Đọc các dòng quan trọng:** wi=(lambda_i/zi)/Σ(lambda_j/zj); depth=1/Σ(lambda_i/zi); Trực giao dùng lambda và z tuyến tính; bỏ area=0, z không hợp lệ. Tham số và biến cục bộ đối chiếu FUNCTION_REFERENCE.md; vòng lặp đi theo số pixel, số mẫu hoặc các phần tử ma trận đúng như thân hàm.
7. **Ví dụ:** Pixel đang depth=+infinity. Mặt z=6 đến trước ghi xanh,depth=6. Mặt z=2 sau ghi đỏ,depth=2. Đảo thứ tự vẫn đỏ. Với phối cảnh lambda=(1/3,1/3,1/3), z=(2,4,8), sum(lambda/z)=7/24, depth=24/7; trọng số thuộc tính=(4/7,2/7,1/7).
8. **Độ phức tạp:** O(diện tích bounding box); Z-buffer O(width*height) dùng chung toàn ảnh.
9. **Ưu điểm và hạn chế:** Cài đặt trực tiếp, dễ đặt breakpoint và thay tham số. Trực giao dùng lambda và z tuyến tính; bỏ area=0, z không hợp lệ.
10. **Lý do dùng:** Renderer CPU; game và Lab dùng chung hàm.

## fartherFace

1. **Bài toán:** So sánh hai mặt theo độ sâu trung bình.
2. **Ý tưởng:** So một giá trị.
3. **Công thức:** `first.depth>second.depth`. Chương 6, trang 14–16; nơi ghi bổ sung là kỹ thuật triển khai, không nhận là nguyên văn slide.
4. **Các bước:** 1) So một giá trị.
5. **Mã tương ứng:** `graphics/Chapter6_Rendering.cpp`, hàm `fartherFace`; vị trí dòng cập nhật trong CODE_MAP.md.

```cpp
bool fartherFace(const RenderFace& first,const RenderFace& second) { return first.depth>second.depth; }
```

6. **Đọc các dòng quan trọng:** first.depth>second.depth; Comparator chặt; bằng nhau giữ thứ tự stable_sort. Tham số và biến cục bộ đối chiếu FUNCTION_REFERENCE.md; vòng lặp đi theo số pixel, số mẫu hoặc các phần tử ma trận đúng như thân hàm.
7. **Ví dụ:** Thay tham số trong Lab hoặc xem lời gọi cụ thể tại FUNCTION_REFERENCE.md. first.depth>second.depth; đầu ra được xây dựng trực tiếp theo biểu thức này, không gọi primitive 3D tự động.
8. **Độ phức tạp:** O(1) với số thành phần cố định; nếu hàm thao tác lưới/danh sách thì tỷ lệ theo số phần tử đầu vào như vòng lặp trong code.
9. **Ưu điểm và hạn chế:** Cài đặt trực tiếp, dễ đặt breakpoint và thay tham số. Comparator chặt; bằng nhau giữ thứ tự stable_sort.
10. **Lý do dùng:** sortFacesByDepth; game và Lab dùng chung hàm.

## edgeFunction

1. **Bài toán:** Diện tích có hướng gấp đôi của tam giác 2D.
2. **Ý tưởng:** Tính hai tích và hiệu.
3. **Công thức:** `(bx-ax)(y-ay)-(by-ay)(x-ax)`. Chương 6, trang bổ sung raster; nơi ghi bổ sung là kỹ thuật triển khai, không nhận là nguyên văn slide.
4. **Các bước:** 1) Tính hai tích và hiệu.
5. **Mã tương ứng:** `graphics/Chapter6_Rendering.cpp`, hàm `edgeFunction`; vị trí dòng cập nhật trong CODE_MAP.md.

```cpp
double edgeFunction(ScreenVertex first,ScreenVertex second,double x,double y) {
    return (second.x-first.x)*(y-first.y)-(second.y-first.y)*(x-first.x);
}
```

6. **Đọc các dòng quan trọng:** (bx-ax)(y-ay)-(by-ay)(x-ax); Dấu nhất quán với area của mặt. Tham số và biến cục bộ đối chiếu FUNCTION_REFERENCE.md; vòng lặp đi theo số pixel, số mẫu hoặc các phần tử ma trận đúng như thân hàm.
7. **Ví dụ:** Thay tham số trong Lab hoặc xem lời gọi cụ thể tại FUNCTION_REFERENCE.md. (bx-ax)(y-ay)-(by-ay)(x-ax); đầu ra được xây dựng trực tiếp theo biểu thức này, không gọi primitive 3D tự động.
8. **Độ phức tạp:** O(1) với số thành phần cố định; nếu hàm thao tác lưới/danh sách thì tỷ lệ theo số phần tử đầu vào như vòng lặp trong code.
9. **Ưu điểm và hạn chế:** Cài đặt trực tiếp, dễ đặt breakpoint và thay tham số. Dấu nhất quán với area của mặt.
10. **Lý do dùng:** Barycentric; game và Lab dùng chung hàm.

## Biến quan trọng xuyên suốt

|Biến|Ý nghĩa|
|---|---|
|dx,dy|Chênh lệch tọa độ đoạn chuẩn hóa octant|
|p|Hàm quyết định dấu chọn pixel tiếp theo; circle và ellipse có công thức khởi tạo riêng|
|x0,y0 ở ellipse|Giới hạn chuyển nhánh tại tiếp tuyến độ dốc -1|
|u,v|Góc quanh Z và tham số dọc đường sinh / vĩ độ mặt cầu|
|lambda, weights|Tọa độ barycentric trên ảnh và trọng số thuộc tính sau chỉnh phối cảnh|
|inverse|Tổng lambda_i/z_i, nghịch đảo độ sâu pixel|
|normal, vertexNormals|Pháp tuyến mặt và tổng pháp tuyến mặt tại đỉnh chung|
|orientation|Dấu định thức model, giữ hướng normal ngoài khi phản chiếu|
|depth|Khoảng cách dọc trục camera; nhỏ hơn là gần hơn|
|cameraLight|Hướng nguồn sáng chuyển sang hệ camera, đã bỏ tịnh tiến|

## Cách phân biệt ba kiểu tô bóng

Lambert tính I một lần/mặt; Gouraud tính I tại đỉnh rồi nội suy I; Phong nội suy N và tính I từng pixel. Cùng nguồn sáng Lambert+ambient trong cả ba, không thêm highlight giả. Smooth normal đỉnh lấy tổng các normal mặt đơn vị; chia số mặt trước normalize cho kết quả hướng tương đương. Các điểm trùng đường nối u và tại cực được ghép normal để tránh đường gãy ánh sáng.

## Phép xén và độ sâu

Xén 2D không cứu được tam giác băng qua mắt: phép chia z trước xén tạo ảnh đảo và giá trị vô hạn. clipNearPlane hoạt động trong camera-space trước chiếu, đồng thời nội suy thuộc tính tại giao. Sau khi xén, polygon được chia fan thành tam giác. Raster dùng bounding box giới hạn ảnh; Z-buffer xóa về infinity mỗi khung. Painter chỉ lưu một depth trung bình/mặt nên không thể giải quyết thứ tự che khuất thay đổi bên trong mặt.

