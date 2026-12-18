# Tâm ngắm và hiệu năng

aimPosition chiếu điểm (player.x,12,player.z), nằm trên đường đạn phía trước tàu.
Hàm dùng cùng camera, tiêu cự 520 và viewport với drawMesh; nhấn O vẫn đồng bộ.
Tâm không biểu thị tự động ngắm trúng mọi độ sâu: nó là giao điểm ngắm tại khoảng
cách y=12, còn đạn bay thẳng theo +y.

Scanline giữ công thức và quy tắc cạnh nửa mở, nhưng chỉ duyệt từ ymin đến ymax
của đa giác trong ảnh. Vector giao điểm cấp phát một lần mỗi polygon và dùng lại
cho các hàng. Nền tính RGB một lần mỗi hàng; mesh tàu và đá tĩnh chỉ tạo một lần.
Không thay thuật toán học bằng thư viện GPU hay cấu trúc phức tạp.

Đo trên máy hiện tại, MSVC Debug, 800x450, cùng cảnh tĩnh 12 đá, 5 frame làm nóng
rồi 120 frame CPU: trước 14.4686 s (8.29384 CPU FPS), sau 1.39394 s (86.0869 CPU FPS),
nhanh hơn khoảng 10.4 lần trong phép đo này. Không gồm OpenGL swap, timer hoặc
gameplay nên không dùng số này cam kết FPS cửa sổ. Target render_benchmark chứa
đúng cảnh và cách đo để chạy lại.

Timer gọi lại sau tối thiểu 8ms thay 16ms; không phải cam kết 120 FPS.
HUD FPS đo khoảng thời gian giữa các display thực, cập nhật mỗi nửa giây.
Debug vẫn hỗ trợ breakpoint; Release có thể nhanh hơn nhưng phép đo trên là Debug.

Đã build và CTest 1/1 đạt; kiểm thử bổ sung cho tâm đi ngang/dọc, tọa độ chiếu đúng,
trực giao, Scanline polygon một phần ngoài ảnh và hoàn toàn ngoài ảnh.
