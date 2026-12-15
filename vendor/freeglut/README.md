# FreeGLUT 3.6.0

Phụ thuộc thư viện hỗ trợ cửa sổ; không phải thuật toán của sinh viên.

Nguồn: https://github.com/freeglut/freeglut/tree/v3.6.0

`source.zip` giữ nguyên bản tải nguồn. `include/GL` là header gốc; `lib/libfreeglut_static.a` được biên dịch Windows x86_64 bằng LLVM-MinGW 22.1.7. Bản tĩnh chỉ cần các DLL hệ thống Windows. Giữ nguyên COPYING từ nguồn.

Để tự dựng lại bằng CMake trên môi trường đã cài công cụ:

```bat
cmake -S freeglut-3.6.0 -B fg-build -DFREEGLUT_BUILD_DEMOS=OFF -DFREEGLUT_BUILD_SHARED_LIBS=OFF -DFREEGLUT_BUILD_STATIC_LIBS=ON
cmake --build fg-build --config Release
```

Trong lần kiểm chứng này dựng trực tiếp các .c nền tảng Windows theo danh sách CMakeLists của FreeGLUT, kèm util/xparsegeometry_repl.c. Define FREEGLUT_STATIC, FREEGLUT_EXPORTS, HAVE_STDINT_H, HAVE_VFPRINTF, HAVE_VSNPRINTF, FREEGLUT_PRINT_ERRORS, FREEGLUT_PRINT_WARNINGS, _WIN32_WINNT=0x0601. Biên dịch từng .c bằng clang -O2 rồi gộp object bằng llvm-ar rcs. Không chỉnh sửa mã FreeGLUT. Một cảnh báo dấu ngoặc thừa trong mã Spaceball thư viện được giữ nguyên, không phải cảnh báo mã dự án.
