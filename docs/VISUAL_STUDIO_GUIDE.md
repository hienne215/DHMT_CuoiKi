# Mở và chạy bằng Visual Studio 2022

Visual Studio Installer là chương trình cài đặt. Visual Studio Community 2022 là IDE để đọc, sửa, debug và chạy C++.

## Môi trường

- Visual Studio Community 2022, workload Desktop development with C++.
- MSVC x64/x86, Windows SDK, C++ CMake tools.
- FreeGLUT được build trực tiếp từ mã nguồn trong `vendor/freeglut/source/freeglut-3.6.0`. Không cần tải thư viện khác hoặc sao chép DLL vào System32.
- Không dùng file `.a` của MinGW với MSVC; CMake có nhánh riêng tạo `freeglut_static.lib` đúng compiler.

## Cách đơn giản: mở solution

Để mở nhanh sau lần build đầu, nhấp đúp `open_visual_studio.bat` tại thư mục dự án. File `.vsconfig` ghi lại các thành phần cần cài nếu chuyển sang máy khác.

1. Chạy `build_visual_studio.bat` trong thư mục dự án. Script tìm Visual Studio, tạo solution, build Debug và chạy kiểm thử.
2. Mở `build/visual-studio/SpaceOdyssey3D.sln` bằng Visual Studio.
3. Chọn `Debug` và `x64` trên thanh công cụ.
4. Trong Solution Explorer, nhấp phải project `SpaceOdyssey3D` → Set as Startup Project nếu cần.
5. Nhấn Ctrl+F5 để chạy hoặc F5 để chạy với debugger.

`build_visual_studio.bat run` build, test rồi mở game.

## Cách Open Folder

File → Open → Folder, chọn thư mục chứa CMakeLists.txt. Chọn preset `Visual Studio 2022 - x64`, đợi configure/build xong, chọn target `SpaceOdyssey3D.exe` làm Startup Item rồi Ctrl+F5.

## Đọc và debug

- Mở main.cpp và đặt breakpoint tại keyboard hoặc timer bằng F9.
- Nhấn F5; nhấn phím trong cửa sổ game để dừng tại callback.
- F10 đi qua một câu lệnh, F11 đi vào hàm.
- Trong Locals/Watch, xem `game.player`, `game.health`, `game.shots` hoặc biến `dt`.
- Shift+F5 dừng debugger. Phần giải thích thuật toán xem CODE_MAP.md và FUNCTION_REFERENCE.md.

## Thư mục kết quả

- Debug: `build/visual-studio/Debug/SpaceOdyssey3D.exe`.
- Kiểm thử: `build/visual-studio/Debug/test_algorithms.exe`.
- Bản MinGW đã có vẫn nằm trong `bin/`, không bị bản MSVC ghi đè.
- Các file build có thể tạo lại từ mã nguồn và CMakePresets.json.
