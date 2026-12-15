# Câu hỏi vấn đáp bám sát mã nguồn

## Chương 1

### 1. Modeling ở đâu?

game/Models.cpp tạo Mesh; vertices lưu điểm, faces lưu chỉ số; Renderer::submit chuyển mesh thành tam giác màn hình.

### 2. Rendering ở đâu?

Renderer::submit và Renderer::flush; Chapter6_Rendering.cpp quét pixel rồi FrameBuffer::putPixel ghi ảnh.

### 3. RGB biểu diễn thế nào?

Types.h: Color có r,g,b uint8_t, mỗi kênh 0..255; tint giới hạn cường độ trước khi đổi về byte.

### 4. Một pixel dùng bao nhiêu bộ nhớ?

Color gồm ba byte; depth là double riêng, thường 8 byte. 800×450 cần khoảng 3.96 MB cho hai mảng, chưa tính vector và mesh.

### 5. Gốc màn hình ở đâu?

FrameBuffer dùng góc trên trái; chỉ số y*width+x. Renderer::screen đổi y thành height*0.53-y_chiếu.

### 6. Tọa độ thế giới có ý nghĩa gì?

Trong game x sang ngang, y hướng tiến vào không gian, z hướng lên; player giữ y=0.

### 7. Vì sao tách framebuffer khỏi OpenGL?

test_algorithms có thể kiểm thử ảnh và độ sâu mà không cần include GL hay tạo cửa sổ.

### 8. Điểm và vector khác nhau thế nào?

Cùng ba số nhưng điểm chịu tịnh tiến; Renderer biến đổi hướng bằng transform3D(vector,view)-transform3D(0,view) để bỏ tịnh tiến.

### 9. Vì sao dùng low-poly?

Mỗi tam giác chạy vòng lặp pixel CPU; tăng số mẫu tăng cả công việc tạo lưới, pháp tuyến và raster.

### 10. FrameBuffer chống ghi ngoài mảng thế nào?

putPixel kiểm tra contains; drawTriangleZBuffer còn chặn bounding box vào kích thước ảnh.

## Chương 2

### 11. OpenGL làm phần nào?

main.cpp display gọi glDrawPixels hiển thị ảnh RGB đã tính; glPixelZoom phóng ảnh, GLUT quản lý cửa sổ và sự kiện.

### 12. Hàm display được gọi khi nào?

glutDisplayFunc đăng ký display; glutPostRedisplay trong timer/keyboard yêu cầu vẽ khung tiếp theo.

### 13. Timer có chắc đúng 60 FPS không?

Không. glutTimerFunc(16,...) là yêu cầu tối thiểu theo event loop; fps đo thời gian thật, chi phí CPU có thể làm chậm.

### 14. Double buffering ở đâu?

GLUT_DOUBLE khi khởi tạo và glutSwapBuffers trong display, giúp tránh thấy ảnh đang được cập nhật.

### 15. Đã dùng GL_DEPTH_TEST chưa?

Không. Renderer gọi drawTriangleZBuffer với mảng image.depth do C++ quản lý.

### 16. Giữ phím xử lý thế nào?

keyboard ghi game.keys; keyboardUp xóa; Game::update đọc trạng thái để di chuyển theo dt.

### 17. Tại sao glPixelZoom có hệ số y âm?

Mảng ảnh có hàng đầu ở trên; raster OpenGL hướng y lên. Lật ảnh khi hiển thị để phù hợp framebuffer.

### 18. Cửa sổ thay đổi kích thước có đổi phép chiếu không?

reshape đổi viewport và windowWidth/Height; display phóng ảnh nội bộ. R mới đổi kích thước framebuffer và focal.

### 19. Font có phải GLUT hỗ trợ không?

Dự án dùng font bitmap 5×7 tự lưu trong UI.cpp drawText, không gọi glutBitmapCharacter; đây là phần hỗ trợ hiển thị theo ý tưởng bitmap của chương 3.

### 20. Cách thoát FreeGLUT?

Menu Exit gọi glutLeaveMainLoop; GLUT_ACTION_GLUTMAINLOOP_RETURNS cho phép main kết thúc bình thường.

## Chương 3

### 21. Bresenham ở đâu?

graphics/Chapter3_2D.cpp drawLineBresenham; mở CODE_MAP để xem dòng hiện tại. HUD và wireframe gọi lại đúng hàm này.

### 22. Biến p của đường thẳng là gì?

p=2dy-dx là tham số quyết định sau khi đưa đoạn về octant chuẩn; p>=0 tăng tọa độ phụ rồi cộng 2(dy-dx), còn lại cộng 2dy.

### 23. Đường dốc và âm xử lý thế nào?

Hoán đổi x,y khi |dy|>|dx|, đổi hai đầu để x tăng, dùng step=±1 cho y; bảo toàn tính gần đường lý tưởng.

### 24. Bresenham và Midpoint line khác gì?

Hàm Midpoint bắt đầu p=dy-dx/2=F(midpoint), Bresenham dùng 2p. Cùng quy tắc tie nên kết quả pixel bằng nhau trong tests.

### 25. Vì sao Circle Midpoint dùng 1.25-r?

