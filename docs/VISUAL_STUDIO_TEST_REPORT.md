# Kiểm chứng Visual Studio 2022 trên máy này

Ngày 14/12/2026.

- Đã cài Visual Studio Community 2022 17.14.46 tại `D:/Developer/VisualStudio2022`.
- Workload: Desktop development with C++; compiler MSVC 19.44.35230.0, toolset v143, x64; Windows SDK 10.0.26100.0 tại ổ D.
- Visual Studio Installer hoàn tất với mã 3010 (thành công, đề nghị khởi động lại). Không tự khởi động lại máy. Sau cài đặt, vswhere báo isComplete=true, isLaunchable=true, isRebootRequired=false.
- `build_visual_studio.bat`: configure, build Debug và CTest thành công, exit 0.
- FreeGLUT 3.6.0 được biên dịch từ nguồn bằng MSVC thành `freeglut_staticd.lib`, không liên kết thư viện MinGW với MSVC.
- `build/visual-studio/Debug/test_algorithms.exe`: **PASS 711835 checks**.
- CTest Debug: **1/1 passed**, thời gian khoảng 1.63 giây.
- `build/visual-studio/Debug/SpaceOdyssey3D.exe --smoke`: **PASS**, cửa sổ OpenGL thật, tám khung hình và callback tổng hợp start/move/fire/pause/resume/Lab/mode.
- Solution: `build/visual-studio/SpaceOdyssey3D.sln`; project khởi động SpaceOdyssey3D, debugger working directory là thư mục dự án để đọc điểm cao nhất quán.
- Đã mở Visual Studio với solution. Lần mở đầu hiển thị bước tài khoản GitHub; xác minh tài khoản là thao tác của người dùng. Chưa tuyên bố đã nhấn F5 thành công trong IDE; game Debug đã chạy trực tiếp và smoke test thành công.
- CMake có cảnh báo deprecation do yêu cầu phiên bản tối thiểu cũ của nguồn FreeGLUT; không ngăn configure/build. Không chỉnh sửa thuật toán đồ họa hoặc gameplay để cài môi trường.

## Thao tác mở bài

Nhấp đúp `open_visual_studio.bat` trong thư mục dự án. Sau màn hình thiết lập/tài khoản lần đầu, chọn Debug/x64 và Ctrl+F5; nếu cần nhấp phải project SpaceOdyssey3D → Set as Startup Project. Đăng nhập tài khoản là tùy chọn trên màn hình mở đầu đã quan sát; không cần GitHub để build bằng MSVC hay chạy bản game đã biên dịch.

## Ghi chú môi trường

CDN tải xuống có giai đoạn timeout rồi Installer tiếp tục được. Bộ đệm cài đặt ở `D:/Developer/VSCache`, thư mục thành phần dùng chung ở `D:/Developer/VSShared`. Không thay đổi DNS hoặc hosts của máy.

Thao tác dọn bản sao compiler lỗi và hai ZIP tải tạm trong workspace bị chính sách môi trường chặn; chúng được giữ nguyên. Các helper tải trước đã dừng; Installer chính đã hoàn tất.
