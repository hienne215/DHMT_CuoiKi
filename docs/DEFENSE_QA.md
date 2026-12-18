# Vấn đáp ngắn cho bản basic

1. **Thuật toán chính ở đâu?** Chapter3_2D.cpp và Chapter4_3D.cpp; gameplay gọi trong BasicGame.cpp.
2. **p của Bresenham là gì?** Tham số quyết định pixel; p0=2dy-dx sau đổi về octant chuẩn, không phải hệ số góc.
3. **Vì sao có steep?** Đổi vai x,y khi đường dốc đứng để bước theo trục dài hơn.
4. **Circle Midpoint bắt đầu thế nào?** (0,r), p=1.25-r; vẽ tám điểm đối xứng.
5. **Cohen nhận hoặc loại khi nào?** OR mã vùng bằng 0 nhận; AND khác 0 loại; còn lại tìm giao biên rồi lặp.
6. **Scanline làm gì?** Tìm giao từng hàng với các cạnh, sắp hoành độ, tô theo cặp; dùng vẽ ô máu.
7. **Ma trận dùng quy ước nào?** Vector hàng Q=P.M. R.T nghĩa là quay trước, tịnh tiến sau.
8. **Vì sao dùng 4×4?** Tọa độ thuần nhất cho phép đưa cả tịnh tiến vào phép nhân ma trận.
9. **Phối cảnh tính thế nào?** x'=D*x/z, y'=D*y/z; độ sâu tăng làm ảnh nhỏ.
10. **Trực giao khác gì?** Bỏ z, giữ x,y; không thu nhỏ theo khoảng cách. Nhấn O để so.
11. **Đá/tàu dựng thế nào?** Tàu ghép thân/cánh/hộp động cơ và đá 20 mặt từ đỉnh và tam giác; không dùng mặt cầu có sẵn.
12. **Màu mặt tính thế nào?** Tô Scanline chương 3; mỗi mặt chọn một trong ba sắc độ cố định. Painter đơn giản sắp mặt xa trước, gần sau; không tính ánh sáng.
13. **OpenGL thực hiện gì?** Hiển thị RGB framebuffer và chữ bitmap; biến đổi, chiếu, xén và raster cạnh do C++ tự tính.
14. **Có chương 5–6 không?** Phạm vi chính chương 3–4, có bổ sung Painter tối giản để hiển thị mặt tô. Không có Bézier, Z-buffer hoặc Phong.
15. **Vì sao không chia z=0?** drawMesh bỏ cạnh có đầu gần/sau mắt; projectPerspective cũng kiểm tra z. Đây chưa phải near-clipping tổng quát.
16. **Va chạm có trong slide không?** Là phần bổ sung gameplay: điểm gần nhất trên đoạn đạn so với cầu bao đá.
