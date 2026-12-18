# Đồ họa đẹp hơn nhưng vẫn basic

Chỉ thêm một hàm tự định nghĩa: addBox(mesh, center, size, color).
Hàm thêm tám đỉnh hộp và mười hai tam giác, cộng offset chỉ số khi ghép vào mesh.
center là tâm, size là nửa kích thước; đây là mô hình đa giác chương 4.

createPlayer giữ một mesh duy nhất: thân, cánh, buồng lái và hai động cơ.
Mesh.faceColors lưu màu từng mặt; nếu rỗng thì dùng màu truyền cho drawMesh.
Màu mặt vẫn chọn ba sắc độ cố định, không tính Lambert, Gouraud hoặc Phong.

createRock khai báo bảng mười hai đỉnh/hai mươi mặt, chuẩn hóa và nhân bán kính
khác nhau ở từng đỉnh. Đây là khối đa diện, không lấy mẫu mặt cong chương 5.
Kích thước/collision gameplay giữ nguyên; chỉ dữ liệu hình ảnh thay đổi.

Trong drawGame: hai hộp nhỏ kéo dài tạo lửa động cơ, co giãn theo sin thời gian;
đá rơi sinh bốn mảnh dùng lại mesh đá, thu nhỏ và tịnh tiến ra ngoài.
Laser rộng hơn; nền RGB có dải màu theo hàng; HUD có panel Scanline.
Tất cả được dựng bằng pipeline CPU cũ, không có texture/shader hoặc engine.

Kiểm chứng: MSVC Debug build, CTest 1/1; chạy test_algorithms đạt 745994 checks.
Smoke FreeGLUT tám khung thành công, đã mở ảnh framebuffer để kiểm mô hình.
Chữ GLUT nằm ngoài ảnh framebuffer; ảnh preview không gồm text HUD.
Không tuyên bố có độ mượt ánh sáng như bản Phong đầy đủ ban đầu.
