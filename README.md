# SPACE ODYSSEY — BASIC

Bản low-poly mới có thân tàu, cánh, buồng lái, hai động cơ xanh và đá 20 mặt.
Chỉ thêm một hàm ghép hộp addBox; màu theo mặt vẫn là dữ liệu RGB cố định.
Xem docs/LOW_POLY_STYLE.md để giải thích cách dựng mô hình khi vấn đáp.
Bài tập C++17/OpenGL/FreeGLUT tập trung chương 3–4. Một màn duy nhất: điều khiển tàu, né hoặc bắn đá, sống sót 60 giây để thắng. Có ba máu; mỗi đá bắn hạ cộng 10 điểm, xoay và rơi trong một giây.

## Chạy
Mở cả thư mục bằng VS Code, nhấn F5 và chọn SpaceOdyssey3D - Play (MSVC x64). Hoặc chạy build_visual_studio.bat run. Visual Studio: chạy build_visual_studio.bat rồi mở build/visual-studio/SpaceOdyssey3D.sln, Ctrl+F5. CMake và FreeGLUT vẫn được cung cấp như trước.

## Điều khiển
WASD di chuyển; Space bắn; P tạm dừng/tiếp tục; O đổi trực giao/phối cảnh; Enter bắt đầu/chơi lại; Esc về menu; đóng cửa sổ để thoát.

## Đọc code
- main.cpp: cửa sổ GLUT, callback, hiển thị framebuffer và chữ bitmap thư viện.
- game/BasicGame.h, BasicGame.cpp: trạng thái, gameplay, mô hình đa giác, pipeline tô đa giác.
- graphics/Chapter3_2D.cpp: Bresenham, Midpoint, clipping, fill, ma trận 2D.
- graphics/Chapter4_3D.cpp: ma trận vector hàng Q=P.M, biến đổi và phép chiếu.
- graphics/Types.h, FrameBuffer.cpp: dữ liệu và ghi pixel.
- tests/test_algorithms.cpp: kiểm thuật toán và gameplay không cần cửa sổ.
- docs/READING_GUIDE.md: lộ trình vấn đáp.

## Phạm vi bản basic
Đã bỏ chương 5–6, Boss, địch Bézier, mặt cong, Algorithm Lab, năng lượng, cổng, radar và hiệu ứng phát sáng. Mặt được tô Scanline với ba sắc độ cố định; không tính chiếu sáng. Chỉ bổ sung Painter tối giản (sắp theo z trung bình) để tô mặt xa trước, gần sau; không có Z-buffer hoặc Gouraud/Phong. Đá dùng khối 20 mặt, tàu ghép thân/cánh và các hộp đa giác, không dùng sphere thư viện. Chữ bitmap GLUT là hỗ trợ thư viện chương 2–3.

Một số thuật toán chương 3–4 vẫn giữ để tra cứu, không phải tất cả đều được gameplay gọi. Bảng đối chiếu nêu rõ ứng dụng thật. Bản này không còn đáp ứng phạm vi đủ sáu chương của yêu cầu ban đầu; đó là thay đổi phạm vi theo lựa chọn bản basic.

Bản đầy đủ trước khi giản lược nằm trong lịch sử Git tại commit 5bd5fa4.
