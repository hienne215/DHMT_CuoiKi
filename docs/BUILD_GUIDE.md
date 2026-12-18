# Build bản basic

Ưu tiên Visual Studio/VS Code trên máy đã cài Desktop C++ và Windows SDK. Chạy build_visual_studio.bat để build/test; thêm run để mở game. Xem VISUAL_STUDIO_GUIDE.md và VSCODE_GUIDE.md.

MinGW: build.bat dùng FreeGLUT tĩnh trong vendor, build.bat test không cần GL. CMake -DBUILD_GAME=OFF chỉ build kiểm thử. Các file .cpp của game chỉ còn BasicGame.cpp. Bản này không cung cấp Code::Blocks project đã cũ.
