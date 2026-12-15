# Đối chiếu slide — Space Odyssey 3D

Nguồn: 7 PDF trong `D:/N3/K1_N3/Do_Hoa_May_Tinh/1. Slides`. Trang dưới đây là trang PDF (đánh số từ 1). Đã trích xuất toàn bộ văn bản; công thức dạng ảnh được đối chiếu thêm khi cần. Chương 0: 7 trang; chương 1: 58; chương 2: 30; chương 3: 136; chương 4: 51; chương 5: 33; chương 6: 35.

Bảng gốc được lập trước khi lập trình. Danh mục định nghĩa cuối cùng ở cuối tệp; số dòng đối chiếu CODE_MAP.md.

|Chương|Trang|Thuật toán / công thức|File, hàm dự kiến|Ứng dụng|
|---|---|---|---|---|
|1|4,18,41,50,52–56|RGB; framebuffer; modeling/rendering|Types.h, FrameBuffer.cpp|Toàn bộ ảnh|
|2|10–20,24|GLUT callbacks, double buffer, image primitive|main.cpp|Thư viện hỗ trợ cửa sổ, chữ, hiển thị pixel|
|3|12–18|Bresenham, Midpoint: p=2dy-dx|Chapter3_2D.cpp: drawLineBresenham, drawLineMidpoint|HUD, wireframe, Lab|
|3|19–28|Circle: p=3-2r; p=5/4-r|drawCircleBresenham, drawCircleMidpoint|Radar, Lab|
|3|39–44|Ellipse: F=b²x²+a²y²-a²b²|drawEllipseMidpoint|Lab, HUD|
|3|54–61|Mã vùng; OR=0 nhận; AND!=0 loại|clipLineCohenSutherland|HUD, cạnh mô hình|
|3|62–70|M=(P+Q)/2|clipLineBinarySubdivision|Lab|
|3|73–76|Xén qua từng nửa mặt phẳng|clipPolygonSutherlandHodgman|Lab|
|3|80–82|Giao dòng quét, sắp xếp, tô từng cặp|fillPolygonScanline|HUD|
|3|83–88|Loang 4 láng giềng với stack|boundaryFill|Lab|
|3|112–123|Q=P.M, ma trận 3×3|translate2D, rotate2D, scale2D|Radar, Lab|
|4|5–16|Q=P.M; tịnh tiến, tỷ lệ, đối xứng, quay|Chapter4_3D.cpp|Mọi mô hình|
|4|13–14|T(-P0)Rx(phi)Ry(-theta)Rz(a)Ry(theta)Rx(-phi)T(P0)|rotateAxis|Lab|
|4|20–26|Danh sách đỉnh, mặt|Mesh, Models.cpp|Phi thuyền, Boss|
|4|31,45–49|Camera; x'=D*x0/z0; trực giao x'=x0|cameraMatrix, projectPerspective, projectOrthographic|Game và Lab|
|5|6–9|P_i^r=(1-t)P_i^(r-1)+tP_(i+1)^(r-1)|bezierCasteljau|Địch, Boss, vật phẩm|
|5|10–15|P(t)=Σ C(n,k)(1-t)^(n-k)t^k Pk|bezierBernstein|Địch, Lab|
|5|17–25|P(u,v)=(1-v)P0(u)+vP1(u)|createRuledSurface, createCylinder, createCone|Cánh, động cơ|
|5|26–29|X(v)cos(u), X(v)sin(u), Z(v)|createRevolution, createSphere, createEllipsoid|Trạm, hành tinh, đá|
|6|11–13|N=(B-A)×(C-A); N.V≥0 thấy|isBackFace|Khử mặt sau|
|6|14–16|z trung bình, xa đến gần|sortFacesByDepth|Painter|
|6|17–20|Depth=max; z<Depth cập nhật|drawTriangleZBuffer|Renderer CPU|
|6|24–27|I=Is*kd*cos(theta); +Ia*ka trang 25|shadeLambert|Mặt phẳng|
|6|28–31|Pháp tuyến đỉnh trung bình; nội suy I|shadeGouraud|Bề mặt mịn|
|6|32–33|Nội suy N, chuẩn hóa, tính I|shadePhong|Bề mặt mịn|

