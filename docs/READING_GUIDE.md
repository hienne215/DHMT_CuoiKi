# Đọc code để vấn đáp thuật toán

## Phần cần học trước

1. `graphics/Types.h`: Point2D, Point3D, Color, Triangle, Mesh. Triangle lưu chỉ số đỉnh, Mesh lưu cả đỉnh và mặt.
2. `graphics/Chapter3_2D.cpp`: bắt đầu drawLineBresenham. Với octant chuẩn, dx=x2-x1, dy=y2-y1, p=2dy-dx; p>=0 chọn tăng y. `steep` đổi trục để xử lý đường dốc, `step` chọn chiều tăng/giảm y.
3. `graphics/Chapter4_3D.cpp`: identity3D, combine3D, transform3D, translate3D, rotateZ, projectPerspective. Vector hàng Q=P.M; S.R.T thực hiện tỷ lệ rồi quay rồi tịnh tiến. Góc radian.
4. `graphics/Chapter5_Curves.cpp`: bezierCasteljau nội suy riêng x,y,z; bezierBernstein cộng các điểm theo hàm trộn. Sau đó xem createSphere/createEllipsoid và connectGrid.
5. `graphics/Chapter6_Rendering.cpp`: isBackFace, sortFacesByDepth, shadeLambert, shadeGouraud, shadePhong; cuối cùng drawTriangleZBuffer.

## Mỗi thuật toán chỉ cần trả lời rõ năm câu

- Bài toán cần giải quyết là gì?
- Đầu vào, kết quả và các biến chính là gì?
- Công thức trong slide nằm ở câu lệnh nào?
- Một ví dụ nhỏ tính tay cho kết quả gì?
- Game hoặc Lab gọi hàm này để làm gì?

Ví dụ Bresenham (0,0) đến (5,3): dx=5,dy=3,p=1. Tăng y thì cộng -4, giữ y thì cộng 6. Các pixel: (0,0),(1,1),(2,1),(3,2),(4,2),(5,3). Mở Lab 1 để xem pixel, V để xem cạnh wireframe trong game.

## Phần cần hiểu ở mức luồng gọi

Renderer::submit: model → world → pháp tuyến → camera → back-face → near clip → chiếu → danh sách mặt.
Renderer::flush: chọn wireframe/Painter/Z-buffer → ghi framebuffer.
main.cpp display: chuyển framebuffer lên cửa sổ bằng glDrawPixels.

`edgeAB`, `edgeAC` là hai cạnh của mặt; cross(edgeAB,edgeAC) tạo pháp tuyến. Không cần học thuộc toàn bộ logic sinh địch hoặc menu để giải thích Bresenham, Bézier hay ma trận.

## Phần kỹ thuật bổ sung, không gán cho slide

- Xén near-plane trước khi chia z; khác xén đoạn 2D Cohen–Sutherland.
- Trọng số nội suy phối cảnh lambda/z và chuẩn hóa lại; dùng để Gouraud/Phong không sai khi mặt nghiêng.
- Ghép pháp tuyến đỉnh trùng ở đường nối mặt cong. Đoạn duyệt cặp đỉnh O(V²) dùng cho mesh nhỏ, không phải tối ưu cho mô hình lớn.
- Quầng sáng RGB, vật liệu emissive và hoạt họa xác rơi phục vụ hình ảnh/gameplay. Lab mặc định vẫn so ba thuật toán bóng trên cùng mô hình và nguồn sáng.

## Cách trình bày ngắn

“Em tự tính đỉnh và tam giác bằng C++. Các phép biến đổi dùng vector hàng như slide. Em chiếu xuống màn hình rồi tự vẽ pixel, tính ánh sáng và Z-buffer. FreeGLUT quản lý cửa sổ và bàn phím; OpenGL chỉ hiển thị ảnh đã dựng.”

Tên hàm được giữ nguyên sau khi làm sạch code. Dùng Ctrl+F tên hàm để tìm; CODE_MAP.md ghi vị trí cập nhật. Không cần học thuộc số dòng.
