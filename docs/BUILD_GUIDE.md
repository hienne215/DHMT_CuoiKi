# Biên dịch và chạy

## C++17 / MinGW-w64

Dùng toolchain 64-bit còn hoạt động và FreeGLUT cùng kiến trúc. Không ghép import library 32-bit cũ với trình biên dịch 64-bit. Bộ Dev-C++ có trên máy này không khởi động được (Illegal System DLL Relocation), nên quá trình kiểm chứng dùng toolchain portable riêng trong `work/` nếu tải thành công; xem TEST_REPORT.

Nguồn chính thức: [LLVM-MinGW](https://github.com/mstorsjo/llvm-mingw/releases), [FreeGLUT](https://github.com/freeglut/freeglut). FreeGLUT là phụ thuộc hỗ trợ cửa sổ, không phải engine.

Có thể dùng MSYS2 UCRT64: cài các gói gcc, cmake, ninja và freeglut bằng trình quản lý gói của môi trường; sau đó chạy CMake trong terminal UCRT64. Không cần thay đổi mã thuật toán.

## CMake

```bat
cmake -S . -B build -G "MinGW Makefiles"
cmake --build build
ctest --test-dir build --output-on-failure
build\SpaceOdyssey3D.exe
```

Bản bàn giao có `vendor/freeglut` x64, CMake tự dùng khi compiler là MinGW GCC/Clang 64-bit trên Windows. Khi dùng thư viện riêng, đặt `-DUSE_BUNDLED_FREEGLUT=OFF`. Nếu CMake chưa tìm được, truyền `-DGLUT_INCLUDE_DIR=C:/libs/freeglut/include -DGLUT_glut_LIBRARY_RELEASE=C:/libs/freeglut/lib/libfreeglut.dll.a`. Khi dùng DLL, đặt `freeglut.dll` cạnh exe. Khi dùng bản tĩnh riêng, thêm `-DFREEGLUT_STATIC_LINK=ON`.

Kiểm thử độc lập: `cmake -S . -B build-tests -DBUILD_GAME=OFF`; build rồi ctest. Mục tiêu này không include FreeGLUT, không liên kết OpenGL.

## build.bat

```bat
set "CXX=C:\mingw64\bin\g++.exe"
set "FREEGLUT_ROOT=C:\libs\freeglut"
build.bat
bin\SpaceOdyssey3D.exe
```

Script mặc định chọn FreeGLUT tĩnh, cần `libfreeglut_static.a`. Với bản động, bỏ `-DFREEGLUT_STATIC`, đổi `-lfreeglut_static` thành `-lfreeglut` và đặt DLL cùng thư mục exe. `build.bat test` không cần thư viện.

Nếu không đặt FREEGLUT_ROOT, build.bat tự chọn thư viện trong vendor. `build_portable.ps1 -Compiler C:/mingw64/bin/g++.exe` biên dịch và kiểm thử bằng PowerShell. Tệp `SpaceOdyssey3D.cbp` mở trực tiếp trong Code::Blocks; cấu hình compiler của IDE phải trỏ đúng MinGW-w64 x64.

## Code::Blocks

1. Tạo Empty Project loại Console C++, đặt C++17 (`-std=c++17`) và UTF-8.
2. Thêm main.cpp, toàn bộ graphics/*.cpp và game/*.cpp; không thêm tests/test_algorithms.cpp vào cùng target có main.
3. Search directories → Compiler: FreeGLUT/include. Linker: FreeGLUT/lib.
4. Link thư viện tĩnh theo thứ tự: freeglut_static, opengl32, winmm, gdi32. Define FREEGLUT_STATIC.
5. Tạo target kiểm thử riêng chỉ chứa tests/test_algorithms.cpp và graphics/game, không main.cpp; không cần OpenGL.

## Giới hạn hiệu năng

Renderer CPU low-poly, mặc định 800×450; cửa sổ phóng ảnh lên 1120×630. FPS hiển thị đo theo khoảng thời gian callback, chịu giới hạn nhịp timer và chi phí CPU. Không cam kết 60 FPS. Khi chậm dùng R để giảm ảnh, - giảm lưới, J giảm đối tượng. So sánh bóng trên cùng mô hình bằng H; ánh sáng không đổi nếu không nhấn L.