Đúng giá trị F(1,r-1/2)=5/4-r trang 27; viết 5/4 kiểu int trong C++ sẽ mất 0.25.

### 26. Ellipse có mấy nhánh?

Hai nhánh độc lập: từ (0,b) và (a,0), kết thúc tại ngưỡng x0=a²/sqrt(a²+b²), y0=b²/sqrt(a²+b²), theo trang 43–44.

### 27. Mã Cohen–Sutherland là gì?

regionCode: 1 trái,2 phải,4 y nhỏ,8 y lớn; OR=0 nhận, AND!=0 loại; còn lại tìm giao một biên.

### 28. Chia nhị phân khác Cohen thế nào?

clipLineBinarySubdivision lấy trung điểm và loại đoạn con bằng mã vùng, dùng stack; giới hạn sai số 1e-6 pixel và 48 mức, không tính giao bằng hệ số góc.

### 29. Sutherland–Hodgman có xử lý đa giác lõm không?

Có thể xén đa giác đơn lõm qua cửa sổ lồi và tô theo even-odd; kết quả là danh sách biên, không phải hệ thống phân rã các thành phần rời tùy ý.

### 30. Scanline tránh đếm đỉnh đôi thế nào?

Dùng scan=y+0.5, cạnh nhận theo khoảng nửa mở; bỏ cạnh ngang. Sắp xếp hoành độ rồi tô theo cặp.

### 31. Boundary Fill dùng bộ nhớ nào?

vector<Point2D> làm stack tường minh; dừng khi ngoài ảnh, gặp màu biên hoặc màu tô. Không dùng ngăn xếp lời gọi đệ quy.

### 32. Biến đổi radar ở đâu?

UI.cpp drawHUD dùng combine2D(rotate2D(time),translate2D(radarX,radarY)), transform2D({43,0},matrix) tìm đầu kim.

## Chương 4

### 33. Vì sao ma trận 4×4?

Thêm thành phần thuần nhất 1 cho điểm để tịnh tiến và quay/tỷ lệ đều thành phép nhân; translate3D đặt độ dời ở hàng cuối.

### 34. Thứ tự nhân có quan trọng không?

Có. combine3D(S,T) cho P.S.T nghĩa là tỷ lệ trước tịnh tiến. Đảo thành T.S sẽ tỷ lệ luôn độ dời.

### 35. Quay 90 độ quanh Z cho kết quả gì?

transform3D({1,0,0},rotateZ(PI/2)) ra (0,1,0); đã có test.

### 36. Góc dùng độ hay radian?

Toàn bộ API dùng radian. PI/2=90 độ; sin/cos của C++ nhận radian.

### 37. Trục bất kỳ có dùng Rodrigues không?

Không. rotateAxis dịch về gốc, căn trục bằng X/Y, quay Z, hoàn tác; theo chuỗi trang 13–14.

### 38. Trục quay có hai điểm trùng nhau thì sao?

rotateAxis kiểm length<EPS và trả ma trận đơn vị, tránh atan2/chuẩn hóa trục không có hướng.

### 39. Camera theo slide ở đâu?

cameraMatrix cài trực tiếp các hệ số trang 45: x0=-x sinθ+y cosθ, y0=-x cosθ sinφ-y sinθ sinφ+z cosφ, z0=-x cosθ cosφ-y sinθ cosφ-z sinφ+R.

### 40. Vì sao vật xa nhỏ hơn?

projectPerspective tính x'=D*x/z. Tăng z gấp đôi với x không đổi làm x' giảm một nửa; test kiểm điều này.

### 41. Đối tượng sau mắt xử lý ở đâu?

clipNearPlane loại phần z<0.2 trước chiếu; projectPerspective cũng từ chối z<EPS.

### 42. Wireframe và mesh khác nhau ở đâu?

Cùng danh sách vertices/faces. Renderer::flush chế độ Wireframe vẽ ba cạnh tam giác bằng Bresenham; chế độ khác raster phần trong.

### 43. Pháp tuyến sau tỷ lệ không đều có đúng không?

Renderer tính lại pháp tuyến từ các đỉnh world đã biến đổi, tránh áp ma trận tỷ lệ trực tiếp lên normal; trường hợp phản xạ cần giữ hướng ngoài bằng dấu định thức.

## Chương 5

### 44. Casteljau ở đâu?

Chapter5_Curves.cpp bezierCasteljau dùng mảng points và vòng lặp số điểm giảm dần, không đệ quy.

### 45. t có miền nào?

Trong Lab t bị chặn [0,1], trong game age/8 cũng bị chặn. Ngoài miền đó đa thức vẫn tính được nhưng không còn đoạn Bézier cần dùng.

### 46. Bernstein tính tổ hợp thế nào?

bernsteinBasis nhân coefficient lần lượt với (degree-factor+1)/factor, tránh giai thừa nguyên tràn nhanh.

### 47. Hai cách Bézier khác nhau thế nào?

Casteljau O(n²) thao tác điểm, Bernstein ở đây cũng O(n²) do mỗi basis tính tổ hợp; cùng kết quả trong sai số 1e-6 ở 101 mẫu.

