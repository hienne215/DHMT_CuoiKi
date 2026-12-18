# Đối chiếu bản basic
Nguồn slide đã đọc: CG.3-2D Graphics.pdf và CG.4-3D Graphics.pdf trong thư mục tài liệu người dùng. Trang đánh số PDF từ 1. Chương 1–2 cung cấp dữ liệu RGB, framebuffer và GLUT.

|Chương|Trang|Hàm|Ứng dụng|
|---|---|---|---|
|3|12–16|drawLineBresenham|Cạnh tàu, đá, đạn|
|3|17–18|drawLineMidpoint|Tâm ngắm|
|3|25–28|drawCircleMidpoint|Vòng tâm ngắm|
|3|54–61|clipLineCohenSutherland|Xén cạnh vào cửa sổ ảnh|
|3|80–82|fillPolygonScanline|Các ô máu và mặt tàu/đá|
|4|5–16|transform3D, combine3D, rotateX, rotateZ, translate3D|Model→world và đá quay/rơi|
|4|24–26|createPlayer, createRock|Polygon mesh tàu nhiều bộ phận và đá 20 mặt|
|4|38–45|cameraMatrix|World→camera theo slide|
|4|31,46–48|projectPerspective, projectOrthographic|Đổi chiếu bằng O|
|2–3|GLUT/font|glutBitmapCharacter|Chữ hỗ trợ thư viện, không tự cài|

Các hàm ellipse, Bresenham circle, binary clipping, polygon clipping, boundary fill và ma trận 2D vẫn có trong Chapter3_2D.cpp để học, nhưng không có Lab và không nhận là ứng dụng gameplay bản basic. Các phép biến đổi 3D khác vẫn giữ để tra cứu.

Không có chương 5 hoặc bộ renderer nâng cao chương 6. Có Painter tối giản trong BasicGame.cpp để tô chồng màu đúng thứ tự với cảnh đơn giản. Va chạm đoạn/cầu, luật chơi và hoạt họa rơi là bổ sung gameplay. Không có mô hình chiếu sáng hoặc Z-buffer; Painter sắp mặt xa–gần theo z trung bình, có hạn chế mặt giao nhau. Chỉ bỏ cạnh có đầu gần/sau mắt để tránh chia cho 0; không nhận là xén near-plane hoàn chỉnh.