## Quy ước và hiệu chỉnh có giải thích

- Vector hàng; trục thế giới thuận tay phải; góc radian, dương theo quy tắc trang 11 chương 4. Camera sử dụng đúng công thức trang 45, hệ camera trái, z>0 ở trước mắt. Màn hình y hướng xuống.
- Trang 14 chương 4 ghi cos(theta)=kz/|k| sau khi đã quay X; đúng là d/|k|, d=sqrt(ky²+kz²). Dùng atan2(kx,d). Thay kz bằng độ dài hình chiếu sau phép quay là hệ quả trực tiếp của bước căn trục, không thay bằng Rodrigues.
- 5/4 và 1/4 trong code slide chương 3 phải viết 1.25 và 0.25 để tránh chia nguyên. Ellipse dùng hai nhánh độc lập từ hai đầu như trang 43–44.
- Trang 33 chương 6 trộn tỷ số đoạn với trọng số nội suy và khai triển có lỗi. Dùng trọng số affine có tổng bằng 1; ví dụ AP/PD=m thì trọng số của D là m/(1+m).
- Bổ sung kỹ thuật: xén near-plane trước chiếu; barycentric rasterization; nội suy thuộc tính với trọng số (lambda/z)/sum(lambda/z). Trực giao dùng lambda trực tiếp. Không gán các phần này cho slide.
- Không dùng mô hình phản xạ gương Phong: **tô bóng Phong** ở đây nội suy pháp tuyến rồi áp dụng Lambert và môi trường trang 25.

## Phân loại ứng dụng

Bổ sung hình ảnh: `createCrystal`/`createEnemyShip` dùng polygon mesh chương 4 trang 24–26, cánh địch áp dụng đối xứng trang 7; cổng viền kép dùng mặt tròn xoay chương 5 trang 26. Cờ faceted chọn đúng Lambert theo mặt; đèn emissive là màu RGB tự sáng. Quầng sáng cộng RGB trong `drawGlow` là trang trí bổ sung, không gán cho thuật toán slide. Chi tiết xem VISUAL_UPDATE.md.

- **Gameplay:** ma trận 3D/camera/chiếu, polygon mesh, Bézier (địch, Boss, năng lượng), cầu/ellipsoid/trụ/nón/tròn xoay/mặt có quy tắc; Back-face, Painter, Z-buffer, Lambert, Gouraud, Phong. Wireframe gọi Bresenham.
- **Giao diện:** RGB/framebuffer, Bresenham/Midpoint line, hai circle, ellipse, Cohen–Sutherland, Scanline, ma trận 3×3, bitmap font tự lưu.
- **Trình diễn Lab:** tất cả các nhóm thuật toán; Binary Subdivision, Sutherland–Hodgman và Boundary Fill được trình diễn ở Lab, không nhận là cơ chế gameplay. Đối xứng và quay trục bất kỳ có ví dụ riêng trong Lab 2.
- **Thư viện hỗ trợ:** FreeGLUT tạo cửa sổ, sự kiện và double buffering; OpenGL chuyển framebuffer qua image primitive glDrawPixels. Bitmap font trong dự án là bảng CPU 5×7, không dùng font thư viện.
- **Chưa triển khai:** không có thuật toán bắt buộc nào chỉ dừng ở khai báo. Những tính năng ngoài phạm vi như shadow, texture, phản xạ gương không được tính là đã làm. Hạn chế kiểm chứng của từng nhóm xem TEST_REPORT.md, đặc biệt chưa chơi thủ công một lượt từ đầu đến thắng và chưa mở Code::Blocks GUI.
## Danh mục cài đặt cuối cùng

Kiểm thử tự động xem TEST_REPORT; nhãn kiểm thử dưới đây phân biệt kiểm trực tiếp và chạy qua ảnh headless. Không suy từ tồn tại khai báo thành hoàn thành.

