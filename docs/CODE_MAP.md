# Bản đồ mã nguồn sau hoàn thiện

## Hỗ trợ phân biệt hình ảnh

|Hàm|File|Đầu–cuối|Hàm gọi|Trình diễn|
|---|---|---|---|---|
|createCrystal|game/Models.cpp|32–37|Models::rebuild|Vật phẩm bát diện vàng trong game|
|createEnemyShip|game/Models.cpp|42–53|Models::rebuild|Địch cánh quặp đỏ|
|drawGlow|game/Game.cpp|170–188|drawWorldEffects|Quầng sáng RGB, phần bổ sung kỹ thuật|
|drawWorldEffects|game/Game.cpp|193–203|drawFrame|Đèn cổng, động cơ, vật phẩm và đạn|

Dòng tính từ 1, gồm cả chú thích UTF-8. Đây là danh mục định nghĩa thực, không tính khai báo header là cài đặt. Tìm hàm bằng tên nếu editor hiển thị xuống dòng mềm.

|Hàm|File|Đầu–cuối|Hàm gọi|Ứng dụng / cách trình diễn|
|---|---|---|---|---|
|AlgorithmLab::draw|game/AlgorithmLab.cpp|61–132|drawFrame (main.cpp); main (main.cpp)|Dựng cảnh của nhóm Lab hiện tại và thông số; Gameplay / Lab tương ứng|
|drawLab2D|game/AlgorithmLab.cpp|23–60|AlgorithmLab::draw (game/AlgorithmLab.cpp)|Gọi lại thuật toán 2D thật để vẽ ví dụ trên framebuffer; Gameplay / Lab tương ứng|
|AlgorithmLab::key|game/AlgorithmLab.cpp|4–22|keyboard (main.cpp)|Cập nhật tham số Lab, điểm kiểm soát và ví dụ theo phím; Gameplay / Lab tương ứng|
|segmentHitsSphere|game/Collision.cpp|6–11|Game::update (game/Game.cpp); testRendererAndGame (tests/test_algorithms.cpp)|Chiếu tâm lên đoạn quét, chặn t, thử khoảng cách để tránh đạn đi xuyên; Gameplay / Lab tương ứng|
|spheresCollide|game/Collision.cpp|2–5|segmentHitsSphere (game/Collision.cpp); Game::update (game/Game.cpp); testRendererAndGame (tests/test_algorithms.cpp)|So bình phương khoảng cách tâm với bình phương tổng bán kính; Gameplay / Lab tương ứng|
|drawWorld|game/Game.cpp|102–163|drawFrame (main.cpp)|Gửi mesh của hành tinh, trạm, người chơi, thực thể, đạn, nổ và Boss; Gameplay / Lab tương ứng|
|Game::finish|game/Game.cpp|10–10|Game::update (game/Game.cpp)|Đổi trạng thái kết thúc, lưu điểm cao, xóa phím giữ; Gameplay / Lab tương ứng|
|Game::loadScore|game/Game.cpp|3–3|main (main.cpp)|Đọc highscore.txt trong thư mục làm việc; điểm không âm; Gameplay / Lab tương ứng|
|Game::saveScore|game/Game.cpp|4–4|Game::finish (game/Game.cpp); keyboard (main.cpp)|Ghi highscore.txt khi điểm mới vượt kỷ lục; Gameplay / Lab tương ứng|
|Game::spawn|game/Game.cpp|11–18|Game::update (game/Game.cpp); main (main.cpp)|Sinh thực thể ngẫu nhiên và bốn điểm kiểm soát đường bay; Gameplay / Lab tương ứng|
|Game::start|game/Game.cpp|5–9|keyboard (main.cpp); main (main.cpp); testRendererAndGame (tests/test_algorithms.cpp)|Khởi tạo lại toàn bộ phiên chơi và random seed 2026; Gameplay / Lab tương ứng|
|Game::update|game/Game.cpp|19–101|timer (main.cpp); testRendererAndGame (tests/test_algorithms.cpp)|Cập nhật game theo dt, di chuyển, bắn, va chạm, chuyển màn và điều kiện kết thúc; Gameplay / Lab tương ứng|
|appendMesh|game/Models.cpp|2–6|createShip (game/Models.cpp)|Nối mesh nguồn vào đích sau biến đổi và cộng offset chỉ số; Gameplay / Lab tương ứng|
|createShip|game/Models.cpp|7–27|Models::rebuild (game/Models.cpp)|Ghép thân ellipsoid, buồng lái, hai cánh có quy tắc và hai động cơ trụ; Gameplay / Lab tương ứng|
|drawBoss|game/Models.cpp|66–76|drawWorld (game/Game.cpp)|Gửi lõi và bốn bộ phận quay độc lập vào renderer; Gameplay / Lab tương ứng|
|Models::rebuild|game/Models.cpp|54–65|keyboard (main.cpp); main (main.cpp)|Tạo lại các mesh cache khi độ chi tiết thay đổi; Gameplay / Lab tương ứng|
|drawHUD|game/UI.cpp|51–90|drawFrame (main.cpp)|Vẽ thông số chơi, radar, tâm ngắm và bảng trạng thái; Gameplay / Lab tương ứng|
|drawMenu|game/UI.cpp|91–111|drawFrame (main.cpp)|Vẽ năm mục menu, controls hoặc high score tùy state; Gameplay / Lab tương ứng|
|drawPanel|game/UI.cpp|31–37|AlgorithmLab::draw (game/AlgorithmLab.cpp); drawLab2D (game/AlgorithmLab.cpp); drawHUD (game/UI.cpp); drawMenu (game/UI.cpp)|Tô panel scanline rồi vẽ cạnh Bresenham; Gameplay / Lab tương ứng|
|drawStars|game/UI.cpp|38–46|AlgorithmLab::draw (game/AlgorithmLab.cpp); drawFrame (main.cpp)|Vẽ nền sao từ các chỉ số xác định và thời gian; Gameplay / Lab tương ứng|
|drawText|game/UI.cpp|3–30|AlgorithmLab::draw (game/AlgorithmLab.cpp); drawLab2D (game/AlgorithmLab.cpp); drawHUD (game/UI.cpp); drawMenu (game/UI.cpp)|Vẽ chuỗi ASCII bằng bảng bitmap 5×7 lên framebuffer; Gameplay / Lab tương ứng|
|modeName|game/UI.cpp|47–50|AlgorithmLab::draw (game/AlgorithmLab.cpp); drawHUD (game/UI.cpp)|Trả tên chế độ khử khuất và tô bóng; Gameplay / Lab tương ứng|
|boundaryFill|graphics/Chapter3_2D.cpp|407–418|drawLab2D (game/AlgorithmLab.cpp); test2D (tests/test_algorithms.cpp)|Lab Boundary Fill; Lab 1, Tab chọn ví dụ|
|clipLineBinarySubdivision|graphics/Chapter3_2D.cpp|286–308|drawLab2D (game/AlgorithmLab.cpp); test2D (tests/test_algorithms.cpp)|Lab xén 2D; Lab 1, Tab chọn ví dụ|
|clipLineCohenSutherland|graphics/Chapter3_2D.cpp|251–266|drawLab2D (game/AlgorithmLab.cpp); drawHUD (game/UI.cpp); Renderer::flush (graphics/Renderer.cpp); Renderer::submit (graphics/Renderer.cpp); test2D (tests/test_algorithms.cpp)|Wireframe và radar; Lab 1, Tab chọn ví dụ|
|clipPolygonSutherlandHodgman|graphics/Chapter3_2D.cpp|327–349|drawLab2D (game/AlgorithmLab.cpp); test2D (tests/test_algorithms.cpp)|Lab đa giác; Lab 1, Tab chọn ví dụ|
|combine2D|graphics/Chapter3_2D.cpp|455–459|drawLab2D (game/AlgorithmLab.cpp); drawHUD (game/UI.cpp); test2D (tests/test_algorithms.cpp)|Kim radar, Lab; Lab 1, Tab chọn ví dụ|
|drawCircleBresenham|graphics/Chapter3_2D.cpp|121–130|drawLab2D (game/AlgorithmLab.cpp); drawHUD (game/UI.cpp); test2D (tests/test_algorithms.cpp)|Radar, Lab; Lab 1, Tab chọn ví dụ|
|drawCircleMidpoint|graphics/Chapter3_2D.cpp|152–162|AlgorithmLab::draw (game/AlgorithmLab.cpp); drawLab2D (game/AlgorithmLab.cpp); drawHUD (game/UI.cpp); test2D (tests/test_algorithms.cpp)|Radar, vật chỉ thị; Lab 1, Tab chọn ví dụ|
|drawEllipseMidpoint|graphics/Chapter3_2D.cpp|185–205|drawLab2D (game/AlgorithmLab.cpp); drawHUD (game/UI.cpp); test2D (tests/test_algorithms.cpp)|Tâm ngắm và Lab; Lab 1, Tab chọn ví dụ|
|drawLineBresenham|graphics/Chapter3_2D.cpp|25–36|AlgorithmLab::draw (game/AlgorithmLab.cpp); drawLab2D (game/AlgorithmLab.cpp); drawHUD (game/UI.cpp); drawPanel (game/UI.cpp); drawEllipseMidpoint (graphics/Chapter3_2D.cpp); Renderer::flush (graphics/Renderer.cpp); test2D (tests/test_algorithms.cpp)|Cạnh wireframe, HUD; Lab 1, Tab chọn ví dụ|
|drawLineMidpoint|graphics/Chapter3_2D.cpp|59–71|drawLab2D (game/AlgorithmLab.cpp); drawHUD (game/UI.cpp); test2D (tests/test_algorithms.cpp)|Tâm ngắm, Lab; Lab 1, Tab chọn ví dụ|
|fillPolygonScanline|graphics/Chapter3_2D.cpp|369–385|drawLab2D (game/AlgorithmLab.cpp); drawHUD (game/UI.cpp); drawPanel (game/UI.cpp); test2D (tests/test_algorithms.cpp)|Panel và thanh trạng thái; Lab 1, Tab chọn ví dụ|
|identity2D|graphics/Chapter3_2D.cpp|436–436|rotate2D (graphics/Chapter3_2D.cpp); scale2D (graphics/Chapter3_2D.cpp); translate2D (graphics/Chapter3_2D.cpp)|Biến đổi HUD; Lab 1, Tab chọn ví dụ|
|putSymmetricPixels|graphics/Chapter3_2D.cpp|95–99|drawCircleBresenham (graphics/Chapter3_2D.cpp); drawCircleMidpoint (graphics/Chapter3_2D.cpp); drawEllipseMidpoint (graphics/Chapter3_2D.cpp)|Tròn, ellipse; Lab 1, Tab chọn ví dụ|
|regionCode|graphics/Chapter3_2D.cpp|224–231|drawHUD (game/UI.cpp); clipLineBinarySubdivision (graphics/Chapter3_2D.cpp); clipLineCohenSutherland (graphics/Chapter3_2D.cpp); clipPolygonSutherlandHodgman (graphics/Chapter3_2D.cpp); test2D (tests/test_algorithms.cpp)|Các hàm xén và radar; Lab 1, Tab chọn ví dụ|
|rotate2D|graphics/Chapter3_2D.cpp|515–518|drawLab2D (game/AlgorithmLab.cpp); drawHUD (game/UI.cpp); test2D (tests/test_algorithms.cpp)|Radar và Lab; Lab 1, Tab chọn ví dụ|
|scale2D|graphics/Chapter3_2D.cpp|497–497|drawLab2D (game/AlgorithmLab.cpp)|Lab; Lab 1, Tab chọn ví dụ|
|transform2D|graphics/Chapter3_2D.cpp|537–539|drawLab2D (game/AlgorithmLab.cpp); drawHUD (game/UI.cpp); test2D (tests/test_algorithms.cpp)|Radar, Lab; Lab 1, Tab chọn ví dụ|
|translate2D|graphics/Chapter3_2D.cpp|478–478|drawLab2D (game/AlgorithmLab.cpp); drawHUD (game/UI.cpp); test2D (tests/test_algorithms.cpp)|Radar; Lab 1, Tab chọn ví dụ|
|cameraMatrix|graphics/Chapter4_3D.cpp|248–255|AlgorithmLab::draw (game/AlgorithmLab.cpp); drawFrame (main.cpp); test3DAndCurves (tests/test_algorithms.cpp)|Camera game và Lab; Lab 2, X/Y/Z/Q/E/O|
|combine3D|graphics/Chapter4_3D.cpp|42–47|AlgorithmLab::draw (game/AlgorithmLab.cpp); drawWorld (game/Game.cpp); createShip (game/Models.cpp); drawBoss (game/Models.cpp); rotateAxis (graphics/Chapter4_3D.cpp); drawFrame (main.cpp); test3DAndCurves (tests/test_algorithms.cpp)|Model, camera; Lab 2, X/Y/Z/Q/E/O|
|identity3D|graphics/Chapter4_3D.cpp|19–23|createShip (game/Models.cpp); cameraMatrix (graphics/Chapter4_3D.cpp); rotateAxis (graphics/Chapter4_3D.cpp); rotateX (graphics/Chapter4_3D.cpp); rotateY (graphics/Chapter4_3D.cpp); rotateZ (graphics/Chapter4_3D.cpp); scale3D (graphics/Chapter4_3D.cpp); translate3D (graphics/Chapter4_3D.cpp)|Toàn bộ pipeline; Lab 2, X/Y/Z/Q/E/O|
|projectOrthographic|graphics/Chapter4_3D.cpp|297–297|Renderer::screen (graphics/Renderer.cpp); test3DAndCurves (tests/test_algorithms.cpp)|Lab so phép chiếu; Lab 2, X/Y/Z/Q/E/O|
|projectPerspective|graphics/Chapter4_3D.cpp|275–279|Renderer::screen (graphics/Renderer.cpp); test3DAndCurves (tests/test_algorithms.cpp)|Game; Lab 2, X/Y/Z/Q/E/O|
|reflect3D|graphics/Chapter4_3D.cpp|134–134|AlgorithmLab::draw (game/AlgorithmLab.cpp); test3DAndCurves (tests/test_algorithms.cpp)|Lab 3D; Lab 2, X/Y/Z/Q/E/O|
|rotateAxis|graphics/Chapter4_3D.cpp|217–228|AlgorithmLab::draw (game/AlgorithmLab.cpp); test3DAndCurves (tests/test_algorithms.cpp)|Lab trục bất kỳ; Lab 2, X/Y/Z/Q/E/O|
|rotateX|graphics/Chapter4_3D.cpp|152–155|AlgorithmLab::draw (game/AlgorithmLab.cpp); drawWorld (game/Game.cpp); createShip (game/Models.cpp); drawBoss (game/Models.cpp); rotateAxis (graphics/Chapter4_3D.cpp); test3DAndCurves (tests/test_algorithms.cpp)|Động cơ, Lab; Lab 2, X/Y/Z/Q/E/O|
|rotateY|graphics/Chapter4_3D.cpp|173–176|AlgorithmLab::draw (game/AlgorithmLab.cpp); drawWorld (game/Game.cpp); drawBoss (game/Models.cpp); rotateAxis (graphics/Chapter4_3D.cpp); test3DAndCurves (tests/test_algorithms.cpp)|Độ nghiêng tàu, Lab; Lab 2, X/Y/Z/Q/E/O|
|rotateZ|graphics/Chapter4_3D.cpp|194–197|AlgorithmLab::draw (game/AlgorithmLab.cpp); drawWorld (game/Game.cpp); rotateAxis (graphics/Chapter4_3D.cpp); drawFrame (main.cpp); keyboard (main.cpp); test3DAndCurves (tests/test_algorithms.cpp)|Menu và vật quay; Lab 2, X/Y/Z/Q/E/O|
|scale3D|graphics/Chapter4_3D.cpp|112–114|AlgorithmLab::draw (game/AlgorithmLab.cpp); drawWorld (game/Game.cpp); drawBoss (game/Models.cpp); reflect3D (graphics/Chapter4_3D.cpp); drawFrame (main.cpp); test3DAndCurves (tests/test_algorithms.cpp)|Mô hình Boss, phi thuyền; Lab 2, X/Y/Z/Q/E/O|
|transform3D|graphics/Chapter4_3D.cpp|66–70|AlgorithmLab::draw (game/AlgorithmLab.cpp); appendMesh (game/Models.cpp); Renderer::begin (graphics/Renderer.cpp); Renderer::submit (graphics/Renderer.cpp); keyboard (main.cpp); test3DAndCurves (tests/test_algorithms.cpp)|Mọi đỉnh; Lab 2, X/Y/Z/Q/E/O|
|translate3D|graphics/Chapter4_3D.cpp|90–92|AlgorithmLab::draw (game/AlgorithmLab.cpp); drawWorld (game/Game.cpp); createShip (game/Models.cpp); drawBoss (game/Models.cpp); rotateAxis (graphics/Chapter4_3D.cpp); drawFrame (main.cpp); test3DAndCurves (tests/test_algorithms.cpp)|Vị trí đối tượng; Lab 2, X/Y/Z/Q/E/O|
|bernsteinBasis|graphics/Chapter5_Curves.cpp|46–51|bezierBernstein (graphics/Chapter5_Curves.cpp)|bezierBernstein; Lab 3, Tab/C/+/−|
|bezierBernstein|graphics/Chapter5_Curves.cpp|70–74|AlgorithmLab::draw (game/AlgorithmLab.cpp); Game::update (game/Game.cpp); test3DAndCurves (tests/test_algorithms.cpp)|Đường bay và Lab; Lab 3, Tab/C/+/−|
|bezierCasteljau|graphics/Chapter5_Curves.cpp|20–26|AlgorithmLab::draw (game/AlgorithmLab.cpp); Game::update (game/Game.cpp); test3DAndCurves (tests/test_algorithms.cpp)|Địch, Boss, vật phẩm; Lab 3, Tab/C/+/−|
|connectGrid|graphics/Chapter5_Curves.cpp|94–99|createEllipsoid (graphics/Chapter5_Curves.cpp); createRevolution (graphics/Chapter5_Curves.cpp); createRuledSurface (graphics/Chapter5_Curves.cpp)|Các mặt cong; Lab 3, Tab/C/+/−|
|createCone|graphics/Chapter5_Curves.cpp|218–220|AlgorithmLab::draw (game/AlgorithmLab.cpp); Models::rebuild (game/Models.cpp); test3DAndCurves (tests/test_algorithms.cpp)|Laser, Lab; Lab 3, Tab/C/+/−|
|createCylinder|graphics/Chapter5_Curves.cpp|195–198|AlgorithmLab::draw (game/AlgorithmLab.cpp); createShip (game/Models.cpp); test3DAndCurves (tests/test_algorithms.cpp)|Động cơ; Lab 3, Tab/C/+/−|
|createEllipsoid|graphics/Chapter5_Curves.cpp|120–130|AlgorithmLab::draw (game/AlgorithmLab.cpp); createShip (game/Models.cpp); Models::rebuild (game/Models.cpp); createSphere (graphics/Chapter5_Curves.cpp)|Đá và buồng lái; Lab 3, Tab/C/+/−|
|createRevolution|graphics/Chapter5_Curves.cpp|168–175|Models::rebuild (game/Models.cpp); createCone (graphics/Chapter5_Curves.cpp); createCylinder (graphics/Chapter5_Curves.cpp)|Trạm, cổng; Lab 3, Tab/C/+/−|
|createRuledSurface|graphics/Chapter5_Curves.cpp|242–254|AlgorithmLab::draw (game/AlgorithmLab.cpp); createShip (game/Models.cpp)|Hai cánh tàu; Lab 3, Tab/C/+/−|
|createSphere|graphics/Chapter5_Curves.cpp|149–149|AlgorithmLab::draw (game/AlgorithmLab.cpp); Models::rebuild (game/Models.cpp); test3DAndCurves (tests/test_algorithms.cpp)|Hành tinh, năng lượng, Lab; Lab 3, Tab/C/+/−|
|clipNearPlane|graphics/Chapter6_Rendering.cpp|147–166|Renderer::submit (graphics/Renderer.cpp); testRendererAndGame (tests/test_algorithms.cpp)|Pipeline 3D; Lab 4, H/V/B/L|
|drawTriangleZBuffer|graphics/Chapter6_Rendering.cpp|212–246|Renderer::flush (graphics/Renderer.cpp); testRendererAndGame (tests/test_algorithms.cpp)|Renderer CPU; Lab 4, H/V/B/L|
|edgeFunction|graphics/Chapter6_Rendering.cpp|187–189|drawTriangleZBuffer (graphics/Chapter6_Rendering.cpp)|Barycentric; Lab 4, H/V/B/L|
|fartherFace|graphics/Chapter6_Rendering.cpp|110–110|Điểm vào / callback / hàm thành viên khởi tạo|sortFacesByDepth; Lab 4, H/V/B/L|
|isBackFace|graphics/Chapter6_Rendering.cpp|21–24|Renderer::submit (graphics/Renderer.cpp); testRendererAndGame (tests/test_algorithms.cpp)|Renderer; Lab 4, H/V/B/L|
|shadeGouraud|graphics/Chapter6_Rendering.cpp|65–67|drawTriangleZBuffer (graphics/Chapter6_Rendering.cpp); testRendererAndGame (tests/test_algorithms.cpp)|Gouraud pixel; Lab 4, H/V/B/L|
|shadeLambert|graphics/Chapter6_Rendering.cpp|43–46|shadePhong (graphics/Chapter6_Rendering.cpp); Renderer::submit (graphics/Renderer.cpp); testRendererAndGame (tests/test_algorithms.cpp)|Mọi chế độ bóng; Lab 4, H/V/B/L|
|shadePhong|graphics/Chapter6_Rendering.cpp|87–91|drawTriangleZBuffer (graphics/Chapter6_Rendering.cpp); testRendererAndGame (tests/test_algorithms.cpp)|Phong pixel; Lab 4, H/V/B/L|
|sortFacesByDepth|graphics/Chapter6_Rendering.cpp|128–128|Renderer::flush (graphics/Renderer.cpp); testRendererAndGame (tests/test_algorithms.cpp)|Painter; Lab 4, H/V/B/L|
|FrameBuffer::clear|graphics/FrameBuffer.cpp|8–11|drawLab2D (game/AlgorithmLab.cpp); Game::start (game/Game.cpp); Game::update (game/Game.cpp); FrameBuffer::FrameBuffer (graphics/FrameBuffer.cpp); Renderer::begin (graphics/Renderer.cpp); test2D (tests/test_algorithms.cpp); testRendererAndGame (tests/test_algorithms.cpp)|Đặt màu nền và độ sâu vô cực cho mọi pixel; Gameplay / Lab tương ứng|
|FrameBuffer::contains|graphics/FrameBuffer.cpp|12–12|boundaryFill (graphics/Chapter3_2D.cpp); FrameBuffer::getPixel (graphics/FrameBuffer.cpp); FrameBuffer::putPixel (graphics/FrameBuffer.cpp)|Kiểm tra tọa độ nằm trong ảnh; Gameplay / Lab tương ứng|
|FrameBuffer::FrameBuffer|graphics/FrameBuffer.cpp|4–7|keyboard (main.cpp)|Cấp phát mảng màu và độ sâu, kiểm tra kích thước trong 1..4096; Gameplay / Lab tương ứng|
|FrameBuffer::getPixel|graphics/FrameBuffer.cpp|14–14|drawLab2D (game/AlgorithmLab.cpp); boundaryFill (graphics/Chapter3_2D.cpp); test2D (tests/test_algorithms.cpp); testRendererAndGame (tests/test_algorithms.cpp)|Đọc màu tại pixel; ngoài ảnh trả đen; Gameplay / Lab tương ứng|
|FrameBuffer::putPixel|graphics/FrameBuffer.cpp|13–13|drawLab2D (game/AlgorithmLab.cpp); drawStars (game/UI.cpp); drawText (game/UI.cpp); boundaryFill (graphics/Chapter3_2D.cpp); drawLineBresenham (graphics/Chapter3_2D.cpp); drawLineMidpoint (graphics/Chapter3_2D.cpp); fillPolygonScanline (graphics/Chapter3_2D.cpp); putSymmetricPixels (graphics/Chapter3_2D.cpp)|Ghi màu nếu tọa độ nằm trong ảnh; Gameplay / Lab tương ứng|
|FrameBuffer::savePPM|graphics/FrameBuffer.cpp|15–19|display (main.cpp); main (main.cpp)|Ghi ảnh RGB dạng P6 nhị phân ra tệp; Gameplay / Lab tương ứng|
|Renderer::begin|graphics/Renderer.cpp|3–6|AlgorithmLab::draw (game/AlgorithmLab.cpp); Game::update (game/Game.cpp); fillPolygonScanline (graphics/Chapter3_2D.cpp); sortFacesByDepth (graphics/Chapter6_Rendering.cpp); FrameBuffer::clear (graphics/FrameBuffer.cpp); drawFrame (main.cpp)|Xóa ảnh, hàng đợi mặt, đường pháp tuyến và chuyển hướng ánh sáng sang camera; Gameplay / Lab tương ứng|
|Renderer::flush|graphics/Renderer.cpp|71–83|AlgorithmLab::draw (game/AlgorithmLab.cpp); drawFrame (main.cpp)|Vẽ hàng đợi mặt theo chế độ, sau đó vẽ các đường pháp tuyến; Gameplay / Lab tương ứng|
|Renderer::Renderer|graphics/Renderer.cpp|2–2|Điểm vào / callback / hàm thành viên khởi tạo|Khởi tạo ảnh và tiêu cự bằng width*0.65; Gameplay / Lab tương ứng|
|Renderer::screen|graphics/Renderer.cpp|7–12|AlgorithmLab::draw (game/AlgorithmLab.cpp); Renderer::submit (graphics/Renderer.cpp)|Chiếu tọa độ camera rồi ánh xạ về tọa độ pixel; Gameplay / Lab tương ứng|
|Renderer::submit|graphics/Renderer.cpp|13–70|AlgorithmLab::draw (game/AlgorithmLab.cpp); drawWorld (game/Game.cpp); drawBoss (game/Models.cpp); drawFrame (main.cpp)|Biến đổi mesh, tính normal world, xét back-face, xén near, chiếu và gom tam giác; Gameplay / Lab tương ứng|
|add|graphics/Types.h|22–22|segmentHitsSphere (game/Collision.cpp); bezierBernstein (graphics/Chapter5_Curves.cpp); bezierCasteljau (graphics/Chapter5_Curves.cpp); createRuledSurface (graphics/Chapter5_Curves.cpp); clipNearPlane (graphics/Chapter6_Rendering.cpp); shadePhong (graphics/Chapter6_Rendering.cpp); Renderer::submit (graphics/Renderer.cpp)|Cộng hai vector theo từng thành phần; Gameplay / Lab tương ứng|
|cross|graphics/Types.h|26–26|Renderer::submit (graphics/Renderer.cpp); test3DAndCurves (tests/test_algorithms.cpp)|Tích có hướng theo quy tắc bàn tay phải; Gameplay / Lab tương ứng|
|dot|graphics/Types.h|25–25|segmentHitsSphere (game/Collision.cpp); spheresCollide (game/Collision.cpp); rotateAxis (graphics/Chapter4_3D.cpp); isBackFace (graphics/Chapter6_Rendering.cpp); shadeLambert (graphics/Chapter6_Rendering.cpp); Renderer::submit (graphics/Renderer.cpp); normalize (graphics/Types.h); test3DAndCurves (tests/test_algorithms.cpp)|Tích vô hướng ba chiều; Gameplay / Lab tương ứng|
|multiply|graphics/Types.h|24–24|segmentHitsSphere (game/Collision.cpp); Models::rebuild (game/Models.cpp); bezierBernstein (graphics/Chapter5_Curves.cpp); bezierCasteljau (graphics/Chapter5_Curves.cpp); createRuledSurface (graphics/Chapter5_Curves.cpp); clipNearPlane (graphics/Chapter6_Rendering.cpp); isBackFace (graphics/Chapter6_Rendering.cpp); shadePhong (graphics/Chapter6_Rendering.cpp)|Nhân vector với vô hướng; Gameplay / Lab tương ứng|
|normalize|graphics/Types.h|27–31|shadeLambert (graphics/Chapter6_Rendering.cpp); shadePhong (graphics/Chapter6_Rendering.cpp); Renderer::begin (graphics/Renderer.cpp); Renderer::submit (graphics/Renderer.cpp); test3DAndCurves (tests/test_algorithms.cpp)|Chia vector cho độ dài; vector không trả gốc; Gameplay / Lab tương ứng|
|sameColor|graphics/Types.h|36–36|boundaryFill (graphics/Chapter3_2D.cpp); countPixels (tests/test_algorithms.cpp); test2D (tests/test_algorithms.cpp); testRendererAndGame (tests/test_algorithms.cpp)|So bằng ba kênh màu; Gameplay / Lab tương ứng|
|subtract|graphics/Types.h|23–23|segmentHitsSphere (game/Collision.cpp); spheresCollide (game/Collision.cpp); rotateAxis (graphics/Chapter4_3D.cpp); clipNearPlane (graphics/Chapter6_Rendering.cpp); Renderer::begin (graphics/Renderer.cpp); Renderer::submit (graphics/Renderer.cpp); test3DAndCurves (tests/test_algorithms.cpp)|Lấy độ dời giữa hai điểm/vector; Gameplay / Lab tương ứng|
|tint|graphics/Types.h|32–35|drawTriangleZBuffer (graphics/Chapter6_Rendering.cpp)|Nhân RGB với cường độ bị chặn vào [0,1]; Gameplay / Lab tương ứng|
|display|main.cpp|31–54|Điểm vào / callback / hàm thành viên khởi tạo|Dựng khung, chuyển RGB qua glDrawPixels, đổi buffer và xử lý smoke; Mở game, menu và các phím|
|drawFrame|main.cpp|18–30|display (main.cpp); main (main.cpp)|Chọn cảnh menu, gameplay hoặc Lab và dựng đầy đủ ảnh CPU; Mở game, menu và các phím|
|keyboard|main.cpp|56–90|special (main.cpp)|Điều phối menu, trạng thái, phím giữ, chế độ renderer và Lab; Mở game, menu và các phím|
|keyboardUp|main.cpp|91–91|specialUp (main.cpp)|Xóa trạng thái phím ASCII khi nhả; Mở game, menu và các phím|
|main|main.cpp|109–136|Điểm vào / callback / hàm thành viên khởi tạo|Điểm vào chương trình hoặc bộ kiểm thử; xem tệp nguồn tương ứng; Mở game, menu và các phím|
|reshape|main.cpp|55–55|Điểm vào / callback / hàm thành viên khởi tạo|Ghi kích thước cửa sổ và cập nhật viewport; Mở game, menu và các phím|
|special|main.cpp|92–96|Điểm vào / callback / hàm thành viên khởi tạo|Ánh xạ phím mũi tên sang WASD; Mở game, menu và các phím|
|specialUp|main.cpp|97–100|Điểm vào / callback / hàm thành viên khởi tạo|Ánh xạ sự kiện nhả mũi tên; Mở game, menu và các phím|
|timer|main.cpp|101–108|Điểm vào / callback / hàm thành viên khởi tạo|Đo dt/fps, cập nhật hoạt họa/game và lên lịch callback kế tiếp; Mở game, menu và các phím|
|check|tests/test_algorithms.cpp|6–9|test2D (tests/test_algorithms.cpp); test3DAndCurves (tests/test_algorithms.cpp); testRendererAndGame (tests/test_algorithms.cpp)|Tăng số kiểm tra và ném lỗi nếu điều kiện sai; Chạy bin/test_algorithms.exe|
|countPixels|tests/test_algorithms.cpp|12–12|test2D (tests/test_algorithms.cpp); testRendererAndGame (tests/test_algorithms.cpp)|Đếm pixel trùng RGB; Chạy bin/test_algorithms.exe|
|main|tests/test_algorithms.cpp|201–204|Điểm vào / callback / hàm thành viên khởi tạo|Điểm vào chương trình hoặc bộ kiểm thử; xem tệp nguồn tương ứng; Chạy bin/test_algorithms.exe|
|near|tests/test_algorithms.cpp|10–10|nearPoint (tests/test_algorithms.cpp); test2D (tests/test_algorithms.cpp); test3DAndCurves (tests/test_algorithms.cpp); testRendererAndGame (tests/test_algorithms.cpp)|So hai số thực theo sai số tuyệt đối; Chạy bin/test_algorithms.exe|
|nearPoint|tests/test_algorithms.cpp|11–11|test3DAndCurves (tests/test_algorithms.cpp)|So ba thành phần điểm bằng near; Chạy bin/test_algorithms.exe|
|test2D|tests/test_algorithms.cpp|21–73|main (tests/test_algorithms.cpp)|Kiểm thử raster, clipping, fill và ma trận 2D; Chạy bin/test_algorithms.exe|
|test3DAndCurves|tests/test_algorithms.cpp|74–104|main (tests/test_algorithms.cpp)|Kiểm thử ma trận, camera, chiếu, Bézier và mặt tham số; Chạy bin/test_algorithms.exe|
|testFace|tests/test_algorithms.cpp|13–20|testRendererAndGame (tests/test_algorithms.cpp)|Tạo tam giác chuẩn trong ảnh 64×64 với ba độ sâu; Chạy bin/test_algorithms.exe|
|testRendererAndGame|tests/test_algorithms.cpp|105–200|main (tests/test_algorithms.cpp)|Kiểm thử visibility, shading, near clip, collision và state machine; Chạy bin/test_algorithms.exe|

