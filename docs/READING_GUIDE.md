# Học để vấn đáp bản basic
1. Types.h: điểm, màu, tam giác và mesh. Triangle lưu chỉ số, không lưu lại tọa độ.
2. Chapter3_2D.cpp: drawLineBresenham; p=2dy-dx, p>=0 tăng y. steep đổi trục, step xử lý chiều âm. Tiếp theo drawCircleMidpoint và clipLineCohenSutherland.
3. Chapter4_3D.cpp: combine3D dùng ba vòng lặp nhân ma trận; transform3D tính Q=P.M. translate3D đặt độ dời hàng cuối. rotateZ dùng cos/sin. projectPerspective tính x'=D*x/z.
4. BasicGame.cpp: createPlayer/createRock khai báo đỉnh và mặt. drawMesh biến đổi và chiếu ba đỉnh, xén đa giác Sutherland–Hodgman rồi gom mặt. paintFaces sắp xa–gần, tô Scanline và viền Bresenham.
5. main.cpp: timer cập nhật game; display vẽ CPU rồi glDrawPixels. GLUT bitmap font chỉ hỗ trợ chữ.
6. Game::update: bắn trúng đá chuyển falling=true, không còn gây sát thương, sau một giây xóa. Các phần này là gameplay bổ sung, không phải thuật toán slide.

Để so trực giao và phối cảnh nhấn O. Muốn trình diễn phép quay, xem rotation trong drawGame. Với vector hàng, combine3D(rotation,translation) quay trước rồi đặt mô hình vào thế giới.

Mỗi thuật toán học năm câu: mục đích; đầu vào/kết quả; biến chính; công thức; ví dụ tính tay. Bresenham (0,0)→(5,3) có p0=1, các pixel (0,0),(1,1),(2,1),(3,2),(4,2),(5,3).

Giới hạn có chủ ý: cạnh gần/sau mắt bị bỏ nguyên cạnh trước chiếu, không có xén near-plane tổng quát. Vùng gameplay giữ đối tượng trước mắt. Painter tối giản sắp theo z trung bình; có thể sai nếu các mặt giao nhau. Đây là bước hỗ trợ chương 6 duy nhất, không có Z-buffer/tô bóng.
