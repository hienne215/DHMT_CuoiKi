# Chạy trong Visual Studio Code

Đã cấu hình cho VS Code tại máy này, tái sử dụng compiler MSVC và Windows SDK đã cài với Visual Studio 2022. Không cần chạy IDE Visual Studio để dùng VS Code.

1. Nhấp đúp `open_vscode.bat` hoặc VS Code → File → Open Folder → chọn thư mục SpaceOdyssey3D chứa CMakeLists.txt.
2. Nếu VS Code hỏi Workspace Trust, chỉ xác nhận tin cậy khi bạn nhận diện đúng thư mục bài tập này.
3. Chọn cấu hình Run and Debug `SpaceOdyssey3D - Play (MSVC x64)`.
4. Nhấn F5: build toàn bộ project, chạy kiểm thử rồi mở game với debugger.
5. Ctrl+F5 chạy không debug; Ctrl+Shift+B chỉ build và kiểm thử.

Không dùng nút Run Code của Code Runner để chạy riêng main.cpp, vì bài có nhiều file và phải liên kết FreeGLUT/OpenGL.

## Đọc và debug

Mở main.cpp, nhấn F9 ở keyboard hoặc timer để đặt breakpoint, F5 để chạy, nhấn phím trong cửa sổ game. Dùng F10 đi qua câu lệnh, F11 đi vào hàm; xem Locals/Watch như `game.player`, `game.health` hoặc `dt`. Shift+F5 dừng phiên debug.

## Cấu hình đã tạo

- `.vscode/tasks.json`: gọi build_visual_studio.bat bằng cmd tại thư mục dự án; build nhiều file và CTest, không phụ thuộc việc mở VS Code từ Developer Command Prompt.
- `.vscode/launch.json`: cppvsdbg cho game, kiểm thử thuật toán và smoke test.
- `.vscode/settings.json`: UTF-8, CMake Presets và CMake từ Visual Studio đã cài.
- `.vscode/c_cpp_properties.json`: MSVC x64, C++17 và header FreeGLUT, nhận cấu hình IntelliSense qua CMake Tools.
- `.vscode/extensions.json`: extension Microsoft C/C++ và CMake Tools, đều đã có trên máy.

Đường dẫn compiler và CMake trong cấu hình là của máy hiện tại. Khi chuyển sang máy khác, cài bộ Desktop C++ rồi điều chỉnh hai đường dẫn này hoặc để CMake Tools nhận compiler tương ứng.

Tham khảo chính thức: [MSVC trong VS Code](https://code.visualstudio.com/docs/cpp/config-msvc), [cấu hình debugger C++](https://code.visualstudio.com/docs/cpp/launch-json-reference).
