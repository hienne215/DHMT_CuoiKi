# Kiểm thử bản basic chương 3–4

Cập nhật tâm/FPS: MSVC Debug build và CTest 1/1 đạt, smoke cửa sổ đạt.
Kiểm thêm tâm theo tàu, theo đường đạn và trực giao, Scanline polygon ngoài ảnh.
Chi tiết số đo CPU trước/sau xem PERFORMANCE_AND_AIM.md; FPS HUD là phép đo riêng.

Cập nhật low-poly: MSVC Debug build và CTest 1/1 đạt. Kiểm trực tiếp **745994 checks**:
thêm kiểm số màu bằng số mặt tàu, đầy đủ các bộ phận, đá 20 mặt và chỉ số đỉnh hợp lệ.
Smoke FreeGLUT thành công, đã xem ảnh framebuffer. Giữ cơ chế va chạm và luật chơi.

Cập nhật mặt tô: build MSVC Debug và CTest 1/1 đạt; chạy trực tiếp **745945 checks**. Hai kiểm tra mới xác nhận thân tàu có hơn 500 pixel tô trong vùng thân và mặt gần tô đè mặt xa đúng thứ tự. Smoke FreeGLUT tám khung thành công, đã xem ảnh màu thật. Scanline và xén polygon là chương 3; thêm Painter tối giản để sắp mặt, không có mô hình ánh sáng hay Z-buffer. Ba sắc độ chỉ là màu cố định.

Đã build MSVC Debug bằng build_visual_studio.bat; CTest 1/1 passed. Chạy test_algorithms.exe đạt **PASS 745943 checks**. Phần lớn số checks là so từng pixel, không phải số kịch bản độc lập.

Kiểm thực tế: đường thẳng 441 hướng, đầu trùng, số pixel và so Bresenham/Midpoint; đối xứng Circle Midpoint; Cohen nhận/loại/giao biên; Scanline vuông 400 pixel; ma trận đơn vị, quay Z90, thứ tự S.T; phối cảnh và z=0; trực giao; đạn quét qua đá; đá trúng đạn rơi và cộng điểm; va chạm người chơi; pause; thắng sau 60 giây; thua và restart.

Game --smoke đã mở FreeGLUT thật, vẽ tám khung rồi thoát mã 0; đã mở ảnh framebuffer để kiểm hình tàu/đá. Chữ HUD do GLUT bitmap vẽ trực tiếp nên không nằm trong PPM framebuffer. Chưa chơi thủ công đủ 60 giây; điều kiện thắng kiểm bằng mô phỏng state.

Bản basic không có chương 5–6. Không áp dụng kết quả kiểm thử 711835 của bản đầy đủ cho code đã giản lược. CMake còn cảnh báo phiên bản tối thiểu cũ của nguồn FreeGLUT, không phải lỗi biên dịch dự án.