### 48. Đổi điểm kiểm soát thế nào?

Lab 3, Tab về Bézier; 5–8 chọn selectedPoint, WASD sửa x,z trong control; đường lấy mẫu vẽ lại ngay.

### 49. Mặt cầu dùng phương trình nào?

x=r cosu cosv, y=r sinu cosv, z=r sinv; u trong [0,2pi], v trong [-pi/2,pi/2].

### 50. Trụ và nón dùng cùng nguyên lý nào?

Mặt có quy tắc, được lấy mẫu dưới dạng tròn xoay; trụ có r không đổi, z=vh; nón có r=vR,z=vh.

### 51. Vì sao nối lưới thành hai tam giác?

connectGrid chia mỗi ô tham số thành (first,second,third) và (second,fourth,third), renderer chỉ cần hỗ trợ tam giác.

### 52. Tăng steps ảnh hưởng thế nào?

createEllipsoid có khoảng steps*(steps/2)*2 tam giác; tăng gấp đôi steps làm số tam giác xấp xỉ gấp bốn.

### 53. Mặt có quy tắc trong phi thuyền ở đâu?

createShip gọi createRuledSurface cho hai cánh; P(u,v) nội suy giữa hai đoạn biên.

### 54. Đường nối mặt cầu có bị nứt ánh sáng không?

Renderer ghép pháp tuyến của đỉnh trùng tại u=0/2pi và các cực; nếu không ghép sẽ có đường gãy cường độ giữa hai mép lưới.

## Chương 6

### 55. Back-face có thay Z-buffer không?

Không. isBackFace chỉ loại mặt quay lưng; các mặt quay ra trước vẫn có thể che nhau. Z-buffer so từng pixel.

### 56. Depth khởi tạo thế nào?

FrameBuffer::clear đặt vô cực; z dương tăng khi xa mắt; chỉ cập nhật khi z nhỏ hơn depth cũ.

### 57. Painter sắp theo gì?

RenderFace.depth là trung bình ba z camera; sortFacesByDepth sắp giảm dần và flush vẽ không kiểm depth.

### 58. Painter sai với mặt giao nhau thế nào?

Một mặt có thể gần hơn ở trái nhưng xa hơn ở phải; không có một thứ tự toàn mặt đúng. Test dựng hai tam giác có chênh lệch kết quả so với Z-buffer.

### 59. Vì sao cần 1/z?

Phép chia phối cảnh làm tọa độ màn hình phi tuyến theo z; drawTriangleZBuffer chuẩn hóa trọng số lambda_i/z_i, depth=1/sum(lambda_i/z_i).

### 60. Gouraud có phải gradient màu giả không?

Không. Renderer::submit tính normal đỉnh bằng tổng normal đơn vị mặt chung đỉnh; shadeLambert tính I tại đỉnh; raster nội suy I bằng trọng số phối cảnh.

### 61. Phong khác Gouraud ở đâu?

shadePhong nội suy normals, normalize rồi gọi shadeLambert từng pixel; shadeGouraud chỉ nội suy ba intensities đã tính.

### 62. Phong ở đây có phản xạ gương không?

Không. Tô bóng Phong là cách nội suy normal, độc lập với mô hình phản xạ gương Phong; dự án dùng phản xạ Lambert và ambient trang 25.

### 63. Vì sao chuẩn hóa normal?

Dot với lightDirection chuẩn hóa mới là cosθ; normal sau nội suy thường có độ dài khác 1, nếu bỏ chuẩn hóa sẽ làm sai độ sáng.

### 64. Tam giác suy biến xử lý thế nào?

Renderer bỏ mặt có normal độ dài gần 0; raster bỏ diện tích màn hình |area|<EPS, tránh chia cho 0.

### 65. Near clipping có phải xén Cohen không?

Không. clipNearPlane xén polygon camera theo z; Cohen xén đoạn đã chiếu theo cửa sổ 2D. Hai bước giải quyết hai miền khác nhau.

### 66. So ba kiểu bóng trên cùng vật thế nào?

Lab nhóm 4, giữ camera và L không đổi, nhấn H lần lượt. V giữ ở Z-buffer để loại khác biệt do khử khuất.

### 67. Đổi ánh sáng ảnh hưởng gì?

L quay hướng chiếu và đảo thành phần z. shadeLambert thay dot(N,L); Gouraud và Phong phản ứng theo normal đỉnh/pixel.

### 68. Tại sao dấu back-face vẫn đúng dù camera trái?

Renderer biến đổi normal thế giới bằng phần tuyến tính của camera thay vì tính cross trong hệ trái; view hướng từ mặt về mắt, dot>0 thấy.

### 69. Pixel bằng depth cũ xử lý sao?

Điều kiện depth>=image.depth loại pixel mới; mặt vẽ trước thắng khi bằng nhau. Các cạnh chung có cùng màu nên sai khác viền được hạn chế.

### 70. Kiểm thử nào không cần GPU?

Toàn bộ test_algorithms liên kết core; kiểm ảnh trong vector, collision và trạng thái game. FreeGLUT smoke là bước riêng.


