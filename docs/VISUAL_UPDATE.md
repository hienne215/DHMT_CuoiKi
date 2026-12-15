# Phân biệt vật thể bằng hình dáng

Không có nhãn chữ mới trên vật thể. Đá dùng lưới ellipsoid lấy mẫu thưa, biến thiên bán kính và Lambert theo mặt để thấy cạnh sần. Vật phẩm dùng bát diện vàng với các hạt sáng xoay quanh. Địch dùng hull đa giác và hai cánh quặp đỏ, khác dáng tàu người chơi. Cổng là mặt tròn xoay có viền kép và tám đèn, giữa để trống. Động cơ tàu xanh có ngọn lửa chuyển động.

Các phần dựng mô hình sử dụng polygon mesh, mặt cầu/ellipsoid/tròn xoay, đối xứng và ma trận quay/tịnh tiến của chương 4–5. Khử khuất vẫn qua near clipping và Z-buffer CPU; tô bóng vẫn Lambert/Gouraud/Phong chương 6. Các ví dụ trong Algorithm Lab giữ nguyên vật liệu mặc định để so ba kiểu bóng cùng mô hình.

`Renderer::submit` thêm `emissive=false` và `faceted=false`. `faceted=true` chọn cường độ Lambert của mặt cho đá và vỏ tàu địch; `emissive=true` giữ RGB sáng của đèn/laser, không áp độ tối của mặt. Hai cờ mặc định false, không ảnh hưởng bài so sánh Gouraud/Phong.

`drawGlow` là phần trang trí bổ sung: chiếu tâm/radius lên ảnh, cộng RGB giảm dần ra biên và đối chiếu Z-buffer. Công thức giảm sáng không được gán cho slide; không thay bất kỳ thuật toán bắt buộc nào và không dùng shader, texture hoặc engine. `drawWorldEffects` gọi phần này sau flush, trước HUD.

Ảnh `screenshots/visual-review.png` là cảnh kiểm tra tĩnh đặt bốn loại vật thể cạnh nhau, được dựng bằng cùng renderer game; không phải ảnh một lượt chơi tự nhiên.