|Chương|Trang|Hàm thực|Vị trí|Ứng dụng|Kiểm chứng|
|---|---|---|---|---|---|
|3|83–88|boundaryFill|graphics/Chapter3_2D.cpp:407|Lab Boundary Fill|Có kiểm thử tự động trực tiếp|
|3|62–70|clipLineBinarySubdivision|graphics/Chapter3_2D.cpp:286|Lab xén 2D|Có kiểm thử tự động trực tiếp|
|3|54–61|clipLineCohenSutherland|graphics/Chapter3_2D.cpp:251|Wireframe và radar|Có kiểm thử tự động trực tiếp|
|3|73–76|clipPolygonSutherlandHodgman|graphics/Chapter3_2D.cpp:327|Lab đa giác|Có kiểm thử tự động trực tiếp|
|3|105,123|combine2D|graphics/Chapter3_2D.cpp:455|Kim radar, Lab|Có kiểm thử tự động trực tiếp|
|3|21–24|drawCircleBresenham|graphics/Chapter3_2D.cpp:121|Radar, Lab|Có kiểm thử tự động trực tiếp|
|3|25–28|drawCircleMidpoint|graphics/Chapter3_2D.cpp:152|Radar, vật chỉ thị|Có kiểm thử tự động trực tiếp|
|3|39–44|drawEllipseMidpoint|graphics/Chapter3_2D.cpp:185|Tâm ngắm và Lab|Có kiểm thử tự động trực tiếp|
|3|12–16|drawLineBresenham|graphics/Chapter3_2D.cpp:25|Cạnh wireframe, HUD|Có kiểm thử tự động trực tiếp|
|3|17–18|drawLineMidpoint|graphics/Chapter3_2D.cpp:59|Tâm ngắm, Lab|Có kiểm thử tự động trực tiếp|
|3|80–82|fillPolygonScanline|graphics/Chapter3_2D.cpp:369|Panel và thanh trạng thái|Có kiểm thử tự động trực tiếp|
|3|120–121|identity2D|graphics/Chapter3_2D.cpp:436|Biến đổi HUD|Kiểm gián tiếp qua pipeline/ảnh; xem giới hạn TEST_REPORT|
|3|20,30|putSymmetricPixels|graphics/Chapter3_2D.cpp:95|Tròn, ellipse|Kiểm gián tiếp qua pipeline/ảnh; xem giới hạn TEST_REPORT|
|3|54–56|regionCode|graphics/Chapter3_2D.cpp:224|Các hàm xén và radar|Có kiểm thử tự động trực tiếp|
|3|117,121|rotate2D|graphics/Chapter3_2D.cpp:515|Radar và Lab|Có kiểm thử tự động trực tiếp|
|3|113,121|scale2D|graphics/Chapter3_2D.cpp:497|Lab|Kiểm gián tiếp qua pipeline/ảnh; xem giới hạn TEST_REPORT|
|3|120–123|transform2D|graphics/Chapter3_2D.cpp:537|Radar, Lab|Có kiểm thử tự động trực tiếp|
|3|112,120–121|translate2D|graphics/Chapter3_2D.cpp:478|Radar|Có kiểm thử tự động trực tiếp|
|4|38–45|cameraMatrix|graphics/Chapter4_3D.cpp:248|Camera game và Lab|Có kiểm thử tự động trực tiếp|
|4|16|combine3D|graphics/Chapter4_3D.cpp:42|Model, camera|Có kiểm thử tự động trực tiếp|
|4|5|identity3D|graphics/Chapter4_3D.cpp:19|Toàn bộ pipeline|Có kiểm thử tự động trực tiếp|
|4|31,48|projectOrthographic|graphics/Chapter4_3D.cpp:297|Lab so phép chiếu|Có kiểm thử tự động trực tiếp|
|4|46–48|projectPerspective|graphics/Chapter4_3D.cpp:275|Game|Có kiểm thử tự động trực tiếp|
|4|7–8|reflect3D|graphics/Chapter4_3D.cpp:134|Lab 3D|Có kiểm thử tự động trực tiếp|
|4|13–14|rotateAxis|graphics/Chapter4_3D.cpp:217|Lab trục bất kỳ|Có kiểm thử tự động trực tiếp|
|4|11–12|rotateX|graphics/Chapter4_3D.cpp:152|Động cơ, Lab|Có kiểm thử tự động trực tiếp|
|4|11–12|rotateY|graphics/Chapter4_3D.cpp:173|Độ nghiêng tàu, Lab|Có kiểm thử tự động trực tiếp|
|4|11–12|rotateZ|graphics/Chapter4_3D.cpp:194|Menu và vật quay|Có kiểm thử tự động trực tiếp|
|4|9–10|scale3D|graphics/Chapter4_3D.cpp:112|Mô hình Boss, phi thuyền|Có kiểm thử tự động trực tiếp|
|4|5–16|transform3D|graphics/Chapter4_3D.cpp:66|Mọi đỉnh|Có kiểm thử tự động trực tiếp|
|4|6|translate3D|graphics/Chapter4_3D.cpp:90|Vị trí đối tượng|Có kiểm thử tự động trực tiếp|
|5|10–14|bernsteinBasis|graphics/Chapter5_Curves.cpp:46|bezierBernstein|Kiểm gián tiếp qua pipeline/ảnh; xem giới hạn TEST_REPORT|
|5|10–15|bezierBernstein|graphics/Chapter5_Curves.cpp:70|Đường bay và Lab|Có kiểm thử tự động trực tiếp|
|5|6–9|bezierCasteljau|graphics/Chapter5_Curves.cpp:20|Địch, Boss, vật phẩm|Có kiểm thử tự động trực tiếp|
|5|30–31; bổ sung mesh|connectGrid|graphics/Chapter5_Curves.cpp:94|Các mặt cong|Kiểm gián tiếp qua pipeline/ảnh; xem giới hạn TEST_REPORT|
|5|24–25|createCone|graphics/Chapter5_Curves.cpp:218|Laser, Lab|Có kiểm thử tự động trực tiếp|
|5|21–23|createCylinder|graphics/Chapter5_Curves.cpp:195|Động cơ|Có kiểm thử tự động trực tiếp|
|5|29|createEllipsoid|graphics/Chapter5_Curves.cpp:120|Đá và buồng lái|Kiểm gián tiếp qua pipeline/ảnh; xem giới hạn TEST_REPORT|
|5|26,30–31|createRevolution|graphics/Chapter5_Curves.cpp:168|Trạm, cổng|Kiểm gián tiếp qua pipeline/ảnh; xem giới hạn TEST_REPORT|
|5|17–20|createRuledSurface|graphics/Chapter5_Curves.cpp:242|Hai cánh tàu|Kiểm gián tiếp qua pipeline/ảnh; xem giới hạn TEST_REPORT|
|5|27–28|createSphere|graphics/Chapter5_Curves.cpp:149|Hành tinh, năng lượng, Lab|Có kiểm thử tự động trực tiếp|
|4|bổ sung kỹ thuật|clipNearPlane|graphics/Chapter6_Rendering.cpp:147|Pipeline 3D|Có kiểm thử tự động trực tiếp|
|6|17–20; bổ sung nội suy phối cảnh|drawTriangleZBuffer|graphics/Chapter6_Rendering.cpp:212|Renderer CPU|Có kiểm thử tự động trực tiếp|
|6|bổ sung raster|edgeFunction|graphics/Chapter6_Rendering.cpp:187|Barycentric|Kiểm gián tiếp qua pipeline/ảnh; xem giới hạn TEST_REPORT|
|6|14–16|fartherFace|graphics/Chapter6_Rendering.cpp:110|sortFacesByDepth|Kiểm gián tiếp qua pipeline/ảnh; xem giới hạn TEST_REPORT|
|6|11–13|isBackFace|graphics/Chapter6_Rendering.cpp:21|Renderer|Có kiểm thử tự động trực tiếp|
|6|28–31|shadeGouraud|graphics/Chapter6_Rendering.cpp:65|Gouraud pixel|Có kiểm thử tự động trực tiếp|
|6|24–27|shadeLambert|graphics/Chapter6_Rendering.cpp:43|Mọi chế độ bóng|Có kiểm thử tự động trực tiếp|
|6|32–33|shadePhong|graphics/Chapter6_Rendering.cpp:87|Phong pixel|Có kiểm thử tự động trực tiếp|
|6|14–16|sortFacesByDepth|graphics/Chapter6_Rendering.cpp:128|Painter|Có kiểm thử tự động trực tiếp|

