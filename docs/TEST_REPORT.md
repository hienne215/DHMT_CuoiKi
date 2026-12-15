# Báo cáo kiểm thử thực tế

## Sau khi làm sạch code phục vụ vấn đáp

Đã build MSVC Debug thành công, chạy trực tiếp đạt **711835 checks**, CTest **1/1 passed**, và game `--smoke` đạt tám khung hình cùng callback tổng hợp. Các thay đổi tập trung cách trình bày, tách biểu thức và biến trung gian; không thay công thức thuật toán, ngưỡng va chạm hay luật chơi. `git diff --check` cho mã C++ tự viết không báo lỗi whitespace. Nguồn thư viện vendor được giữ nguyên.

## Môi trường Visual Studio đã kiểm chứng

Đã cài và build bằng Visual Studio Community 2022/MSVC 19.44 x64; kiểm thử độc lập đạt 711835 checks, CTest Debug đạt 1/1, game Debug chạy smoke cửa sổ thành công. Xem VISUAL_STUDIO_TEST_REPORT.md cho phiên bản, đường dẫn và giới hạn kiểm chứng trong IDE.

## Cập nhật phân biệt hình ảnh

Đã chạy **PASS 711835 checks** sau cập nhật mesh địch, tinh thể, đá sần, cổng viền kép và đèn. Năm kiểm tra bổ sung xác nhận Lambert theo mặt cho vật liệu faceted, RGB của vật liệu emissive, mô hình địch/vật phẩm có hình học khác tàu người chơi, quầng sáng tăng RGB và bị vật phía trước che theo depth. Cảnh visual-review đã được mở xem trực tiếp, không thêm nhãn trên đối tượng. Phép dựng ảnh này dùng chính renderer của game.

Lượt CMake mới gặp lỗi quyền ghi thư mục build trong môi trường hiện tại; không tính là CMake đã kiểm chứng lại bản hình ảnh. Bản cập nhật được build và chạy kiểm thử bằng build_portable.ps1/clang++ trực tiếp. Kết quả CMake phía dưới là lượt kiểm chứng phiên bản trước.

## Cập nhật hiệu ứng bắn hạ

Đã build lại và chạy **PASS 711830 checks**. Bảy kiểm tra mới xác nhận: địch để lại xác rơi, cao độ giảm theo thời gian, không cộng điểm lặp, Pause dừng xác rơi, xác hết hạn sau 1.2 giây, thiên thạch bắn hạ được và Boss rơi trước khi chuyển Victory. Địch thường và thiên thạch mặc định một máu. Xác không tham gia va chạm hoặc bắn đạn; xoay bằng ma trận X/Y/Z, có vệt lửa và vụ nổ cuối. Các kết quả 711823 bên dưới là lần kiểm chứng trước cập nhật này.

Ngày: 14/12/2026. Máy Windows x64 trong phiên làm việc hiện tại.

## Môi trường và cách chạy

- Compiler thực chạy: LLVM-MinGW clang++ 22.1.7, target x86_64-w64-windows-gnu, C++17, -O2 -Wall -Wextra -Wpedantic.
- Compiler Dev-C++/TDM có sẵn bị lỗi Illegal System DLL Relocation trước khi chạy; không dùng để tuyên bố build thành công.
- FreeGLUT 3.6.0 dựng từ mã nguồn chính thức, thư viện tĩnh x64 đặt trong vendor. Mã dự án build không phát cảnh báo; nguồn Spaceball của FreeGLUT có cảnh báo dấu ngoặc thừa, không sửa thư viện.
- `build_portable.ps1`: đã build target kiểm thử, chạy, rồi build game thành công; mã thoát 0.
- `bin/test_algorithms.exe`: **PASS 711823 checks**, mã thoát 0. Đây là số phép kiểm tra điều kiện, phần lớn là so từng pixel, không phải 711823 kịch bản độc lập.
- `bin/SpaceOdyssey3D.exe --headless`: đã chạy mã thoát 0, tạo 7 ảnh menu/game/Boss/Lab.
- `bin/SpaceOdyssey3D.exe --smoke`: đã mở ngữ cảnh OpenGL/FreeGLUT thật, vẽ 8 khung và thoát mã 0. Nội dung smoke-result.txt: `PASS: GLUT display/timer/double buffer, synthetic menu/start/move/fire/pause/resume/Lab/mode callbacks: 8 frames`.
- CMake 4.5.1 + Ninja 1.13.2: configure và build đầy đủ 17 bước thành công bằng cùng clang++ 22.1.7; **CTest 1/1 Passed**, thời gian test khoảng 0.11 giây, tổng khoảng 0.12 giây. Không có lỗi/cảnh báo từ mã dự án trong lượt build này.

## Kết quả tự động

