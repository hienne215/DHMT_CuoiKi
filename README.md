# SPACE ODYSSEY 3D

Để học và vấn đáp, bắt đầu với [lộ trình đọc thuật toán](docs/READING_GUIDE.md), sau đó tra [vị trí hàm](docs/CODE_MAP.md). Code dùng khối lệnh có ngoặc rõ ràng, vòng lặp tách dòng và giữ tên công thức theo slide. Quy tắc trình bày nằm trong `.clang-format`; không định dạng lại nguồn thư viện trong vendor.

Phiên bản hình ảnh: thiên thạch sần màu đá, vật phẩm tinh thể vàng, địch cánh đỏ, cổng viền xanh sáng rỗng giữa, tàu người chơi xanh với động cơ sáng. Không dùng nhãn chữ trên vật thể. Xem docs/VISUAL_UPDATE.md để đối chiếu cách dựng hình với kiến thức đã học.

Bài tập lớn Đồ họa máy tính C++17, OpenGL/FreeGLUT, dựng hình bằng CPU. Dữ liệu mô hình do phương trình tham số tạo, không dùng tài nguyên tải từ Internet. Các thư viện chỉ hỗ trợ cửa sổ và hiển thị ảnh.

## Bắt đầu

- Với bản tải từ GitHub, thư mục `bin/` và `build/` được tạo sau khi biên dịch. Chạy `build_visual_studio.bat` trước, hoặc mở cả thư mục bằng VS Code rồi F5 với cấu hình trong `.vscode/`. Xem [hướng dẫn VS Code](docs/VSCODE_GUIDE.md).

- Visual Studio 2022: chạy `build_visual_studio.bat`, mở `build/visual-studio/SpaceOdyssey3D.sln`, chọn project SpaceOdyssey3D rồi Ctrl+F5. Xem [hướng dẫn Visual Studio](docs/VISUAL_STUDIO_GUIDE.md). FreeGLUT được dựng từ nguồn cùng compiler MSVC, không cần cài DLL thủ công.

- Bản Windows: mở `bin/SpaceOdyssey3D.exe` từ thư mục dự án. Dữ liệu điểm cao nằm trong thư mục làm việc.
- `build.bat test`: biên dịch và chạy kiểm thử không cần OpenGL.
- `build.bat`: đặt `CXX` là đường dẫn g++/clang++, `FREEGLUT_ROOT` là thư mục thư viện tĩnh có `include/GL/freeglut.h` và `lib/libfreeglut_static.a`.
- CMake: `cmake -S . -B build -DBUILD_GAME=OFF`, `cmake --build build`, `ctest --test-dir build --output-on-failure` để chỉ kiểm thử. Bỏ `BUILD_GAME=OFF` khi đã cài FreeGLUT.
- [Hướng dẫn chi tiết](docs/BUILD_GUIDE.md), [kịch bản bảo vệ](docs/DEMO_SCRIPT.md), [báo cáo kiểm thử thật](docs/TEST_REPORT.md).

## Điều khiển

|Phím|Tác dụng|
|---|---|
|W/S hoặc lên/xuống trong menu; Enter|Chọn / mở mục|
|WASD hoặc phím mũi tên|Phi thuyền di chuyển ngang và cao/thấp|
|Space|Giữ để bắn; năng lượng hồi theo thời gian|
|P; Esc; Enter sau kết thúc|Tạm dừng/tiếp tục; menu; chơi lại|
|V; H; B; O|Wireframe/Painter/Z-buffer; Lambert/Gouraud/Phong; back-face; phối cảnh/trực giao|
|I; L|Hiện pháp tuyến; thay hướng nguồn sáng|
|R; +/-; J/K|Độ phân giải nội bộ 640/800/960; chi tiết 6–24; số đối tượng 3–24|
|C|Đổi Casteljau/Bernstein trong game và Lab|
|1–4; Tab trong Lab|Nhóm chương 3–6; ví dụ tiếp theo|
|X/Y/Z; Q/E; = / _ trong Lab|Quay trục; camera gần/xa; tỷ lệ|
|5–8; WASD; [ / ] trong Lab|Chọn P0–P3; sửa x,z; thay t|

Màn 1 và 2 kéo dài 25 giây mỗi màn. Màn 3 kết thúc khi phá hủy Boss. Đá gây 20 sát thương, đạn địch 10, có khoảng miễn nhiễm ngắn. Vật phẩm vàng hồi năng lượng và 10 máu. Bay qua tâm cổng xanh để nhận 100 điểm. Địch và thiên thạch trúng một viên sẽ xoay, bốc cháy và rơi trong 1.2 giây rồi nổ, lần lượt cộng 100 và 50 điểm. Boss có 60 máu và cũng rơi trước khi hiện chiến thắng. Tất cả thời gian tính bằng giây.

## Đọc code

`graphics/Chapter3_2D.cpp` → `Chapter4_3D.cpp` → `Chapter5_Curves.cpp` → `Chapter6_Rendering.cpp` → `Renderer.cpp` → `game/Game.cpp` → `main.cpp`.

Quy ước: vector hàng, `Q=P.M`; thứ tự `S.R.T` nghĩa là tỷ lệ, quay, tịnh tiến. Camera dùng công thức trang 45 chương 4; trước mắt có z dương. Độ sâu nhỏ thắng; framebuffer dùng gốc trên trái. `SLIDE_MAPPING.md` nêu rõ các hiệu chỉnh lỗi slide và phần bổ sung kỹ thuật.

Pipeline: mesh → model → world → camera → back-face → near clip → projection → viewport → raster → shading → Z-test CPU → framebuffer → HUD CPU → `glDrawPixels` → swap. Không gọi phép biến đổi, chiếu sáng hay depth test của OpenGL để thay thuật toán.

`--headless` xuất ảnh PPM của menu, game, Boss và bốn Lab. `--smoke` mở FreeGLUT, vẽ 8 khung hình rồi thoát và ghi kết quả; đây là kiểm thử cửa sổ, không thay cho chơi thử thủ công.
