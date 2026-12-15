# Tiến độ

- Làm sạch để vấn đáp: trình bày lại code tự viết, mở rộng công thức Casteljau theo x/y/z, tách cạnh AB/AC và pháp tuyến thành biến riêng, điều khiển dùng if dễ đọc. Giữ thuật toán và tên hàm, không thêm framework. Đã build MSVC Debug và CTest 1/1 đạt sau thay đổi. Vị trí code cập nhật trong CODE_MAP và FUNCTION_REFERENCE; lộ trình học trong READING_GUIDE.

- Môi trường Visual Studio: đã cài Community 2022 + Desktop C++, MSVC x64 và Windows SDK; build FreeGLUT từ nguồn, tạo solution, Debug build và CTest 1/1 đạt, 711835 checks đạt, smoke game Debug đạt. Màn xác minh GitHub khi mở IDE là bước người dùng tự xử lý; không cần GitHub cho build CLI.

- Cập nhật hình ảnh không nhãn: tinh thể vàng, đá sần, địch cánh đỏ, cổng sáng rỗng và động cơ xanh; bộ kiểm thử đạt 711835 checks. Các phép model/chiếu/raster/khử khuất vẫn do CPU cài đặt theo chương; trang trí RGB được ghi riêng trong VISUAL_UPDATE.md.

- Cập nhật theo phản hồi: địch/thiên thạch bị bắn sẽ rơi xoay, cháy rồi nổ; Boss có hoạt họa rơi trước Victory. Đã build lại và chạy 711830 kiểm tra đạt.

- Giai đoạn 1: đã tìm và trích xuất đủ 7 PDF; lập bảng đối chiếu trước mã nguồn.
- Giai đoạn 2: có Types, framebuffer và đủ thuật toán chương 3; kiểm thử độc lập đã chạy.
- Giai đoạn 3: ma trận vector hàng, camera theo trang 45 và hai phép chiếu; kiểm thử đơn vị/quay/chiếu đã chạy.
- Giai đoạn 4: Casteljau/Bernstein và sáu loại mặt; kiểm số và ảnh Lab đã chạy.
- Giai đoạn 5: Back-face/Painter/Z-buffer; Lambert/Gouraud/Phong; near clip và nội suy phối cảnh bổ sung; kiểm số và ảnh so sánh đã chạy.
- Giai đoạn 6: ba màn, Boss, đạn, vật phẩm, cổng, collision, chuyển trạng thái; kiểm logic đã chạy.
- Giai đoạn 7: menu/HUD/radar và bốn nhóm Algorithm Lab; ảnh và smoke callback đã chạy.
- Giai đoạn 8: đã build bằng LLVM-MinGW, 711823 kiểm tra đạt; CMake build đầy đủ và CTest 1/1 đạt. Tài liệu tiếng Việt, 70 câu vấn đáp, exe Windows x64, ảnh và thư viện tĩnh đã được bàn giao trong outputs/SpaceOdyssey3D; bản ZIP chứa cùng dự án.

Ghi chú quy trình: toolchain cũ bị lỗi DLL, nên giai đoạn 2–7 được viết trước, sau đó kiểm chứng tích hợp khi toolchain portable tải xong. Không khẳng định đã biên dịch riêng sau từng giai đoạn trong khoảng chờ compiler. Kết quả và phần chưa xác minh xem docs/TEST_REPORT.md.