|Nhóm|Trường hợp thực sự chạy|Kết quả|
|---|---|---|
|Đường thẳng|441 hướng với dx,dy từ -10..10: ngang, dọc, chéo, dốc âm/dương, đầu trùng; đếm pixel, đầu mút, so Bresenham/Midpoint từng pixel|Đạt|
|Circle|Midpoint r=23 đối xứng ngang và đường chéo; Bresenham r=0 và r<0|Đạt; các bán kính Bresenham khác được trình diễn, chưa có kiểm chứng exhaustive|
|Ellipse|a=31,b=17 đối xứng x,y|Đạt|
|Xén đoạn|Hai hàm Cohen và Binary: trong, ngoài, cắt ngang, cắt dọc; giao đúng trong sai số 1e-6|Đạt|
|Xén polygon|Đa giác bao toàn cửa sổ cho đúng 4 đỉnh; đa giác lõm có kết quả không rỗng|Đạt ở các mẫu; chưa là chứng minh cho mọi đa giác rời thành phần|
|Scanline|Vuông 20×20=400 pixel; hình chữ L lõm=300 pixel|Đạt|
|Boundary|Biên chữ nhật kín; vùng trong 19×19=361 pixel; ngoài biên không bị tô|Đạt|
|Biến đổi 2D|Quay 90° rồi tịnh tiến (1,0)→(2,4)|Đạt|
|Biến đổi 3D|Đơn vị; X/Y/Z 90°; phản chiếu; S.T; trục quay offset, trục X, trục 0|Đạt|
|Camera/chiếu|Gốc camera; vật ở hai độ sâu; trực giao; z=0/âm; vector 0|Đạt|
|Bézier|Hai đầu; 101 mẫu so Casteljau/Bernstein; ví dụ quadratic (2,1)|Đạt|
|Mặt cong|Mọi đỉnh cầu r=2 nằm trên mặt cầu; hướng winding không âm; trụ và nón sinh mặt|Đạt; các mặt khác còn được kiểm ảnh qua Lab|
|Khử khuất|Back-face hai hướng; hai mặt chồng ở z=2,6; đảo thứ tự vẽ vẫn cùng ảnh|Đạt|
|Painter giao nhau|Hai tam giác thay đổi thứ tự gần/xa theo vị trí; ảnh Painter khác ảnh Z-buffer|Đạt: tái hiện được hạn chế, không coi Painter đúng cho cảnh này|
|Near-plane|Tam giác một đỉnh sau near thành 4 đỉnh; tất cả z>=near|Đạt|
|Nội suy phối cảnh|Kiểm depth=1/sum(lambda/z) và màu Gouraud theo trọng số hiệu chỉnh tại pixel (23,23)|Đạt|
|Tô bóng|Lambert sáng tối, Gouraud=0.72 ở ví dụ, Phong normal đồng nhất; Gouraud/Phong tạo ảnh khác nhau trên cùng cầu và nguồn sáng|Đạt|
|Tam giác suy biến|Diện tích 0 không ghi pixel|Đạt|
|Va chạm|Cầu giao/không giao; đoạn đạn xuyên qua tâm vẫn trúng|Đạt|
|Gameplay|Đá làm mất 20 máu; đạn tiêu diệt địch và cộng 100 điểm; chuyển 1→2→3, Victory, GameOver, reset, Pause không trôi thời gian|Đạt|
|Cửa sổ/callback|FreeGLUT tạo cửa sổ, display, timer, swap; gọi callback tổng hợp để start/move/fire/pause/resume/Lab/đổi mode|Đạt; chưa thay thế kiểm thử bàn phím vật lý|

## Kiểm tra ảnh thật

Đã mở và xem ảnh `screenshots/menu.png`, `game.png`, `boss.png`, `lab1.png`, `lab3.png`, `lab4.png`, `smoke.png` và `shading-comparison.png`. Ảnh PPM được framebuffer C++ xuất trực tiếp, sau đó chuyển PNG; không vẽ lại hình game bằng công cụ khác. `smoke.png` là framebuffer trong lượt chạy cửa sổ FreeGLUT. Các ảnh headless là cảnh kiểm chứng tĩnh, không phải ảnh chụp một lượt chơi đã thắng.

Ảnh so sánh dùng **cùng lưới cầu 10 bước, cùng camera, màu và hướng sáng**; trái Lambert có các mảng phẳng, giữa Gouraud nội suy cường độ, phải Phong nội suy pháp tuyến. Không thêm thành phần phản xạ gương để làm nổi bật giả.

## Phép đo giới hạn

Một lượt đo CPU, cảnh tĩnh 800×450, 12 đá, 12 bước lấy mẫu, Phong, vẽ 60 khung: 0.422274 giây, khoảng 142.088 khung/giây ở **cảnh kiểm chứng này**. Phép đo không gồm event loop, hiển thị cửa sổ hoặc cập nhật gameplay; không dùng số này để cam kết FPS game. FPS trong HUD đo thời gian callback thực tế.

## Chưa xác minh / giới hạn

- Chưa thực hiện một lượt chơi bằng bàn phím vật lý đi từ đầu tới thắng; logic thắng/thua/chơi lại đã kiểm tự động, callback đã kiểm tổng hợp.
- Chưa mở project bằng Code::Blocks trên GUI; file .cbp và hướng dẫn đã cung cấp.
- Chưa chạy compiler MinGW GCC khác, MSVC hoặc Windows máy khác; bản exe kiểm chứng là Windows x64 LLVM-MinGW.
- Không có kiểm thử exhaustive mọi hình học hoặc tự động đánh giá thẩm mỹ. Painter có hạn chế được nêu rõ; xén đa giác không phân rã tổng quát đa thành phần.
- Renderer dùng nguồn sáng định hướng, Lambert+ambient; không mô phỏng bóng đổ hoặc phản xạ gương. Không đưa các kỹ thuật đó vào danh mục đã hoàn thành.
