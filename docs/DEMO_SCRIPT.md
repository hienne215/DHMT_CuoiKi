# Kịch bản 13 phút

|Thời gian|Thao tác|Nội dung trình bày / code|
|---|---|---|
|0:00–1:00|Mở game, quan sát phi thuyền quay|Đề tài học đồ họa, CPU tự dựng ảnh; main.cpp chỉ glDrawPixels, swap và callback. RGB và buffer trong graphics/Types.h, FrameBuffer.cpp.|
|1:00–2:30|Enter, WASD, giữ Space; P tạm dừng|Né đá, lấy vàng, qua cổng. Game.cpp update và Collision.cpp segmentHitsSphere. Chỉ có ba màn, mỗi màn đầu 25 giây.|
|2:30–5:00|Esc, S, Enter để vào Lab; 1; Tab lần lượt|Đường thẳng, tròn, ellipse thấy từng pixel. Tab tới clipping và fill. Mở Chapter3_2D.cpp, giải thích p=2dy-dx; p=1.25-r. Boundary Fill dùng vector làm stack.|
|5:00–6:30|2; V tới wireframe; X/Y/Z; Q/E; O|Vector hàng Q=P.M. Mở Chapter4_3D.cpp rotateZ, combine3D, cameraMatrix, projectPerspective. Đổi thứ tự S.R.T ngay trong main.cpp rồi build để thấy khác. Tab chuyển quay trục bất kỳ, đối xứng.|
|6:30–8:30|3; C; [ / ]; 5–8 và WASD; Tab|So Casteljau và Bernstein; sửa điểm điều khiển. Tab tới cầu/trụ/nón/ellipsoid/tròn xoay/có quy tắc. +/- thay mẫu. Mở Chapter5_Curves.cpp, chỉ rõ u,v và connectGrid.|
|8:30–11:00|4; V tới Z-buffer; H ba lần; B; I; L; Tab|Cùng mô hình, nguồn sáng; khác vị trí tính I. Mở Chapter6_Rendering.cpp shadeLambert/Gouraud/Phong; drawTriangleZBuffer; clipNearPlane. Tắt I khi so bóng để tránh nhiễu đường pháp tuyến. Tab tới hai mặt giao nhau, so Painter với Z-buffer.|
|11:00–12:00|Mở tests/test_algorithms.cpp và chạy bin/test_algorithms.exe|Chỉ ra kiểm thử giao nhau chứng minh hạn chế Painter, đầu mút Bézier và hướng pháp tuyến. Nêu số kiểm tra thật từ TEST_REPORT.|
|12:00–13:00|Mở docs/SLIDE_MAPPING.md và CODE_MAP.md|Phân biệt nội dung slide với near clip, barycentric, nội suy phối cảnh bổ sung. Kết luận các thuật toán có thể sửa tham số và giải thích trực tiếp.|

Chuẩn bị trước: build thành công; chạy thử cả menu và Lab. Nếu không đủ thời gian chơi đến Boss, dùng ảnh boss.png của bản headless để minh họa và nói rõ đó là ảnh dựng thật từ cùng renderer, không tuyên bố đã chơi thắng. Trạng thái thắng/thua được kiểm thử trong test_algorithms.cpp.
