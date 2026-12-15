# Tham chiếu tất cả hàm tự định nghĩa

## Các hàm hỗ trợ hình ảnh mới

- `Mesh createCrystal()`: không tham số; tạo sáu đỉnh và tám mặt bát diện; trả mesh khép kín màu được cấp khi submit. Biến `mesh` chứa đỉnh/mặt; không I/O. Ví dụ `crystal=createCrystal()` trong `Models::rebuild`.
- `Mesh createEnemyShip()`: không tham số; tạo hull và cánh đa giác, phản chiếu qua X; trả mesh tàu địch. Biến `wing` chứa cánh nguồn, đảo winding trước phản chiếu. Ví dụ `enemy=createEnemyShip()` trong `Models::rebuild`.
- `void drawGlow(Renderer& renderer, Point3D position, double radius, Color color, double strength)`: renderer là đích ảnh/depth; position và radius theo đơn vị thế giới, radius>0; color RGB, strength 0..1. Chiếu tâm và bán kính, chặn vùng ảnh, giảm sáng theo khoảng cách chuẩn hóa, cộng RGB khi không bị mặt trước che. `camera` là tâm camera-space; `pixels` bán kính pixel; `fade` hệ số suy giảm. Không trả về, ghi màu tại chỗ. Gọi trong `drawWorldEffects`, ví dụ `drawGlow(renderer,entity.position,1.1,{255,174,20},0.3)`.
- `void drawWorldEffects(Renderer& renderer,const Game& game)`: dùng các vị trí thực thể/đạn/người chơi từ game, ghi quầng sáng lên renderer sau flush. Vòng `beacon` tạo tám vị trí trên vòng cổng bằng cos/sin; `engine` chọn hai động cơ. Không trả về, không thay state. Gọi trong `drawFrame` trước `drawHUD`.
- Cú pháp hiện tại: `Renderer::submit(const Mesh& mesh, Matrix4 model, Color color, bool emissive=false, bool faceted=false)`. Hai cờ chọn RGB nguồn sáng hoặc Lambert theo mặt; các tham số cũ và pipeline giữ nguyên. Lab dùng mặc định false để tiếp tục so Lambert/Gouraud/Phong.

Phần trang trí RGB được ghi là bổ sung kỹ thuật trong VISUAL_UPDATE.md; không nhận là thuật toán trong slide. CODE_MAP.md chứa vị trí dòng của các hàm mới.

Cập nhật gameplay: `Entity.health` mặc định 1. `Game.wrecks` lưu `Wreck {kind, position, age, isBoss}`: loại mô hình, vị trí thế giới, thời gian rơi giây và cờ Boss. `Game::update` chuyển đối tượng bị hạ sang danh sách xác, giảm z với tốc độ `2+9*age`, xóa sau 1.2 giây; `drawWorld` quay xác và vẽ vệt lửa. `start` xóa cả danh sách xác. Chỉ hiện Victory khi Boss hết máu và xác đã rơi xong.

Đọc song song với mã nguồn; kiểu const/reference trong cú pháp thể hiện khả năng sửa dữ liệu. Các API vector đơn giản trong Types.h là phép toán thành phần. Mọi góc radian, thời gian giây; độ sâu camera tăng ra xa. Tệp này không mô tả hàm của FreeGLUT như mã sinh viên.

## AlgorithmLab::draw — game/AlgorithmLab.cpp:176

```cpp
void AlgorithmLab::draw(Renderer& renderer,const Models& models,double time);
```

- Mục đích: Dựng cảnh của nhóm Lab hiện tại và thông số.
- Vị trí: dòng 176–335.
- Tham số `Renderer& renderer`: Bộ dựng ảnh CPU đích và các chế độ.
- Tham số `const Models& models`: Các mesh tái sử dụng.
- Tham số `double time`: Thời gian hoạt họa, giây.
- Biến quan trọng: `model`, `previous`, `hasPrevious`, `sample`, `parameter`, `curve`, `point`, `index`, `current`, `surface`, `sphere`, `crossing`, `saved`; xem các phép gán và vòng lặp trong thân hàm.
- Trả về: Không trả giá trị.
- Tác động phụ: Có thể ghi framebuffer màu/độ sâu. Có thể sửa tham chiếu hoặc thành viên của đối tượng, xem các phép gán.
- Các bước: Dựng cảnh của nhóm Lab hiện tại và thông số.
- Điều kiện: Dữ liệu theo struct đã định nghĩa; gọi trong luồng chính, không dùng đa luồng.
- Nơi gọi: drawFrame (main.cpp); main (main.cpp).
- Ví dụ gọi thực tế: `if(game.state==State::Lab) lab.draw(renderer,models,animationTime);`

## drawLab2D — game/AlgorithmLab.cpp:76

```cpp
void drawLab2D(FrameBuffer& image,int example,double time);
```

- Mục đích: Gọi lại thuật toán 2D thật để vẽ ví dụ trên framebuffer.
- Vị trí: dòng 76–175.
- Tham số `FrameBuffer& image`: Framebuffer đích; tọa độ pixel, gốc trên trái; bị ghi màu/độ sâu.
- Tham số `int example`: Chỉ số ví dụ 0..6.
- Tham số `double time`: Thời gian hoạt họa, giây.
- Biến quan trọng: `cyan`, `scale`, `y`, `x`, `dy`, `dx`, `index`, `first`, `accepted`, `matrix`; xem các phép gán và vòng lặp trong thân hàm.
- Trả về: Không trả giá trị.
- Tác động phụ: Có thể ghi framebuffer màu/độ sâu. Có thể sửa tham chiếu hoặc thành viên của đối tượng, xem các phép gán.
- Các bước: Gọi lại thuật toán 2D thật để vẽ ví dụ trên framebuffer.
- Điều kiện: Dữ liệu theo struct đã định nghĩa; gọi trong luồng chính, không dùng đa luồng.
- Nơi gọi: AlgorithmLab::draw (game/AlgorithmLab.cpp).
- Ví dụ gọi thực tế: `if(group==1) drawLab2D(renderer.image,example,time);`

## AlgorithmLab::key — game/AlgorithmLab.cpp:4

```cpp
void AlgorithmLab::key(unsigned char key);
```

- Mục đích: Cập nhật tham số Lab, điểm kiểm soát và ví dụ theo phím.
- Vị trí: dòng 4–75.
- Tham số `unsigned char key`: Mã phím ASCII hoặc phím đặc biệt GLUT.
- Biến quan trọng: Không có biến cục bộ riêng; tính trực tiếp từ tham số; xem các phép gán và vòng lặp trong thân hàm.
- Trả về: Không trả giá trị.
- Tác động phụ: Thay đổi trạng thái game/Lab; các thao tác điểm cao có I/O tệp.
- Các bước: Cập nhật tham số Lab, điểm kiểm soát và ví dụ theo phím.
- Điều kiện: Dữ liệu theo struct đã định nghĩa; gọi trong luồng chính, không dùng đa luồng.
- Nơi gọi: keyboard (main.cpp).
- Ví dụ gọi thực tế: `if(game.state==State::Lab) lab.key(key);`

## segmentHitsSphere — game/Collision.cpp:7

```cpp
bool segmentHitsSphere(Point3D start,Point3D end,Point3D center,double radius);
```

- Mục đích: Chiếu tâm lên đoạn quét, chặn t, thử khoảng cách để tránh đạn đi xuyên.
- Vị trí: dòng 7–14.
- Tham số `Point3D start`: Điểm đầu đoạn quét va chạm.
- Tham số `Point3D end`: Điểm cuối đoạn quét va chạm.
- Tham số `Point3D center`: Tâm cầu va chạm.
- Tham số `double radius`: Bán kính không âm; pixel cho raster, đơn vị thế giới cho mặt/collision.
- Biến quan trọng: `direction`, `squared`, `t`; xem các phép gán và vòng lặp trong thân hàm.
- Trả về: bool: true khi điều kiện/kiểm tra thành công; false khi từ chối.
- Tác động phụ: Không sửa trạng thái toàn cục; một số hàm sửa tham chiếu được đánh dấu ở cú pháp.
- Các bước: Chiếu tâm lên đoạn quét, chặn t, thử khoảng cách để tránh đạn đi xuyên.
- Điều kiện: Dữ liệu theo struct đã định nghĩa; gọi trong luồng chính, không dùng đa luồng.
- Nơi gọi: Game::update (game/Game.cpp); testRendererAndGame (tests/test_algorithms.cpp).
- Ví dụ gọi thực tế: `if(segmentHitsSphere(shot.previous,shot.position,player,0.6)) {`

## spheresCollide — game/Collision.cpp:2

```cpp
bool spheresCollide(Point3D first,double radius1,Point3D second,double radius2);
```

- Mục đích: So bình phương khoảng cách tâm với bình phương tổng bán kính.
- Vị trí: dòng 2–6.
- Tham số `Point3D first`: Toán hạng/điểm đầu; với ma trận là biến đổi thực hiện trước.
- Tham số `double radius1`: Bán kính cầu thứ nhất, thế giới.
- Tham số `Point3D second`: Toán hạng/điểm thứ hai; với ma trận là biến đổi thực hiện sau.
- Tham số `double radius2`: Bán kính cầu thứ hai, thế giới.
- Biến quan trọng: `difference`; xem các phép gán và vòng lặp trong thân hàm.
- Trả về: bool: true khi điều kiện/kiểm tra thành công; false khi từ chối.
- Tác động phụ: Không sửa trạng thái toàn cục; một số hàm sửa tham chiếu được đánh dấu ở cú pháp.
- Các bước: So bình phương khoảng cách tâm với bình phương tổng bán kính.
- Điều kiện: Dữ liệu theo struct đã định nghĩa; gọi trong luồng chính, không dùng đa luồng.
- Nơi gọi: segmentHitsSphere (game/Collision.cpp); Game::update (game/Game.cpp); testRendererAndGame (tests/test_algorithms.cpp).
- Ví dụ gọi thực tế: `return spheresCollide(add(start,multiply(direction,t)),0,center,radius);`

## drawWorld — game/Game.cpp:297

```cpp
void drawWorld(Renderer& renderer,const Game& game,const Models& models);
```

- Mục đích: Gửi mesh của hành tinh, trạm, người chơi, thực thể, đạn, nổ và Boss.
- Vị trí: dòng 297–417.
- Tham số `Renderer& renderer`: Bộ dựng ảnh CPU đích và các chế độ.
- Tham số `const Game& game`: Trạng thái gameplay, chỉ đọc trong hàm vẽ.
- Tham số `const Models& models`: Các mesh tái sử dụng.
- Biến quan trọng: `ship`, `model`, `size`; xem các phép gán và vòng lặp trong thân hàm.
- Trả về: Không trả giá trị.
- Tác động phụ: Có thể sửa tham chiếu hoặc thành viên của đối tượng, xem các phép gán.
- Các bước: Gửi mesh của hành tinh, trạm, người chơi, thực thể, đạn, nổ và Boss.
- Điều kiện: Dữ liệu theo struct đã định nghĩa; gọi trong luồng chính, không dùng đa luồng.
- Nơi gọi: drawFrame (main.cpp).
- Ví dụ gọi thực tế: `} else { drawWorld(renderer,game,models); renderer.flush(); drawHUD(renderer,game,fps); }`

## Game::finish — game/Game.cpp:35

```cpp
void Game::finish(State result);
```

- Mục đích: Đổi trạng thái kết thúc, lưu điểm cao, xóa phím giữ.
- Vị trí: dòng 35–40.
- Tham số `State result`: Trạng thái kết thúc Victory/GameOver.
- Biến quan trọng: Không có biến cục bộ riêng; tính trực tiếp từ tham số; xem các phép gán và vòng lặp trong thân hàm.
- Trả về: Không trả giá trị.
- Tác động phụ: Thay đổi trạng thái game/Lab; các thao tác điểm cao có I/O tệp.
- Các bước: Đổi trạng thái kết thúc, lưu điểm cao, xóa phím giữ.
- Điều kiện: Dữ liệu theo struct đã định nghĩa; gọi trong luồng chính, không dùng đa luồng.
- Nơi gọi: Game::update (game/Game.cpp).
- Ví dụ gọi thực tế: `if(health<=0) finish(State::GameOver);`

## Game::loadScore — game/Game.cpp:3

```cpp
void Game::loadScore();
```

- Mục đích: Đọc highscore.txt trong thư mục làm việc; điểm không âm.
- Vị trí: dòng 3–8.
- Tham số: không; dùng các thành viên struct hoặc trạng thái callback được nêu trong thân hàm.
- Biến quan trọng: Không có biến cục bộ riêng; tính trực tiếp từ tham số; xem các phép gán và vòng lặp trong thân hàm.
- Trả về: Không trả giá trị.
- Tác động phụ: Thay đổi trạng thái game/Lab; các thao tác điểm cao có I/O tệp.
- Các bước: Đọc highscore.txt trong thư mục làm việc; điểm không âm.
- Điều kiện: Dữ liệu theo struct đã định nghĩa; gọi trong luồng chính, không dùng đa luồng.
- Nơi gọi: main (main.cpp).
- Ví dụ gọi thực tế: `models.rebuild(12); game.loadScore();`

## Game::saveScore — game/Game.cpp:9

```cpp
void Game::saveScore();
```

- Mục đích: Ghi highscore.txt khi điểm mới vượt kỷ lục.
- Vị trí: dòng 9–17.
- Tham số: không; dùng các thành viên struct hoặc trạng thái callback được nêu trong thân hàm.
- Biến quan trọng: Không có biến cục bộ riêng; tính trực tiếp từ tham số; xem các phép gán và vòng lặp trong thân hàm.
- Trả về: Không trả giá trị.
- Tác động phụ: Thay đổi trạng thái game/Lab; các thao tác điểm cao có I/O tệp.
- Các bước: Ghi highscore.txt khi điểm mới vượt kỷ lục.
- Điều kiện: Dữ liệu theo struct đã định nghĩa; gọi trong luồng chính, không dùng đa luồng.
- Nơi gọi: Game::finish (game/Game.cpp); keyboard (main.cpp).
- Ví dụ gọi thực tế: `void Game::finish(State result) { state=result; saveScore(); std::fill(keys,keys+256,false); }`

## Game::spawn — game/Game.cpp:41

```cpp
void Game::spawn(EntityKind kind);
```

- Mục đích: Sinh thực thể ngẫu nhiên và bốn điểm kiểm soát đường bay.
- Vị trí: dòng 41–61.
- Tham số `EntityKind kind`: Loại thực thể Asteroid/Enemy/Energy/Gate.
- Biến quan trọng: Không có biến cục bộ riêng; tính trực tiếp từ tham số; xem các phép gán và vòng lặp trong thân hàm.
- Trả về: Không trả giá trị.
- Tác động phụ: Thay đổi trạng thái game/Lab; các thao tác điểm cao có I/O tệp.
- Các bước: Sinh thực thể ngẫu nhiên và bốn điểm kiểm soát đường bay.
- Điều kiện: Dữ liệu theo struct đã định nghĩa; gọi trong luồng chính, không dùng đa luồng.
- Nơi gọi: Game::update (game/Game.cpp); main (main.cpp).
- Ví dụ gọi thực tế: `spawn(level==1?EntityKind::Asteroid:EntityKind::Enemy);`

## Game::start — game/Game.cpp:18

```cpp
void Game::start();
```

- Mục đích: Khởi tạo lại toàn bộ phiên chơi và random seed 2026.
- Vị trí: dòng 18–34.
- Tham số: không; dùng các thành viên struct hoặc trạng thái callback được nêu trong thân hàm.
- Biến quan trọng: Không có biến cục bộ riêng; tính trực tiếp từ tham số; xem các phép gán và vòng lặp trong thân hàm.
- Trả về: Không trả giá trị.
- Tác động phụ: Thay đổi trạng thái game/Lab; các thao tác điểm cao có I/O tệp.
- Các bước: Khởi tạo lại toàn bộ phiên chơi và random seed 2026.
- Điều kiện: Dữ liệu theo struct đã định nghĩa; gọi trong luồng chính, không dùng đa luồng.
- Nơi gọi: keyboard (main.cpp); main (main.cpp); testRendererAndGame (tests/test_algorithms.cpp).
- Ví dụ gọi thực tế: `if(game.menuChoice==0) game.start();`

## Game::update — game/Game.cpp:62

```cpp
void Game::update(double dt);
```

- Mục đích: Cập nhật game theo dt, di chuyển, bắn, va chạm, chuyển màn và điều kiện kết thúc.
- Vị trí: dòng 62–296.
- Tham số `double dt`: Thời gian bước cập nhật, giây, bị chặn [0,0.05].
- Biến quan trọng: `t`, `index`; xem các phép gán và vòng lặp trong thân hàm.
- Trả về: Không trả giá trị.
- Tác động phụ: Thay đổi trạng thái game/Lab; các thao tác điểm cao có I/O tệp.
- Các bước: Cập nhật game theo dt, di chuyển, bắn, va chạm, chuyển màn và điều kiện kết thúc.
- Điều kiện: Dữ liệu theo struct đã định nghĩa; gọi trong luồng chính, không dùng đa luồng.
- Nơi gọi: timer (main.cpp); testRendererAndGame (tests/test_algorithms.cpp).
- Ví dụ gọi thực tế: `animationTime+=std::min(dt,0.05); game.update(dt);`

## appendMesh — game/Models.cpp:2

```cpp
void appendMesh(Mesh& target,const Mesh& source,Matrix4 transform);
```

- Mục đích: Nối mesh nguồn vào đích sau biến đổi và cộng offset chỉ số.
- Vị trí: dòng 2–13.
- Tham số `Mesh& target`: Mesh đích bị nối thêm.
- Tham số `const Mesh& source`: Mesh nguồn.
- Tham số `Matrix4 transform`: Biến đổi affine cho các đỉnh nguồn.
- Biến quan trọng: `offset`; xem các phép gán và vòng lặp trong thân hàm.
- Trả về: Không trả giá trị.
- Tác động phụ: Có thể sửa tham chiếu hoặc thành viên của đối tượng, xem các phép gán.
- Các bước: Nối mesh nguồn vào đích sau biến đổi và cộng offset chỉ số.
- Điều kiện: Dữ liệu theo struct đã định nghĩa; gọi trong luồng chính, không dùng đa luồng.
- Nơi gọi: createShip (game/Models.cpp).
- Ví dụ gọi thực tế: `appendMesh(mesh,createEllipsoid(0.32,1.1,0.24,steps),identity3D());`

## createShip — game/Models.cpp:14

```cpp
Mesh createShip(int steps);
```

- Mục đích: Ghép thân đa giác mũi nhọn, buồng lái ellipsoid, hai cánh có quy tắc và hai động cơ trụ.
- Vị trí: dòng 14–40.
- Tham số `int steps`: Số mẫu; hàm dựng mặt chặn vào miền an toàn.
- Biến quan trọng: `mesh`, `engine`; xem các phép gán và vòng lặp trong thân hàm.
- Trả về: Mesh chứa vertices và faces, trả bằng giá trị.
- Tác động phụ: Không sửa trạng thái toàn cục; một số hàm sửa tham chiếu được đánh dấu ở cú pháp.
- Các bước: Ghép thân ellipsoid, buồng lái, hai cánh có quy tắc và hai động cơ trụ.
- Điều kiện: Dữ liệu theo struct đã định nghĩa; gọi trong luồng chính, không dùng đa luồng.
- Nơi gọi: Models::rebuild (game/Models.cpp).
- Ví dụ gọi thực tế: `steps=std::clamp(detail,6,24); ship=createShip(steps);`

## drawBoss — game/Models.cpp:101

```cpp
void drawBoss(Renderer& renderer,const Models& models,Point3D position,double time);
```

- Mục đích: Gửi lõi và bốn bộ phận quay độc lập vào renderer.
- Vị trí: dòng 101–116.
- Tham số `Renderer& renderer`: Bộ dựng ảnh CPU đích và các chế độ.
- Tham số `const Models& models`: Các mesh tái sử dụng.
- Tham số `Point3D position`: Vị trí thế giới.
- Tham số `double time`: Thời gian hoạt họa, giây.
- Biến quan trọng: `base`, `index`, `angle`, `part`; xem các phép gán và vòng lặp trong thân hàm.
- Trả về: Không trả giá trị.
- Tác động phụ: Có thể sửa tham chiếu hoặc thành viên của đối tượng, xem các phép gán.
- Các bước: Gửi lõi và bốn bộ phận quay độc lập vào renderer.
- Điều kiện: Dữ liệu theo struct đã định nghĩa; gọi trong luồng chính, không dùng đa luồng.
- Nơi gọi: drawWorld (game/Game.cpp).
- Ví dụ gọi thực tế: `if(game.level==3) drawBoss(renderer,models,game.boss,game.time);`

## Models::rebuild — game/Models.cpp:76

```cpp
void Models::rebuild(int detail);
```

- Mục đích: Tạo lại các mesh cache khi độ chi tiết thay đổi.
- Vị trí: dòng 76–100.
- Tham số `int detail`: Số mẫu lưới, chặn 6..24.
- Biến quan trọng: `factor`, `index`, `angle`; xem các phép gán và vòng lặp trong thân hàm.
- Trả về: Không trả giá trị.
- Tác động phụ: Có thể sửa tham chiếu hoặc thành viên của đối tượng, xem các phép gán.
- Các bước: Tạo lại các mesh cache khi độ chi tiết thay đổi.
- Điều kiện: Dữ liệu theo struct đã định nghĩa; gọi trong luồng chính, không dùng đa luồng.
- Nơi gọi: keyboard (main.cpp); main (main.cpp).
- Ví dụ gọi thực tế: `if(key=='+'||key=='-') models.rebuild(std::clamp(models.steps+(key=='+'?2:-2),6,24));`

## drawHUD — game/UI.cpp:111

```cpp
void drawHUD(Renderer& renderer,const Game& game,double fps);
```

- Mục đích: Vẽ thông số chơi, radar, tâm ngắm và bảng trạng thái.
- Vị trí: dòng 111–182.
- Tham số `Renderer& renderer`: Bộ dựng ảnh CPU đích và các chế độ.
- Tham số `const Game& game`: Trạng thái gameplay, chỉ đọc trong hàm vẽ.
- Tham số `double fps`: Số khung/giây đo thực tế.
- Biến quan trọng: `cyan`, `centerX`, `radarX`, `matrix`, `sweep`, `point`, `start`; xem các phép gán và vòng lặp trong thân hàm.
- Trả về: Không trả giá trị.
- Tác động phụ: Có thể ghi framebuffer màu/độ sâu. Có thể sửa tham chiếu hoặc thành viên của đối tượng, xem các phép gán.
- Các bước: Vẽ thông số chơi, radar, tâm ngắm và bảng trạng thái.
- Điều kiện: Dữ liệu theo struct đã định nghĩa; gọi trong luồng chính, không dùng đa luồng.
- Nơi gọi: drawFrame (main.cpp).
- Ví dụ gọi thực tế: `} else { drawWorld(renderer,game,models); renderer.flush(); drawHUD(renderer,game,fps); }`

## drawMenu — game/UI.cpp:183

```cpp
void drawMenu(Renderer& renderer,const Game& game);
```

- Mục đích: Vẽ năm mục menu, controls hoặc high score tùy state.
- Vị trí: dòng 183–225.
- Tham số `Renderer& renderer`: Bộ dựng ảnh CPU đích và các chế độ.
- Tham số `const Game& game`: Trạng thái gameplay, chỉ đọc trong hàm vẽ.
- Biến quan trọng: `cyan`, `index`; xem các phép gán và vòng lặp trong thân hàm.
- Trả về: Không trả giá trị.
- Tác động phụ: Có thể ghi framebuffer màu/độ sâu. Có thể sửa tham chiếu hoặc thành viên của đối tượng, xem các phép gán.
- Các bước: Vẽ năm mục menu, controls hoặc high score tùy state.
- Điều kiện: Dữ liệu theo struct đã định nghĩa; gọi trong luồng chính, không dùng đa luồng.
- Nơi gọi: drawFrame (main.cpp).
- Ví dụ gọi thực tế: `renderer.flush(); drawMenu(renderer,game);`

## drawPanel — game/UI.cpp:73

```cpp
void drawPanel(FrameBuffer& image,int x,int y,int width,int height,Color color);
```

- Mục đích: Tô panel scanline rồi vẽ cạnh Bresenham.
- Vị trí: dòng 73–85.
- Tham số `FrameBuffer& image`: Framebuffer đích; tọa độ pixel, gốc trên trái; bị ghi màu/độ sâu.
- Tham số `int x`: Hoành độ pixel hoặc điểm xét, theo không gian hàm gọi.
- Tham số `int y`: Tung độ pixel hoặc điểm xét, theo không gian hàm gọi.
- Tham số `int width`: Chiều rộng ảnh/panel, pixel dương.
- Tham số `int height`: Chiều cao trụ/nón hoặc ảnh/panel, theo ngữ cảnh.
- Tham số `Color color`: Màu RGB 0..255 mỗi kênh.
- Biến quan trọng: Không có biến cục bộ riêng; tính trực tiếp từ tham số; xem các phép gán và vòng lặp trong thân hàm.
- Trả về: Không trả giá trị.
- Tác động phụ: Có thể sửa tham chiếu hoặc thành viên của đối tượng, xem các phép gán.
- Các bước: Tô panel scanline rồi vẽ cạnh Bresenham.
- Điều kiện: Dữ liệu theo struct đã định nghĩa; gọi trong luồng chính, không dùng đa luồng.
- Nơi gọi: AlgorithmLab::draw (game/AlgorithmLab.cpp); drawLab2D (game/AlgorithmLab.cpp); drawHUD (game/UI.cpp); drawMenu (game/UI.cpp).
- Ví dụ gọi thực tế: `drawPanel(image,12,12,image.width-24,74,{6,17,33});`

## drawStars — game/UI.cpp:86

```cpp
void drawStars(FrameBuffer& image,double time);
```

- Mục đích: Vẽ nền sao từ các chỉ số xác định và thời gian.
- Vị trí: dòng 86–100.
- Tham số `FrameBuffer& image`: Framebuffer đích; tọa độ pixel, gốc trên trái; bị ghi màu/độ sâu.
- Tham số `double time`: Thời gian hoạt họa, giây.
- Biến quan trọng: `index`, `x`, `y`, `brightness`; xem các phép gán và vòng lặp trong thân hàm.
- Trả về: Không trả giá trị.
- Tác động phụ: Có thể ghi framebuffer màu/độ sâu. Có thể sửa tham chiếu hoặc thành viên của đối tượng, xem các phép gán.
- Các bước: Vẽ nền sao từ các chỉ số xác định và thời gian.
- Điều kiện: Dữ liệu theo struct đã định nghĩa; gọi trong luồng chính, không dùng đa luồng.
- Nơi gọi: AlgorithmLab::draw (game/AlgorithmLab.cpp); drawFrame (main.cpp).
- Ví dụ gọi thực tế: `renderer.begin(); drawStars(renderer.image,time);`

## drawText — game/UI.cpp:3

```cpp
void drawText(FrameBuffer& image,int x,int y,const std::string& text,Color color,int scale);
```

- Mục đích: Vẽ chuỗi ASCII bằng bảng bitmap 5×7 lên framebuffer.
- Vị trí: dòng 3–72.
- Tham số `FrameBuffer& image`: Framebuffer đích; tọa độ pixel, gốc trên trái; bị ghi màu/độ sâu.
- Tham số `int x`: Hoành độ pixel hoặc điểm xét, theo không gian hàm gọi.
- Tham số `int y`: Tung độ pixel hoặc điểm xét, theo không gian hàm gọi.
- Tham số `const std::string& text`: Chuỗi ký tự ASCII; font 5×7, tự chuyển chữ hoa.
- Tham số `Color color`: Màu RGB 0..255 mỗi kênh.
- Tham số `int scale`: Hệ số phóng bitmap nguyên dương.
- Biến quan trọng: `origin`, `index`, `column`, `row`, `on`, `dy`, `dx`; xem các phép gán và vòng lặp trong thân hàm.
- Trả về: Không trả giá trị.
- Tác động phụ: Có thể ghi framebuffer màu/độ sâu. Có thể sửa tham chiếu hoặc thành viên của đối tượng, xem các phép gán.
- Các bước: Vẽ chuỗi ASCII bằng bảng bitmap 5×7 lên framebuffer.
- Điều kiện: Dữ liệu theo struct đã định nghĩa; gọi trong luồng chính, không dùng đa luồng.
- Nơi gọi: AlgorithmLab::draw (game/AlgorithmLab.cpp); drawLab2D (game/AlgorithmLab.cpp); drawHUD (game/UI.cpp); drawMenu (game/UI.cpp).
- Ví dụ gọi thực tế: `drawText(renderer.image,int(point.x)+8,int(point.y),"P"+std::to_string(index),{255,193,103});`

## modeName — game/UI.cpp:101

```cpp
std::string modeName(const Renderer& renderer);
```

- Mục đích: Trả tên chế độ khử khuất và tô bóng.
- Vị trí: dòng 101–110.
- Tham số `const Renderer& renderer`: Bộ dựng ảnh CPU đích và các chế độ.
- Biến quan trọng: Không có biến cục bộ riêng; tính trực tiếp từ tham số; xem các phép gán và vòng lặp trong thân hàm.
- Trả về: std::string là kết quả biểu thức hoặc dữ liệu dựng.
- Tác động phụ: Không sửa trạng thái toàn cục; một số hàm sửa tham chiếu được đánh dấu ở cú pháp.
- Các bước: Trả tên chế độ khử khuất và tô bóng.
- Điều kiện: Dữ liệu theo struct đã định nghĩa; gọi trong luồng chính, không dùng đa luồng.
- Nơi gọi: AlgorithmLab::draw (game/AlgorithmLab.cpp); drawHUD (game/UI.cpp).
- Ví dụ gọi thực tế: `drawText(image,24,66,modeName(renderer)+(renderer.backface?"  CULL ON":"  CULL OFF")+(renderer.perspective?"  PERSPECTIVE":"  ORTHOGRAPHIC"),{145,164,204});`

## boundaryFill — graphics/Chapter3_2D.cpp:634

```cpp
void boundaryFill(FrameBuffer& image,int x,int y,Color fill,Color boundary);
```

- Mục đích: Loang bốn láng giềng bằng stack.
- Vị trí: dòng 634–658.
- Tham số `FrameBuffer& image`: Framebuffer đích; tọa độ pixel, gốc trên trái; bị ghi màu/độ sâu.
- Tham số `int x`: Hoành độ pixel hoặc điểm xét, theo không gian hàm gọi.
- Tham số `int y`: Tung độ pixel hoặc điểm xét, theo không gian hàm gọi.
- Tham số `Color fill`: Màu tô RGB.
- Tham số `Color boundary`: Màu biên RGB, khác màu tô.
- Biến quan trọng: `point`, `old`; pixel!=boundary && pixel!=fill.
- Trả về: Không trả giá trị.
- Tác động phụ: Có thể ghi framebuffer màu/độ sâu. Có thể sửa tham chiếu hoặc thành viên của đối tượng, xem các phép gán.
- Các bước: Đẩy seed; pop; tô nếu hợp lệ; đẩy 4 láng giềng.
- Điều kiện: Vùng cần biên kín; vector thay ngăn xếp lời gọi; bộ nhớ O(số pixel).
- Nơi gọi: drawLab2D (game/AlgorithmLab.cpp); test2D (tests/test_algorithms.cpp).
- Ví dụ gọi thực tế: `drawCircleMidpoint(image,390,245,75,pink); boundaryFill(image,390,245,{100,44,140},pink);`

## clipLineBinarySubdivision — graphics/Chapter3_2D.cpp:448

```cpp
bool clipLineBinarySubdivision(Point2D& first,Point2D& second,Rect window);
```

- Mục đích: Xén đoạn bằng trung điểm và mã vùng.
- Vị trí: dòng 448–503.
- Tham số `Point2D& first`: Toán hạng/điểm đầu; với ma trận là biến đổi thực hiện trước.
- Tham số `Point2D& second`: Toán hạng/điểm thứ hai; với ma trận là biến đổi thực hiện sau.
- Tham số `Rect window`: Cửa sổ xmin<=xmax, ymin<=ymax; biên bao gồm.
- Biến quan trọng: `level`, `code1`, `midpoint`; M=(A+B)/2.
- Trả về: bool: true khi điều kiện/kiểm tra thành công; false khi từ chối.
- Tác động phụ: Không sửa trạng thái toàn cục; một số hàm sửa tham chiếu được đánh dấu ở cú pháp.
- Các bước: Lấy đoạn từ stack; nhận/loại; chia đôi đoạn còn nghi vấn.
- Điều kiện: Độ chính xác 1e-6 pixel thay ngưỡng 2 pixel của slide, tối đa 48 mức.
- Nơi gọi: drawLab2D (game/AlgorithmLab.cpp); test2D (tests/test_algorithms.cpp).
- Ví dụ gọi thực tế: `bool accepted=index%2?clipLineCohenSutherland(first,second,window):clipLineBinarySubdivision(first,second,window);`

## clipLineCohenSutherland — graphics/Chapter3_2D.cpp:382

```cpp
bool clipLineCohenSutherland(Point2D& first,Point2D& second,Rect window);
```

- Mục đích: Xén đoạn chính xác với hình chữ nhật.
- Vị trí: dòng 382–428.
- Tham số `Point2D& first`: Toán hạng/điểm đầu; với ma trận là biến đổi thực hiện trước.
- Tham số `Point2D& second`: Toán hạng/điểm thứ hai; với ma trận là biến đổi thực hiện sau.
- Tham số `Rect window`: Cửa sổ xmin<=xmax, ymin<=ymax; biên bao gồm.
- Biến quan trọng: `iteration`, `code1`, `code`, `point`, `dx`; OR=0 nhận; AND!=0 loại; giao qua phương trình tham số.
- Trả về: bool: true khi điều kiện/kiểm tra thành công; false khi từ chối.
- Tác động phụ: Không sửa trạng thái toàn cục; một số hàm sửa tham chiếu được đánh dấu ở cú pháp.
- Các bước: Tính mã; nhận/loại; thay đầu ngoài bằng giao biên.
- Điều kiện: Giữ thứ tự đầu mút; chia 0 không xảy ra ở biên không thể bị cắt; tối đa 16 bước.
- Nơi gọi: drawLab2D (game/AlgorithmLab.cpp); drawHUD (game/UI.cpp); Renderer::flush (graphics/Renderer.cpp); Renderer::submit (graphics/Renderer.cpp); test2D (tests/test_algorithms.cpp).
- Ví dụ gọi thực tế: `bool accepted=index%2?clipLineCohenSutherland(first,second,window):clipLineBinarySubdivision(first,second,window);`

## clipPolygonSutherlandHodgman — graphics/Chapter3_2D.cpp:522

```cpp
std::vector<Point2D> clipPolygonSutherlandHodgman(std::vector<Point2D> polygon,Rect window);
```

- Mục đích: Xén đa giác bằng bốn nửa mặt phẳng.
- Vị trí: dòng 522–558.
- Tham số `std::vector<Point2D> polygon`: Danh sách đỉnh biên có thứ tự; đơn giản, không tự cắt.
- Tham số `Rect window`: Cửa sổ xmin<=xmax, ymin<=ymax; biên bao gồm.
- Biến quan trọng: `edge`, `mask`, `previous`, `inside`, `wasInside`, `boundary`, `start`, `end`, `t`; P=A+t(B-A) tại biên.
- Trả về: Điểm/vector ba hoặc hai thành phần đã tính.
- Tác động phụ: Không sửa trạng thái toàn cục; một số hàm sửa tham chiếu được đánh dấu ở cú pháp.
- Các bước: Duyệt trái/phải/ymin/ymax; sinh giao khi đổi trong/ngoài; giữ đỉnh trong.
- Điều kiện: Cửa sổ lồi; đa giác đơn; không cung cấp phân rã nhiều thành phần rời.
- Nơi gọi: drawLab2D (game/AlgorithmLab.cpp); test2D (tests/test_algorithms.cpp).
- Ví dụ gọi thực tế: `fillPolygonScanline(image,clipPolygonSutherlandHodgman(polygon,window),{20,100,132});`

## combine2D — graphics/Chapter3_2D.cpp:703

```cpp
Matrix3 combine2D(Matrix3 first,Matrix3 second);
```

- Mục đích: Kết hợp hai ma trận vector hàng.
- Vị trí: dòng 703–717.
- Tham số `Matrix3 first`: Toán hạng/điểm đầu; với ma trận là biến đổi thực hiện trước.
- Tham số `Matrix3 second`: Toán hạng/điểm thứ hai; với ma trận là biến đổi thực hiện sau.
- Biến quan trọng: `result`, `row`, `column`, `index`; Cij=Σ Aik Bkj.
- Trả về: Ma trận affine tương ứng với công thức.
- Tác động phụ: Không sửa trạng thái toàn cục; một số hàm sửa tham chiếu được đánh dấu ở cú pháp.
- Các bước: Ba vòng lặp hàng/cột/chỉ số chung.
- Điều kiện: first thực hiện trước second.
- Nơi gọi: drawLab2D (game/AlgorithmLab.cpp); drawHUD (game/UI.cpp); test2D (tests/test_algorithms.cpp).
- Ví dụ gọi thực tế: `Matrix3 matrix=combine2D(scale2D(1.4,0.8),rotate2D(time*0.4)); matrix=combine2D(matrix,translate2D(image.width/2,image.height/2+30));`

## drawCircleBresenham — graphics/Chapter3_2D.cpp:189

```cpp
void drawCircleBresenham(FrameBuffer& image,int xc,int yc,int radius,Color color);
```

- Mục đích: Raster đường tròn bằng sai số nguyên.
- Vị trí: dòng 189–210.
- Tham số `FrameBuffer& image`: Framebuffer đích; tọa độ pixel, gốc trên trái; bị ghi màu/độ sâu.
- Tham số `int xc`: Hoành độ tâm, pixel.
- Tham số `int yc`: Tung độ tâm, pixel.
- Tham số `int radius`: Bán kính không âm; pixel cho raster, đơn vị thế giới cho mặt/collision.
- Tham số `Color color`: Màu RGB 0..255 mỗi kênh.
- Biến quan trọng: `x`; p=3-2r; Δp=4x+6 hoặc 4(x-y)+10.
- Trả về: Không trả giá trị.
- Tác động phụ: Có thể sửa tham chiếu hoặc thành viên của đối tượng, xem các phép gán.
- Các bước: Bắt đầu (0,r); vẽ 8 điểm; cập nhật tới x>y.
- Điều kiện: r<0 bỏ qua; r=0 vẽ tâm.
- Nơi gọi: drawLab2D (game/AlgorithmLab.cpp); drawHUD (game/UI.cpp); test2D (tests/test_algorithms.cpp).
- Ví dụ gọi thực tế: `if(example==1) { drawCircleBresenham(pixels,27,29,22,cyan); drawCircleMidpoint(pixels,82,29,22,pink); }`

## drawCircleMidpoint — graphics/Chapter3_2D.cpp:232

```cpp
void drawCircleMidpoint(FrameBuffer& image,int xc,int yc,int radius,Color color);
```

- Mục đích: Raster đường tròn qua trung điểm.
- Vị trí: dòng 232–254.
- Tham số `FrameBuffer& image`: Framebuffer đích; tọa độ pixel, gốc trên trái; bị ghi màu/độ sâu.
- Tham số `int xc`: Hoành độ tâm, pixel.
- Tham số `int yc`: Tung độ tâm, pixel.
- Tham số `int radius`: Bán kính không âm; pixel cho raster, đơn vị thế giới cho mặt/collision.
- Tham số `Color color`: Màu RGB 0..255 mỗi kênh.
- Biến quan trọng: `x`, `p`; p=1.25-r; Δp=2x+3 hoặc 2(x-y)+5.
- Trả về: Không trả giá trị.
- Tác động phụ: Có thể sửa tham chiếu hoặc thành viên của đối tượng, xem các phép gán.
- Các bước: Bắt đầu (0,r); đối xứng; chọn y hoặc y-1.
- Điều kiện: Dùng double tránh lỗi 5/4 chia nguyên.
- Nơi gọi: AlgorithmLab::draw (game/AlgorithmLab.cpp); drawLab2D (game/AlgorithmLab.cpp); drawHUD (game/UI.cpp); test2D (tests/test_algorithms.cpp).
- Ví dụ gọi thực tế: `drawCircleMidpoint(renderer.image,int(point.x),int(point.y),index==selectedPoint?6:4,{255,171,83});`

## drawEllipseMidpoint — graphics/Chapter3_2D.cpp:277

```cpp
void drawEllipseMidpoint(FrameBuffer& image,int xc,int yc,int a,int b,Color color);
```

- Mục đích: Raster ellipse hai nhánh độc lập.
- Vị trí: dòng 277–323.
- Tham số `FrameBuffer& image`: Framebuffer đích; tọa độ pixel, gốc trên trái; bị ghi màu/độ sâu.
- Tham số `int xc`: Hoành độ tâm, pixel.
- Tham số `int yc`: Tung độ tâm, pixel.
- Tham số `int a`: Bán trục X; pixel ở ellipse, đơn vị thế giới ở ellipsoid.
- Tham số `int b`: Bán trục Y; pixel ở ellipse, đơn vị thế giới ở ellipsoid.
- Tham số `Color color`: Màu RGB 0..255 mỗi kênh.
- Biến quan trọng: `a2`, `x0`, `x`, `p`; F=b²x²+a²y²-a²b²; p1=b²-a²b+a²/4.
- Trả về: Không trả giá trị.
- Tác động phụ: Có thể sửa tham chiếu hoặc thành viên của đối tượng, xem các phép gán.
- Các bước: Từ (0,b) đến x0; từ (a,0) đến y0; đối xứng 4 điểm.
- Điều kiện: a hoặc b bằng 0 chuyển thành đoạn; âm bỏ qua.
- Nơi gọi: drawLab2D (game/AlgorithmLab.cpp); drawHUD (game/UI.cpp); test2D (tests/test_algorithms.cpp).
- Ví dụ gọi thực tế: `if(example==2) { drawEllipseMidpoint(pixels,28,29,24,14,cyan); drawEllipseMidpoint(pixels,82,29,12,23,pink); }`

## drawLineBresenham — graphics/Chapter3_2D.cpp:25

```cpp
void drawLineBresenham(FrameBuffer& image,int x1,int y1,int x2,int y2,Color color);
```

- Mục đích: Vẽ đoạn thẳng trên lưới nguyên.
- Vị trí: dòng 25–67.
- Tham số `FrameBuffer& image`: Framebuffer đích; tọa độ pixel, gốc trên trái; bị ghi màu/độ sâu.
- Tham số `int x1`: Hoành độ đầu đoạn, pixel nguyên.
- Tham số `int y1`: Tung độ đầu đoạn, pixel nguyên.
- Tham số `int x2`: Hoành độ cuối đoạn, pixel nguyên.
- Tham số `int y2`: Tung độ cuối đoạn, pixel nguyên.
- Tham số `Color color`: Màu RGB 0..255 mỗi kênh.
- Biến quan trọng: `steep`, `dx`, `p`, `x`; p=2dy-dx; Δp=2dy hoặc 2(dy-dx).
- Trả về: Không trả giá trị.
- Tác động phụ: Có thể ghi framebuffer màu/độ sâu. Có thể sửa tham chiếu hoặc thành viên của đối tượng, xem các phép gán.
- Các bước: Đổi octant; khởi tạo p; chọn pixel và cập nhật p.
- Điều kiện: Hoán đổi trục cho dốc đứng; step=-1 cho dốc âm; điểm trùng vẽ một pixel.
- Nơi gọi: AlgorithmLab::draw (game/AlgorithmLab.cpp); drawLab2D (game/AlgorithmLab.cpp); drawHUD (game/UI.cpp); drawPanel (game/UI.cpp); drawEllipseMidpoint (graphics/Chapter3_2D.cpp); Renderer::flush (graphics/Renderer.cpp); test2D (tests/test_algorithms.cpp).
- Ví dụ gọi thực tế: `if(hasPrevious) drawLineBresenham(renderer.image,int(previous.x),int(previous.y),int(point.x),int(point.y),{62,232,255});`

## drawLineMidpoint — graphics/Chapter3_2D.cpp:90

```cpp
void drawLineMidpoint(FrameBuffer& image,int x1,int y1,int x2,int y2,Color color);
```

- Mục đích: Chọn pixel bằng dấu hàm ẩn tại trung điểm.
- Vị trí: dòng 90–133.
- Tham số `FrameBuffer& image`: Framebuffer đích; tọa độ pixel, gốc trên trái; bị ghi màu/độ sâu.
- Tham số `int x1`: Hoành độ đầu đoạn, pixel nguyên.
- Tham số `int y1`: Tung độ đầu đoạn, pixel nguyên.
- Tham số `int x2`: Hoành độ cuối đoạn, pixel nguyên.
- Tham số `int y2`: Tung độ cuối đoạn, pixel nguyên.
- Tham số `Color color`: Màu RGB 0..255 mỗi kênh.
- Biến quan trọng: `steep`, `dx`, `p`, `y`, `x`; p=F(x+1,y+1/2)=dy-dx/2.
- Trả về: Không trả giá trị.
- Tác động phụ: Có thể ghi framebuffer màu/độ sâu. Có thể sửa tham chiếu hoặc thành viên của đối tượng, xem các phép gán.
- Các bước: Đổi octant; tính p; tăng y khi p>=0.
- Điều kiện: Nhân p với 2 thu đúng biến quyết định trong slide.
- Nơi gọi: drawLab2D (game/AlgorithmLab.cpp); drawHUD (game/UI.cpp); test2D (tests/test_algorithms.cpp).
- Ví dụ gọi thực tế: `if(example==0) { drawLineBresenham(pixels,5,45,50,8,cyan); drawLineMidpoint(pixels,60,45,105,8,pink); }`

## fillPolygonScanline — graphics/Chapter3_2D.cpp:578

```cpp
void fillPolygonScanline(FrameBuffer& image,const std::vector<Point2D>& polygon,Color color);
```

- Mục đích: Tô đa giác theo quy tắc chẵn lẻ.
- Vị trí: dòng 578–612.
- Tham số `FrameBuffer& image`: Framebuffer đích; tọa độ pixel, gốc trên trái; bị ghi màu/độ sâu.
- Tham số `const std::vector<Point2D>& polygon`: Danh sách đỉnh biên có thứ tự; đơn giản, không tự cắt.
- Tham số `Color color`: Màu RGB 0..255 mỗi kênh.
- Biến quan trọng: `y`, `scan`, `previous`, `x`; x=xa+(y-ya)(xb-xa)/(yb-ya).
- Trả về: Không trả giá trị.
- Tác động phụ: Có thể ghi framebuffer màu/độ sâu. Có thể sửa tham chiếu hoặc thành viên của đối tượng, xem các phép gán.
- Các bước: Lấy scan=y+0.5; tìm giao cạnh nửa mở; sắp xếp; tô từng cặp.
- Điều kiện: Hỗ trợ đa giác đơn lõm; bỏ cạnh ngang; chặn pixel ngoài ảnh.
- Nơi gọi: drawLab2D (game/AlgorithmLab.cpp); drawHUD (game/UI.cpp); drawPanel (game/UI.cpp); test2D (tests/test_algorithms.cpp).
- Ví dụ gọi thực tế: `fillPolygonScanline(image,clipPolygonSutherlandHodgman(polygon,window),{20,100,132});`

## identity2D — graphics/Chapter3_2D.cpp:676

```cpp
Matrix3 identity2D();
```

- Mục đích: Tạo ma trận đơn vị 3×3.
- Vị trí: dòng 676–684.
- Tham số: không; dùng các thành viên struct hoặc trạng thái callback được nêu trong thân hàm.
- Biến quan trọng: `matrix`, `index`; Iii=1.
- Trả về: Ma trận affine tương ứng với công thức.
- Tác động phụ: Không sửa trạng thái toàn cục; một số hàm sửa tham chiếu được đánh dấu ở cú pháp.
- Các bước: Khởi tạo 0; đặt đường chéo 1.
- Điều kiện: Không làm thay đổi điểm.
- Nơi gọi: rotate2D (graphics/Chapter3_2D.cpp); scale2D (graphics/Chapter3_2D.cpp); translate2D (graphics/Chapter3_2D.cpp).
- Ví dụ gọi thực tế: `Matrix3 matrix=identity2D(); matrix.value[0][0]=matrix.value[1][1]=std::cos(theta);`

## putSymmetricPixels — graphics/Chapter3_2D.cpp:157

```cpp
void putSymmetricPixels(FrameBuffer& image,int xc,int yc,int x,int y,Color color,bool eight);
```

- Mục đích: Phản chiếu một điểm thành 4 hoặc 8 điểm.
- Vị trí: dòng 157–167.
- Tham số `FrameBuffer& image`: Framebuffer đích; tọa độ pixel, gốc trên trái; bị ghi màu/độ sâu.
- Tham số `int xc`: Hoành độ tâm, pixel.
- Tham số `int yc`: Tung độ tâm, pixel.
- Tham số `int x`: Hoành độ pixel hoặc điểm xét, theo không gian hàm gọi.
- Tham số `int y`: Tung độ pixel hoặc điểm xét, theo không gian hàm gọi.
- Tham số `Color color`: Màu RGB 0..255 mỗi kênh.
- Tham số `bool eight`: true sinh 8 điểm, false sinh 4 điểm.
- Biến quan trọng: Không có biến cục bộ riêng; tính trực tiếp từ tham số; (±x,±y); thêm (±y,±x).
- Trả về: Không trả giá trị.
- Tác động phụ: Có thể ghi framebuffer màu/độ sâu. Có thể sửa tham chiếu hoặc thành viên của đối tượng, xem các phép gán.
- Các bước: Vẽ 4 điểm; nếu eight thì đổi x,y.
- Điều kiện: Pixel trùng trên trục được ghi cùng màu.
- Nơi gọi: drawCircleBresenham (graphics/Chapter3_2D.cpp); drawCircleMidpoint (graphics/Chapter3_2D.cpp); drawEllipseMidpoint (graphics/Chapter3_2D.cpp).
- Ví dụ gọi thực tế: `putSymmetricPixels(image,xc,yc,x,y,color,true);`

## regionCode — graphics/Chapter3_2D.cpp:342

```cpp
int regionCode(Point2D point,Rect window);
```

- Mục đích: Mã hóa vị trí điểm so với cửa sổ.
- Vị trí: dòng 342–362.
- Tham số `Point2D point`: Điểm/vector trong không gian đang xét.
- Tham số `Rect window`: Cửa sổ xmin<=xmax, ymin<=ymax; biên bao gồm.
- Biến quan trọng: `code`; code=left|right|ymin|ymax.
- Trả về: int là kết quả biểu thức hoặc dữ liệu dựng.
- Tác động phụ: Không sửa trạng thái toàn cục; một số hàm sửa tham chiếu được đánh dấu ở cú pháp.
- Các bước: So từng tọa độ; OR bit tương ứng.
- Điều kiện: Biên thuộc bên trong; màn hình y xuống nên gọi bit y-min/y-max.
- Nơi gọi: drawHUD (game/UI.cpp); clipLineBinarySubdivision (graphics/Chapter3_2D.cpp); clipLineCohenSutherland (graphics/Chapter3_2D.cpp); clipPolygonSutherlandHodgman (graphics/Chapter3_2D.cpp); test2D (tests/test_algorithms.cpp).
- Ví dụ gọi thực tế: `if(clipLineCohenSutherland(start,end,{double(radarX-30),double(radarY-36),double(radarX+30),double(radarY+36)}) && regionCode(point,{double(radarX-30),double(radarY-36),double(radarX+30),double(radarY+36)})==0)`

## rotate2D — graphics/Chapter3_2D.cpp:785

```cpp
Matrix3 rotate2D(double theta);
```

- Mục đích: Ma trận quay 2D quanh gốc.
- Vị trí: dòng 785–792.
- Tham số `double theta`: Góc radian; quay dương theo quy tắc bàn tay phải ở thế giới.
- Biến quan trọng: `matrix`; x'=x cosθ-y sinθ; y'=x sinθ+y cosθ.
- Trả về: Ma trận affine tương ứng với công thức.
- Tác động phụ: Không sửa trạng thái toàn cục; một số hàm sửa tham chiếu được đánh dấu ở cú pháp.
- Các bước: Đặt cos đường chéo; sin ở hai vị trí đối dấu.
- Điều kiện: theta radian; trục màn hình y xuống làm quay dương nhìn theo chiều kim đồng hồ.
- Nơi gọi: drawLab2D (game/AlgorithmLab.cpp); drawHUD (game/UI.cpp); test2D (tests/test_algorithms.cpp).
- Ví dụ gọi thực tế: `Matrix3 matrix=combine2D(scale2D(1.4,0.8),rotate2D(time*0.4)); matrix=combine2D(matrix,translate2D(image.width/2,image.height/2+30));`

## scale2D — graphics/Chapter3_2D.cpp:761

```cpp
Matrix3 scale2D(double sx,double sy);
```

- Mục đích: Ma trận tỷ lệ 2D.
- Vị trí: dòng 761–767.
- Tham số `double sx`: Hệ số tỷ lệ trục X, không đơn vị.
- Tham số `double sy`: Hệ số tỷ lệ trục Y, không đơn vị.
- Biến quan trọng: `matrix`; x'=sx*x; y'=sy*y.
- Trả về: Ma trận affine tương ứng với công thức.
- Tác động phụ: Không sửa trạng thái toàn cục; một số hàm sửa tham chiếu được đánh dấu ở cú pháp.
- Các bước: Lấy đơn vị; đổi đường chéo.
- Điều kiện: Hệ số 0 làm suy biến; âm phản chiếu.
- Nơi gọi: drawLab2D (game/AlgorithmLab.cpp).
- Ví dụ gọi thực tế: `Matrix3 matrix=combine2D(scale2D(1.4,0.8),rotate2D(time*0.4)); matrix=combine2D(matrix,translate2D(image.width/2,image.height/2+30));`

## transform2D — graphics/Chapter3_2D.cpp:811

```cpp
Point2D transform2D(Point2D point,Matrix3 matrix);
```

- Mục đích: Biến đổi điểm bằng ma trận thuần nhất.
- Vị trí: dòng 811–815.
- Tham số `Point2D point`: Điểm/vector trong không gian đang xét.
- Tham số `Matrix3 matrix`: Ma trận affine theo quy ước vector hàng.
- Biến quan trọng: Không có biến cục bộ riêng; tính trực tiếp từ tham số; Q=[x y 1]M.
- Trả về: Điểm/vector ba hoặc hai thành phần đã tính.
- Tác động phụ: Không sửa trạng thái toàn cục; một số hàm sửa tham chiếu được đánh dấu ở cú pháp.
- Các bước: Nhân từng cột; cộng tịnh tiến.
- Điều kiện: Chỉ dùng ma trận affine.
- Nơi gọi: drawLab2D (game/AlgorithmLab.cpp); drawHUD (game/UI.cpp); test2D (tests/test_algorithms.cpp).
- Ví dụ gọi thực tế: `for(Point2D point:std::vector<Point2D>{{-75,-55},{75,-55},{75,55},{-75,55}}) polygon.push_back(transform2D(point,matrix));`

## translate2D — graphics/Chapter3_2D.cpp:736

```cpp
Matrix3 translate2D(double tx,double ty);
```

- Mục đích: Ma trận tịnh tiến 2D.
- Vị trí: dòng 736–742.
- Tham số `double tx`: Độ dời X, cùng đơn vị điểm.
- Tham số `double ty`: Độ dời Y, cùng đơn vị điểm.
- Biến quan trọng: `matrix`; M20=tx; M21=ty.
- Trả về: Ma trận affine tương ứng với công thức.
- Tác động phụ: Không sửa trạng thái toàn cục; một số hàm sửa tham chiếu được đánh dấu ở cú pháp.
- Các bước: Lấy đơn vị; đặt hàng cuối.
- Điều kiện: Đơn vị pixel hoặc không gian gọi.
- Nơi gọi: drawLab2D (game/AlgorithmLab.cpp); drawHUD (game/UI.cpp); test2D (tests/test_algorithms.cpp).
- Ví dụ gọi thực tế: `Matrix3 matrix=combine2D(scale2D(1.4,0.8),rotate2D(time*0.4)); matrix=combine2D(matrix,translate2D(image.width/2,image.height/2+30));`

## cameraMatrix — graphics/Chapter4_3D.cpp:301

```cpp
Matrix4 cameraMatrix(double theta,double phi,double distance);
```

- Mục đích: Đổi thế giới sang camera theo slide.
- Vị trí: dòng 301–316.
- Tham số `double theta`: Góc radian; quay dương theo quy tắc bàn tay phải ở thế giới.
- Tham số `double phi`: Góc nâng camera, radian.
- Tham số `double distance`: Khoảng cách camera hoặc D của phép chiếu; dương.
- Biến quan trọng: `matrix`; x0=-x sinθ+y cosθ; z0=-x cosθ cosφ-y sinθ cosφ-z sinφ+R.
- Trả về: Ma trận affine tương ứng với công thức.
- Tác động phụ: Không sửa trạng thái toàn cục; một số hàm sửa tham chiếu được đánh dấu ở cú pháp.
- Các bước: Tạo ba cột cơ sở; đặt khoảng cách ở hàng cuối.
- Điều kiện: Camera trái, z trước mắt dương; mục tiêu ở O.
- Nơi gọi: AlgorithmLab::draw (game/AlgorithmLab.cpp); drawFrame (main.cpp); test3DAndCurves (tests/test_algorithms.cpp).
- Ví dụ gọi thực tế: `renderer.view=cameraMatrix(-PI/2,0.08,cameraDistance);`

## combine3D — graphics/Chapter4_3D.cpp:46

```cpp
Matrix4 combine3D(Matrix4 first,Matrix4 second);
```

- Mục đích: Kết hợp ma trận vector hàng.
- Vị trí: dòng 46–60.
- Tham số `Matrix4 first`: Toán hạng/điểm đầu; với ma trận là biến đổi thực hiện trước.
- Tham số `Matrix4 second`: Toán hạng/điểm thứ hai; với ma trận là biến đổi thực hiện sau.
- Biến quan trọng: `result`, `row`, `column`, `index`; Cij=Σ Aik Bkj.
- Trả về: Ma trận affine tương ứng với công thức.
- Tác động phụ: Không sửa trạng thái toàn cục; một số hàm sửa tham chiếu được đánh dấu ở cú pháp.
- Các bước: Ba vòng lặp; trả tích first*second.
- Điều kiện: Thứ tự không giao hoán.
- Nơi gọi: AlgorithmLab::draw (game/AlgorithmLab.cpp); drawWorld (game/Game.cpp); createShip (game/Models.cpp); drawBoss (game/Models.cpp); rotateAxis (graphics/Chapter4_3D.cpp); drawFrame (main.cpp); test3DAndCurves (tests/test_algorithms.cpp).
- Ví dụ gọi thực tế: `Matrix4 model=combine3D(scale3D(size,size,size),rotateX(angleX));`

## identity3D — graphics/Chapter4_3D.cpp:19

```cpp
Matrix4 identity3D();
```

- Mục đích: Tạo ma trận đơn vị 4×4.
- Vị trí: dòng 19–27.
- Tham số: không; dùng các thành viên struct hoặc trạng thái callback được nêu trong thân hàm.
- Biến quan trọng: `matrix`, `index`; Iii=1.
- Trả về: Ma trận affine tương ứng với công thức.
- Tác động phụ: Không sửa trạng thái toàn cục; một số hàm sửa tham chiếu được đánh dấu ở cú pháp.
- Các bước: Khởi tạo 0; đặt bốn đường chéo.
- Điều kiện: Không có phép chiếu trong ma trận này.
- Nơi gọi: createShip (game/Models.cpp); cameraMatrix (graphics/Chapter4_3D.cpp); rotateAxis (graphics/Chapter4_3D.cpp); rotateX (graphics/Chapter4_3D.cpp); rotateY (graphics/Chapter4_3D.cpp); rotateZ (graphics/Chapter4_3D.cpp); scale3D (graphics/Chapter4_3D.cpp); translate3D (graphics/Chapter4_3D.cpp); test3DAndCurves (tests/test_algorithms.cpp).
- Ví dụ gọi thực tế: `appendMesh(mesh,createEllipsoid(0.32,1.1,0.24,steps),identity3D());`

## projectOrthographic — graphics/Chapter4_3D.cpp:362

```cpp
Point2D projectOrthographic(Point3D point);
```

- Mục đích: Chiếu trực giao lên xy.
- Vị trí: dòng 362–365.
- Tham số `Point3D point`: Điểm/vector trong không gian đang xét.
- Biến quan trọng: Không có biến cục bộ riêng; tính trực tiếp từ tham số; x'=x; y'=y.
- Trả về: Điểm/vector ba hoặc hai thành phần đã tính.
- Tác động phụ: Không sửa trạng thái toàn cục; một số hàm sửa tham chiếu được đánh dấu ở cú pháp.
- Các bước: Bỏ z; viewport nhân orthoScale riêng.
- Điều kiện: Không thay đổi kích thước khi z thay đổi.
- Nơi gọi: Renderer::screen (graphics/Renderer.cpp); test3DAndCurves (tests/test_algorithms.cpp).
- Ví dụ gọi thực tế: `else { point=projectOrthographic(cameraPoint); point.x*=orthoScale; point.y*=orthoScale; }`

## projectPerspective — graphics/Chapter4_3D.cpp:336

```cpp
bool projectPerspective(Point3D point,double distance,Point2D& projected);
```

- Mục đích: Chiếu điểm camera lên mặt ảnh.
- Vị trí: dòng 336–344.
- Tham số `Point3D point`: Điểm/vector trong không gian đang xét.
- Tham số `double distance`: Khoảng cách camera hoặc D của phép chiếu; dương.
- Tham số `Point2D& projected`: Tham chiếu đầu ra điểm 2D; chỉ dùng khi bool trả về true.
- Biến quan trọng: Không có biến cục bộ riêng; tính trực tiếp từ tham số; x'=D*x/z; y'=D*y/z.
- Trả về: bool: true khi điều kiện/kiểm tra thành công; false khi từ chối.
- Tác động phụ: Không sửa trạng thái toàn cục; một số hàm sửa tham chiếu được đánh dấu ở cú pháp.
- Các bước: Kiểm z; chia phối cảnh; kiểm hữu hạn.
- Điều kiện: Trả false cho sau mắt hoặc z=0; renderer near-clip trước khi gọi.
- Nơi gọi: Renderer::screen (graphics/Renderer.cpp); test3DAndCurves (tests/test_algorithms.cpp).
- Ví dụ gọi thực tế: `if(perspective) { if(!projectPerspective(cameraPoint,focal,point)) return false; }`

## reflect3D — graphics/Chapter4_3D.cpp:165

```cpp
Matrix4 reflect3D(bool flipX,bool flipY,bool flipZ);
```

- Mục đích: Đối xứng qua các mặt tọa độ.
- Vị trí: dòng 165–168.
- Tham số `bool flipX`: Có đảo dấu tọa độ X hay không.
- Tham số `bool flipY`: Có đảo dấu tọa độ Y hay không.
- Tham số `bool flipZ`: Có đảo dấu tọa độ Z hay không.
- Biến quan trọng: Không có biến cục bộ riêng; tính trực tiếp từ tham số; Tỷ lệ trục bị lật bằng -1.
- Trả về: Ma trận affine tương ứng với công thức.
- Tác động phụ: Không sửa trạng thái toàn cục; một số hàm sửa tham chiếu được đánh dấu ở cú pháp.
- Các bước: Chọn dấu ba trục; gọi scale3D.
- Điều kiện: Renderer xét dấu định thức để giữ pháp tuyến hướng ngoài.
- Nơi gọi: AlgorithmLab::draw (game/AlgorithmLab.cpp); test3DAndCurves (tests/test_algorithms.cpp).
- Ví dụ gọi thực tế: `if(example==2) model=combine3D(reflect3D(true,false,false),model);`

## rotateAxis — graphics/Chapter4_3D.cpp:263

```cpp
Matrix4 rotateAxis(Point3D first,Point3D second,double theta);
```

- Mục đích: Quay quanh đường thẳng qua hai điểm.
- Vị trí: dòng 263–281.
- Tham số `Point3D first`: Toán hạng/điểm đầu; với ma trận là biến đổi thực hiện trước.
- Tham số `Point3D second`: Toán hạng/điểm thứ hai; với ma trận là biến đổi thực hiện sau.
- Tham số `double theta`: Góc radian; quay dương theo quy tắc bàn tay phải ở thế giới.
- Biến quan trọng: `axis`, `length`, `d`, `phi`, `angle`, `matrix`; T(-P0)Rx(phi)Ry(-a)Rz(theta)Ry(a)Rx(-phi)T(P0).
- Trả về: Ma trận affine tương ứng với công thức.
- Tác động phụ: Không sửa trạng thái toàn cục; một số hàm sửa tham chiếu được đánh dấu ở cú pháp.
- Các bước: Dịch trục; căn về Z; quay; hoàn tác.
- Điều kiện: d=sqrt(ky²+kz²), a=atan2(kx,d); trục 0 trả đơn vị; sửa lỗi cos trong slide.
- Nơi gọi: AlgorithmLab::draw (game/AlgorithmLab.cpp); test3DAndCurves (tests/test_algorithms.cpp).
- Ví dụ gọi thực tế: `if(example==1) model=combine3D(model,rotateAxis({0,0,0},{1,1,1},time*0.4));`

## rotateX — graphics/Chapter4_3D.cpp:186

```cpp
Matrix4 rotateX(double theta);
```

- Mục đích: Quay quanh X.
- Vị trí: dòng 186–193.
- Tham số `double theta`: Góc radian; quay dương theo quy tắc bàn tay phải ở thế giới.
- Biến quan trọng: `matrix`; y'=y cosθ-z sinθ; z'=y sinθ+z cosθ.
- Trả về: Ma trận affine tương ứng với công thức.
- Tác động phụ: Không sửa trạng thái toàn cục; một số hàm sửa tham chiếu được đánh dấu ở cú pháp.
- Các bước: Đặt cos và sin theo vector hàng.
- Điều kiện: theta radian, thuận tay phải.
- Nơi gọi: AlgorithmLab::draw (game/AlgorithmLab.cpp); drawWorld (game/Game.cpp); createShip (game/Models.cpp); drawBoss (game/Models.cpp); rotateAxis (graphics/Chapter4_3D.cpp); test3DAndCurves (tests/test_algorithms.cpp).
- Ví dụ gọi thực tế: `Matrix4 model=combine3D(scale3D(size,size,size),rotateX(angleX));`

## rotateY — graphics/Chapter4_3D.cpp:211

```cpp
Matrix4 rotateY(double theta);
```

- Mục đích: Quay quanh Y.
- Vị trí: dòng 211–218.
- Tham số `double theta`: Góc radian; quay dương theo quy tắc bàn tay phải ở thế giới.
- Biến quan trọng: `matrix`; x'=x cosθ+z sinθ; z'=-x sinθ+z cosθ.
- Trả về: Ma trận affine tương ứng với công thức.
- Tác động phụ: Không sửa trạng thái toàn cục; một số hàm sửa tham chiếu được đánh dấu ở cú pháp.
- Các bước: Đặt cos và sin theo vector hàng.
- Điều kiện: theta radian.
- Nơi gọi: AlgorithmLab::draw (game/AlgorithmLab.cpp); drawWorld (game/Game.cpp); drawBoss (game/Models.cpp); rotateAxis (graphics/Chapter4_3D.cpp); test3DAndCurves (tests/test_algorithms.cpp).
- Ví dụ gọi thực tế: `model=combine3D(model,rotateY(angleY)); model=combine3D(model,rotateZ(angleZ));`

## rotateZ — graphics/Chapter4_3D.cpp:236

```cpp
Matrix4 rotateZ(double theta);
```

- Mục đích: Quay quanh Z.
- Vị trí: dòng 236–243.
- Tham số `double theta`: Góc radian; quay dương theo quy tắc bàn tay phải ở thế giới.
- Biến quan trọng: `matrix`; x'=x cosθ-y sinθ; y'=x sinθ+y cosθ.
- Trả về: Ma trận affine tương ứng với công thức.
- Tác động phụ: Không sửa trạng thái toàn cục; một số hàm sửa tham chiếu được đánh dấu ở cú pháp.
- Các bước: Đặt cos và sin theo vector hàng.
- Điều kiện: theta radian.
- Nơi gọi: AlgorithmLab::draw (game/AlgorithmLab.cpp); drawWorld (game/Game.cpp); rotateAxis (graphics/Chapter4_3D.cpp); drawFrame (main.cpp); keyboard (main.cpp); test3DAndCurves (tests/test_algorithms.cpp).
- Ví dụ gọi thực tế: `model=combine3D(model,rotateY(angleY)); model=combine3D(model,rotateZ(angleZ));`

## scale3D — graphics/Chapter4_3D.cpp:112

```cpp
Matrix4 scale3D(double sx,double sy,double sz);
```

- Mục đích: Tỷ lệ 3D quanh gốc.
- Vị trí: dòng 112–114.
- Tham số `double sx`: Hệ số tỷ lệ trục X, không đơn vị.
- Tham số `double sy`: Hệ số tỷ lệ trục Y, không đơn vị.
- Tham số `double sz`: Hệ số tỷ lệ trục Z, không đơn vị.
- Biến quan trọng: `matrix`; diag(sx,sy,sz,1).
- Trả về: Ma trận affine tương ứng với công thức.
- Tác động phụ: Không sửa trạng thái toàn cục; một số hàm sửa tham chiếu được đánh dấu ở cú pháp.
- Các bước: Đơn vị; đổi ba phần tử đường chéo.
- Điều kiện: Normal được tính lại từ đỉnh world để đúng khi tỷ lệ không đều.
- Nơi gọi: AlgorithmLab::draw (game/AlgorithmLab.cpp); drawWorld (game/Game.cpp); drawBoss (game/Models.cpp); reflect3D (graphics/Chapter4_3D.cpp); drawFrame (main.cpp); test3DAndCurves (tests/test_algorithms.cpp).
- Ví dụ gọi thực tế: `Matrix4 model=combine3D(scale3D(size,size,size),rotateX(angleX));`

## transform3D — graphics/Chapter4_3D.cpp:79

```cpp
Point3D transform3D(Point3D point,Matrix4 matrix);
```

- Mục đích: Áp dụng affine 3D lên điểm.
- Vị trí: dòng 79–91.
- Tham số `Point3D point`: Điểm/vector trong không gian đang xét.
- Tham số `Matrix4 matrix`: Ma trận affine theo quy ước vector hàng.
- Biến quan trọng: `column`, `row`; Q=[x y z 1]M.
- Trả về: Điểm/vector ba hoặc hai thành phần đã tính.
- Tác động phụ: Không sửa trạng thái toàn cục; một số hàm sửa tham chiếu được đánh dấu ở cú pháp.
- Các bước: Lập input; nhân từng cột; trả xyz.
- Điều kiện: API affine; phép chiếu được xử lý riêng.
- Nơi gọi: AlgorithmLab::draw (game/AlgorithmLab.cpp); appendMesh (game/Models.cpp); Renderer::begin (graphics/Renderer.cpp); Renderer::submit (graphics/Renderer.cpp); keyboard (main.cpp); test3DAndCurves (tests/test_algorithms.cpp).
- Ví dụ gọi thực tế: `if(renderer.screen(transform3D(curve,renderer.view),point)) {`

## translate3D — graphics/Chapter4_3D.cpp:111

```cpp
Matrix4 translate3D(double tx,double ty,double tz);
```

- Mục đích: Tịnh tiến 3D.
- Vị trí: dòng 111–118.
- Tham số `double tx`: Độ dời X, cùng đơn vị điểm.
- Tham số `double ty`: Độ dời Y, cùng đơn vị điểm.
- Tham số `double tz`: Độ dời Z, cùng đơn vị điểm.
- Biến quan trọng: `matrix`; M30=tx; M31=ty; M32=tz.
- Trả về: Ma trận affine tương ứng với công thức.
- Tác động phụ: Không sửa trạng thái toàn cục; một số hàm sửa tham chiếu được đánh dấu ở cú pháp.
- Các bước: Đơn vị; đặt hàng cuối.
- Điều kiện: Độ dời theo đơn vị thế giới.
- Nơi gọi: AlgorithmLab::draw (game/AlgorithmLab.cpp); drawWorld (game/Game.cpp); createShip (game/Models.cpp); drawBoss (game/Models.cpp); rotateAxis (graphics/Chapter4_3D.cpp); drawFrame (main.cpp); test3DAndCurves (tests/test_algorithms.cpp).
- Ví dụ gọi thực tế: `renderer.submit(models.orb,translate3D(current.x,current.y,current.z),{255,121,76});`

## bernsteinBasis — graphics/Chapter5_Curves.cpp:59

```cpp
double bernsteinBasis(int degree,int index,double t);
```

- Mục đích: Tính hàm trộn Bernstein.
- Vị trí: dòng 59–71.
- Tham số `int degree`: Bậc đa thức không âm.
- Tham số `int index`: Chỉ số phần tử; với Bernstein thuộc [0,degree].
- Tham số `double t`: Tham số nội suy [0,1] trong các lời gọi game/Lab.
- Biến quan trọng: `coefficient`, `factor`; Bnk=C(n,k)t^k(1-t)^(n-k).
- Trả về: double là kết quả biểu thức hoặc dữ liệu dựng.
- Tác động phụ: Không sửa trạng thái toàn cục; một số hàm sửa tham chiếu được đánh dấu ở cú pháp.
- Các bước: Tính tổ hợp dạng tích; nhân lũy thừa.
- Điều kiện: index ngoài [0,degree] trả 0; ưu tiên bậc thấp trong game.
- Nơi gọi: bezierBernstein (graphics/Chapter5_Curves.cpp).
- Ví dụ gọi thực tế: `for(int index=0;index<int(control.size());index++) point=add(point,multiply(control[index],bernsteinBasis(int(control.size())-1,index,t)));`

## bezierBernstein — graphics/Chapter5_Curves.cpp:90

```cpp
Point3D bezierBernstein(const std::vector<Point3D>& control,double t);
```

- Mục đích: Tính Bézier bằng tổng đa thức Bernstein.
- Vị trí: dòng 90–99.
- Tham số `const std::vector<Point3D>& control`: Các điểm kiểm soát Bézier P0..Pn.
- Tham số `double t`: Tham số nội suy [0,1] trong các lời gọi game/Lab.
- Biến quan trọng: `point`, `index`; P=Σ Bnk Pk.
- Trả về: Điểm/vector ba hoặc hai thành phần đã tính.
- Tác động phụ: Không sửa trạng thái toàn cục; một số hàm sửa tham chiếu được đánh dấu ở cú pháp.
- Các bước: Khởi tạo điểm 0; cộng từng điểm nhân hàm trộn.
- Điều kiện: Tránh giai thừa số nguyên; có test so Casteljau.
- Nơi gọi: AlgorithmLab::draw (game/AlgorithmLab.cpp); Game::update (game/Game.cpp); test3DAndCurves (tests/test_algorithms.cpp).
- Ví dụ gọi thực tế: `Point3D curve=bernstein?bezierBernstein(control,parameter):bezierCasteljau(control,parameter);`

## bezierCasteljau — graphics/Chapter5_Curves.cpp:20

```cpp
Point3D bezierCasteljau(const std::vector<Point3D>& control,double t);
```

- Mục đích: Tính điểm Bézier bằng nội suy lặp.
- Vị trí: dòng 20–39.
- Tham số `const std::vector<Point3D>& control`: Các điểm kiểm soát Bézier P0..Pn.
- Tham số `double t`: Tham số nội suy [0,1] trong các lời gọi game/Lab.
- Biến quan trọng: `remaining`, `index`; Pi^r=(1-t)Pi^(r-1)+tP(i+1)^(r-1).
- Trả về: Điểm/vector ba hoặc hai thành phần đã tính.
- Tác động phụ: Không sửa trạng thái toàn cục; một số hàm sửa tham chiếu được đánh dấu ở cú pháp.
- Các bước: Sao chép điểm; giảm số điểm mỗi thế hệ; lấy điểm cuối.
- Điều kiện: control rỗng trả gốc; t game/Lab thuộc [0,1].
- Nơi gọi: AlgorithmLab::draw (game/AlgorithmLab.cpp); Game::update (game/Game.cpp); test3DAndCurves (tests/test_algorithms.cpp).
- Ví dụ gọi thực tế: `Point3D curve=bernstein?bezierBernstein(control,parameter):bezierCasteljau(control,parameter);`

## connectGrid — graphics/Chapter5_Curves.cpp:119

```cpp
void connectGrid(Mesh& mesh,int rows,int columns);
```

- Mục đích: Nối lưới tham số thành tam giác.
- Vị trí: dòng 119–131.
- Tham số `Mesh& mesh`: Lưới đỉnh và chỉ số mặt hợp lệ.
- Tham số `int rows`: Số ô theo v, vertices có rows+1 hàng.
- Tham số `int columns`: Số ô theo u, vertices có columns+1 cột.
- Biến quan trọng: `row`, `column`, `first`; first=row*(columns+1)+column.
- Trả về: Không trả giá trị.
- Tác động phụ: Có thể sửa tham chiếu hoặc thành viên của đối tượng, xem các phép gán.
- Các bước: Duyệt ô; thêm hai mặt theo cùng winding.
- Điều kiện: vertices phải có (rows+1)(columns+1) phần tử; cực sinh mặt suy biến được renderer bỏ.
- Nơi gọi: createEllipsoid (graphics/Chapter5_Curves.cpp); createRevolution (graphics/Chapter5_Curves.cpp); createRuledSurface (graphics/Chapter5_Curves.cpp).
- Ví dụ gọi thực tế: `connectGrid(mesh,rows,steps); return mesh;`

## createCone — graphics/Chapter5_Curves.cpp:272

```cpp
Mesh createCone(double radius,double height,int steps);
```

- Mục đích: Tạo mặt nón và nắp.
- Vị trí: dòng 272–275.
- Tham số `double radius`: Bán kính không âm; pixel cho raster, đơn vị thế giới cho mặt/collision.
- Tham số `double height`: Chiều cao trụ/nón hoặc ảnh/panel, theo ngữ cảnh.
- Tham số `int steps`: Số mẫu; hàm dựng mặt chặn vào miền an toàn.
- Biến quan trọng: Không có biến cục bộ riêng; tính trực tiếp từ tham số; (vR cosu,vR sinu,vh).
- Trả về: Mesh chứa vertices và faces, trả bằng giá trị.
- Tác động phụ: Không sửa trạng thái toàn cục; một số hàm sửa tham chiếu được đánh dấu ở cú pháp.
- Các bước: Quay đoạn từ đỉnh (0,0) tới (R,h), thêm nắp.
- Điều kiện: Đỉnh nón ở gốc như slide.
- Nơi gọi: AlgorithmLab::draw (game/AlgorithmLab.cpp); Models::rebuild (game/Models.cpp); test3DAndCurves (tests/test_algorithms.cpp).
- Ví dụ gọi thực tế: `if(example==3) surface=createCone(1.3,2.6,models.steps);`

## createCylinder — graphics/Chapter5_Curves.cpp:248

```cpp
Mesh createCylinder(double radius,double height,int steps);
```

- Mục đích: Tạo trụ tròn và nắp.
- Vị trí: dòng 248–252.
- Tham số `double radius`: Bán kính không âm; pixel cho raster, đơn vị thế giới cho mặt/collision.
- Tham số `double height`: Chiều cao trụ/nón hoặc ảnh/panel, theo ngữ cảnh.
- Tham số `int steps`: Số mẫu; hàm dựng mặt chặn vào miền an toàn.
- Biến quan trọng: Không có biến cục bộ riêng; tính trực tiếp từ tham số; (r cosu,r sinu,vh).
- Trả về: Mesh chứa vertices và faces, trả bằng giá trị.
- Tác động phụ: Không sửa trạng thái toàn cục; một số hàm sửa tham chiếu được đánh dấu ở cú pháp.
- Các bước: Tạo profile gồm trục, đáy, thân, nắp; gọi tròn xoay.
- Điều kiện: Hai nắp là bổ sung mô hình hóa; không thay phương trình thân trụ.
- Nơi gọi: AlgorithmLab::draw (game/AlgorithmLab.cpp); createShip (game/Models.cpp); test3DAndCurves (tests/test_algorithms.cpp).
- Ví dụ gọi thực tế: `if(example==2) surface=createCylinder(1.1,2.4,models.steps);`

## createEllipsoid — graphics/Chapter5_Curves.cpp:152

```cpp
Mesh createEllipsoid(double a,double b,double c,int steps);
```

- Mục đích: Tạo lưới mặt ellipsoid.
- Vị trí: dòng 152–169.
- Tham số `double a`: Bán trục X; pixel ở ellipse, đơn vị thế giới ở ellipsoid.
- Tham số `double b`: Bán trục Y; pixel ở ellipse, đơn vị thế giới ở ellipsoid.
- Tham số `double c`: Bán trục Z, đơn vị thế giới.
- Tham số `int steps`: Số mẫu; hàm dựng mặt chặn vào miền an toàn.
- Biến quan trọng: `mesh`, `rows`, `row`, `v`, `column`, `u`; (a cosu cosv,b sinu cosv,c sinv).
- Trả về: Mesh chứa vertices và faces, trả bằng giá trị.
- Tác động phụ: Không sửa trạng thái toàn cục; một số hàm sửa tham chiếu được đánh dấu ở cú pháp.
- Các bước: Lấy mẫu v,u; thêm đỉnh; nối ô.
- Điều kiện: steps chặn [4,64]; bán trục dương trong game.
- Nơi gọi: AlgorithmLab::draw (game/AlgorithmLab.cpp); createShip (game/Models.cpp); Models::rebuild (game/Models.cpp); createSphere (graphics/Chapter5_Curves.cpp).
- Ví dụ gọi thực tế: `if(example==4) surface=createEllipsoid(2,1,1.5,models.steps);`

## createRevolution — graphics/Chapter5_Curves.cpp:210

```cpp
Mesh createRevolution(const std::vector<Point2D>& profile,int steps);
```

- Mục đích: Quay đường sinh quanh Z.
- Vị trí: dòng 210–228.
- Tham số `const std::vector<Point2D>& profile`: Các cặp (bán kính,cao độ) của đường sinh.
- Tham số `int steps`: Số mẫu; hàm dựng mặt chặn vào miền an toàn.
- Biến quan trọng: `mesh`, `column`, `u`; (X(v)cosu,X(v)sinu,Z(v)).
- Trả về: Mesh chứa vertices và faces, trả bằng giá trị.
- Tác động phụ: Không sửa trạng thái toàn cục; một số hàm sửa tham chiếu được đánh dấu ở cú pháp.
- Các bước: Duyệt profile; quay từng điểm qua u; nối lưới.
- Điều kiện: Profile là cặp (bán kính,cao độ), cần ít nhất 2 điểm.
- Nơi gọi: Models::rebuild (game/Models.cpp); createCone (graphics/Chapter5_Curves.cpp); createCylinder (graphics/Chapter5_Curves.cpp).
- Ví dụ gọi thực tế: `station=createRevolution({{0.4,-0.8},{1,-0.4},{0.5,0},{1,0.4},{0.4,0.8}},steps);`

## createRuledSurface — graphics/Chapter5_Curves.cpp:297

```cpp
Mesh createRuledSurface(Point3D first,Point3D second,Point3D third,Point3D fourth,int steps);
```

- Mục đích: Tạo mặt có quy tắc giữa hai đoạn.
- Vị trí: dòng 297–314.
- Tham số `Point3D first`: Toán hạng/điểm đầu; với ma trận là biến đổi thực hiện trước.
- Tham số `Point3D second`: Toán hạng/điểm thứ hai; với ma trận là biến đổi thực hiện sau.
- Tham số `Point3D third`: Điểm đầu của đường biên thứ hai.
- Tham số `Point3D fourth`: Điểm cuối của đường biên thứ hai.
- Tham số `int steps`: Số mẫu; hàm dựng mặt chặn vào miền an toàn.
- Biến quan trọng: `mesh`, `row`, `v`, `column`, `u`, `p0`, `p1`; P(u,v)=(1-v)P0(u)+vP1(u).
- Trả về: Mesh chứa vertices và faces, trả bằng giá trị.
- Tác động phụ: Không sửa trạng thái toàn cục; một số hàm sửa tham chiếu được đánh dấu ở cú pháp.
- Các bước: Nội suy hai đường biên theo u; nội suy theo v; nối ô.
- Điều kiện: steps chặn [1,32]; hai phía mặt mỏng có thể bị back-face loại theo hướng.
- Nơi gọi: AlgorithmLab::draw (game/AlgorithmLab.cpp); createShip (game/Models.cpp).
- Ví dụ gọi thực tế: `if(example==6) surface=createRuledSurface({-2,0,-1},{2,0,1},{-2,2,1},{2,2,-1},models.steps);`

## createSphere — graphics/Chapter5_Curves.cpp:188

```cpp
Mesh createSphere(double radius,int steps);
```

- Mục đích: Tạo mặt cầu.
- Vị trí: dòng 188–191.
- Tham số `double radius`: Bán kính không âm; pixel cho raster, đơn vị thế giới cho mặt/collision.
- Tham số `int steps`: Số mẫu; hàm dựng mặt chặn vào miền an toàn.
- Biến quan trọng: Không có biến cục bộ riêng; tính trực tiếp từ tham số; a=b=c=radius.
- Trả về: Mesh chứa vertices và faces, trả bằng giá trị.
- Tác động phụ: Không sửa trạng thái toàn cục; một số hàm sửa tham chiếu được đánh dấu ở cú pháp.
- Các bước: Gọi cùng bộ lấy mẫu ellipsoid với ba bán trục bằng nhau.
- Điều kiện: Không dùng glutSolidSphere; radius đơn vị thế giới.
- Nơi gọi: AlgorithmLab::draw (game/AlgorithmLab.cpp); Models::rebuild (game/Models.cpp); test3DAndCurves (tests/test_algorithms.cpp).
- Ví dụ gọi thực tế: `if(example==1) surface=createSphere(1.6,models.steps);`

## clipNearPlane — graphics/Chapter6_Rendering.cpp:160

```cpp
std::vector<RenderVertex> clipNearPlane(const std::vector<RenderVertex>& polygon,double nearPlane);
```

- Mục đích: Xén polygon trong hệ camera trước chiếu.
- Vị trí: dòng 160–191.
- Tham số `const std::vector<RenderVertex>& polygon`: Danh sách đỉnh biên có thứ tự; đơn giản, không tự cắt.
- Tham số `double nearPlane`: Khoảng cách mặt phẳng gần camera, dương, mặc định 0.2.
- Biến quan trọng: `previous`, `inside`, `t`, `intersection`; t=(near-zA)/(zB-zA).
- Trả về: std::vector<RenderVertex> là kết quả biểu thức hoặc dữ liệu dựng.
- Tác động phụ: Không sửa trạng thái toàn cục; một số hàm sửa tham chiếu được đánh dấu ở cú pháp.
- Các bước: Duyệt cạnh; sinh giao khi đổi phía; nội suy cả normal và intensity.
- Điều kiện: Tách biệt xén 2D; tam giác có thể thành tứ giác.
- Nơi gọi: Renderer::submit (graphics/Renderer.cpp); testRendererAndGame (tests/test_algorithms.cpp).
- Ví dụ gọi thực tế: `polygon=clipNearPlane(polygon,nearPlane);`

## drawTriangleZBuffer — graphics/Chapter6_Rendering.cpp:238

```cpp
void drawTriangleZBuffer(FrameBuffer& image,const RenderFace& face,Shading shading,Vector3D lightDirection,bool useDepth,bool perspective);
```

- Mục đích: Raster tam giác và so độ sâu từng pixel.
- Vị trí: dòng 238–327.
- Tham số `FrameBuffer& image`: Framebuffer đích; tọa độ pixel, gốc trên trái; bị ghi màu/độ sâu.
- Tham số `const RenderFace& face`: Tam giác màn hình gồm vị trí, z, normal, cường độ và màu.
- Tham số `Shading shading`: Lambert/Gouraud/Phong.
- Tham số `Vector3D lightDirection`: Vector hướng từ bề mặt về nguồn sáng định hướng.
- Tham số `bool useDepth`: true kiểm và cập nhật depth; false vẽ chồng Painter.
- Tham số `bool perspective`: true: phối cảnh; false: trực giao.
- Biến quan trọng: `area`, `index`, `xmin`, `xmax`, `ymin`, `ymax`, `y`, `x`, `depth`, `inverse`, `pixel`, `intensity`; wi=(lambda_i/zi)/Σ(lambda_j/zj); depth=1/Σ(lambda_i/zi).
- Trả về: Không trả giá trị.
- Tác động phụ: Có thể ghi framebuffer màu/độ sâu. Có thể sửa tham chiếu hoặc thành viên của đối tượng, xem các phép gán.
- Các bước: Bounding box; barycentric; chỉnh phối cảnh; shading; depth test; ghi pixel.
- Điều kiện: Trực giao dùng lambda và z tuyến tính; bỏ area=0, z không hợp lệ.
- Nơi gọi: Renderer::flush (graphics/Renderer.cpp); testRendererAndGame (tests/test_algorithms.cpp).
- Ví dụ gọi thực tế: `if(visibility!=Visibility::Wireframe) drawTriangleZBuffer(image,face,shading,cameraLight,visibility==Visibility::ZBuffer,perspective);`

## edgeFunction — graphics/Chapter6_Rendering.cpp:212

```cpp
double edgeFunction(ScreenVertex first,ScreenVertex second,double x,double y);
```

- Mục đích: Diện tích có hướng gấp đôi của tam giác 2D.
- Vị trí: dòng 212–215.
- Tham số `ScreenVertex first`: Toán hạng/điểm đầu; với ma trận là biến đổi thực hiện trước.
- Tham số `ScreenVertex second`: Toán hạng/điểm thứ hai; với ma trận là biến đổi thực hiện sau.
- Tham số `double x`: Hoành độ pixel hoặc điểm xét, theo không gian hàm gọi.
- Tham số `double y`: Tung độ pixel hoặc điểm xét, theo không gian hàm gọi.
- Biến quan trọng: Không có biến cục bộ riêng; tính trực tiếp từ tham số; (bx-ax)(y-ay)-(by-ay)(x-ax).
- Trả về: double là kết quả biểu thức hoặc dữ liệu dựng.
- Tác động phụ: Không sửa trạng thái toàn cục; một số hàm sửa tham chiếu được đánh dấu ở cú pháp.
- Các bước: Tính hai tích và hiệu.
- Điều kiện: Dấu nhất quán với area của mặt.
- Nơi gọi: drawTriangleZBuffer (graphics/Chapter6_Rendering.cpp).
- Ví dụ gọi thực tế: `double area=edgeFunction(vertices[0],vertices[1],vertices[2].x,vertices[2].y);`

## fartherFace — graphics/Chapter6_Rendering.cpp:117

```cpp
bool fartherFace(const RenderFace& first,const RenderFace& second);
```

- Mục đích: So sánh hai mặt theo độ sâu trung bình.
- Vị trí: dòng 117–120.
- Tham số `const RenderFace& first`: Toán hạng/điểm đầu; với ma trận là biến đổi thực hiện trước.
- Tham số `const RenderFace& second`: Toán hạng/điểm thứ hai; với ma trận là biến đổi thực hiện sau.
- Biến quan trọng: Không có biến cục bộ riêng; tính trực tiếp từ tham số; first.depth>second.depth.
- Trả về: bool: true khi điều kiện/kiểm tra thành công; false khi từ chối.
- Tác động phụ: Không sửa trạng thái toàn cục; một số hàm sửa tham chiếu được đánh dấu ở cú pháp.
- Các bước: So một giá trị.
- Điều kiện: Comparator chặt; bằng nhau giữ thứ tự stable_sort.
- Nơi gọi: Được gọi qua khởi tạo, callback hoặc điểm vào hệ điều hành.
- Ví dụ gọi thực tế: Khởi động chương trình/target chứa hàm để callback hoặc constructor được gọi.

## isBackFace — graphics/Chapter6_Rendering.cpp:21

```cpp
bool isBackFace(Point3D point,Vector3D normal,bool perspective);
```

- Mục đích: Nhận biết mặt quay lưng.
- Vị trí: dòng 21–25.
- Tham số `Point3D point`: Điểm/vector trong không gian đang xét.
- Tham số `Vector3D normal`: Pháp tuyến mặt/đỉnh; được chuẩn hóa khi tính ánh sáng.
- Tham số `bool perspective`: true: phối cảnh; false: trực giao.
- Biến quan trọng: `view`; N.V<=0 loại, V hướng từ mặt về mắt.
- Trả về: bool: true khi điều kiện/kiểm tra thành công; false khi từ chối.
- Tác động phụ: Không sửa trạng thái toàn cục; một số hàm sửa tham chiếu được đánh dấu ở cú pháp.
- Các bước: Chọn view phối cảnh/trực giao; dot với normal.
- Điều kiện: Normal đã chuyển từ world, không cross trực tiếp trong hệ camera trái.
- Nơi gọi: Renderer::submit (graphics/Renderer.cpp); testRendererAndGame (tests/test_algorithms.cpp).
- Ví dụ gọi thực tế: `if(backface && isBackFace(polygon[0].position,normal,perspective)) continue;`

## shadeGouraud — graphics/Chapter6_Rendering.cpp:67

```cpp
double shadeGouraud(const double intensities[3],const double weights[3]);
```

- Mục đích: Nội suy cường độ đỉnh.
- Vị trí: dòng 67–70.
- Tham số `const double intensities[3]`: Mảng 3 cường độ đỉnh, thường [0,1].
- Tham số `const double weights[3]`: Mảng 3 trọng số tổng bằng 1, đã chỉnh phối cảnh nếu cần.
- Biến quan trọng: Không có biến cục bộ riêng; tính trực tiếp từ tham số; I=Σ wi Ii.
- Trả về: double là kết quả biểu thức hoặc dữ liệu dựng.
- Tác động phụ: Không sửa trạng thái toàn cục; một số hàm sửa tham chiếu được đánh dấu ở cú pháp.
- Các bước: Nhân ba cường độ với ba trọng số.
- Điều kiện: weights đã hiệu chỉnh phối cảnh ở raster.
- Nơi gọi: drawTriangleZBuffer (graphics/Chapter6_Rendering.cpp); testRendererAndGame (tests/test_algorithms.cpp).
- Ví dụ gọi thực tế: `if(shading==Shading::Gouraud) intensity=shadeGouraud(intensities,weights);`

## shadeLambert — graphics/Chapter6_Rendering.cpp:44

```cpp
double shadeLambert(Vector3D normal,Vector3D lightDirection);
```

- Mục đích: Cường độ phản xạ khuếch tán.
- Vị trí: dòng 44–48.
- Tham số `Vector3D normal`: Pháp tuyến mặt/đỉnh; được chuẩn hóa khi tính ánh sáng.
- Tham số `Vector3D lightDirection`: Vector hướng từ bề mặt về nguồn sáng định hướng.
- Biến quan trọng: Không có biến cục bộ riêng; tính trực tiếp từ tham số; I=0.18+0.82*max(0,N.L).
- Trả về: double là kết quả biểu thức hoặc dữ liệu dựng.
- Tác động phụ: Không sửa trạng thái toàn cục; một số hàm sửa tham chiếu được đánh dấu ở cú pháp.
- Các bước: Chuẩn hóa N,L; dot; cộng môi trường trang 25.
- Điều kiện: Không có phản xạ gương; N=0 cho mức ambient.
- Nơi gọi: shadePhong (graphics/Chapter6_Rendering.cpp); Renderer::submit (graphics/Renderer.cpp); testRendererAndGame (tests/test_algorithms.cpp).
- Ví dụ gọi thực tế: `return shadeLambert(normalize(normal),lightDirection);`

## shadePhong — graphics/Chapter6_Rendering.cpp:90

```cpp
double shadePhong(const Vector3D normals[3],const double weights[3],Vector3D lightDirection);
```

- Mục đích: Nội suy pháp tuyến rồi tính ánh sáng.
- Vị trí: dòng 90–98.
- Tham số `const Vector3D normals[3]`: Mảng 3 pháp tuyến đỉnh.
- Tham số `const double weights[3]`: Mảng 3 trọng số tổng bằng 1, đã chỉnh phối cảnh nếu cần.
- Tham số `Vector3D lightDirection`: Vector hướng từ bề mặt về nguồn sáng định hướng.
- Biến quan trọng: `normal`, `index`; N=normalize(Σ wi Ni); I=Lambert(N,L).
- Trả về: double là kết quả biểu thức hoặc dữ liệu dựng.
- Tác động phụ: Không sửa trạng thái toàn cục; một số hàm sửa tham chiếu được đánh dấu ở cú pháp.
- Các bước: Cộng normal có trọng số; chuẩn hóa; tính I.
- Điều kiện: Phân biệt shading Phong với reflection model Phong.
- Nơi gọi: drawTriangleZBuffer (graphics/Chapter6_Rendering.cpp); testRendererAndGame (tests/test_algorithms.cpp).
- Ví dụ gọi thực tế: `if(shading==Shading::Phong) intensity=shadePhong(normals,weights,lightDirection);`

## sortFacesByDepth — graphics/Chapter6_Rendering.cpp:138

```cpp
void sortFacesByDepth(std::vector<RenderFace>& faces);
```

- Mục đích: Sắp tam giác xa đến gần.
- Vị trí: dòng 138–141.
- Tham số `std::vector<RenderFace>& faces`: Danh sách tam giác màn hình, bị sắp xếp tại chỗ.
- Biến quan trọng: Không có biến cục bộ riêng; tính trực tiếp từ tham số; depth=(z1+z2+z3)/3.
- Trả về: Không trả giá trị.
- Tác động phụ: Có thể sửa tham chiếu hoặc thành viên của đối tượng, xem các phép gán.
- Các bước: stable_sort với comparator giảm dần.
- Điều kiện: Không giải quyết giao nhau hoặc che khuất tuần hoàn.
- Nơi gọi: Renderer::flush (graphics/Renderer.cpp); testRendererAndGame (tests/test_algorithms.cpp).
- Ví dụ gọi thực tế: `if(visibility==Visibility::Painter) sortFacesByDepth(faces);`

## FrameBuffer::clear — graphics/FrameBuffer.cpp:14

```cpp
void FrameBuffer::clear(Color color);
```

- Mục đích: Đặt màu nền và độ sâu vô cực cho mọi pixel.
- Vị trí: dòng 14–18.
- Tham số `Color color`: Màu RGB 0..255 mỗi kênh.
- Biến quan trọng: Không có biến cục bộ riêng; tính trực tiếp từ tham số; xem các phép gán và vòng lặp trong thân hàm.
- Trả về: Không trả giá trị.
- Tác động phụ: Có thể sửa tham chiếu hoặc thành viên của đối tượng, xem các phép gán.
- Các bước: Đặt màu nền và độ sâu vô cực cho mọi pixel.
- Điều kiện: Dữ liệu theo struct đã định nghĩa; gọi trong luồng chính, không dùng đa luồng.
- Nơi gọi: drawLab2D (game/AlgorithmLab.cpp); Game::start (game/Game.cpp); Game::update (game/Game.cpp); FrameBuffer::FrameBuffer (graphics/FrameBuffer.cpp); Renderer::begin (graphics/Renderer.cpp); test2D (tests/test_algorithms.cpp); testRendererAndGame (tests/test_algorithms.cpp).
- Ví dụ gọi thực tế: `FrameBuffer pixels(110,60); pixels.clear({7,16,31});`

## FrameBuffer::contains — graphics/FrameBuffer.cpp:19

```cpp
bool FrameBuffer::contains(int x,int y) const;
```

- Mục đích: Kiểm tra tọa độ nằm trong ảnh.
- Vị trí: dòng 19–22.
- Tham số `int x`: Hoành độ pixel hoặc điểm xét, theo không gian hàm gọi.
- Tham số `int y`: Tung độ pixel hoặc điểm xét, theo không gian hàm gọi.
- Biến quan trọng: Không có biến cục bộ riêng; tính trực tiếp từ tham số; xem các phép gán và vòng lặp trong thân hàm.
- Trả về: bool: true khi điều kiện/kiểm tra thành công; false khi từ chối.
- Tác động phụ: Có thể sửa tham chiếu hoặc thành viên của đối tượng, xem các phép gán.
- Các bước: Kiểm tra tọa độ nằm trong ảnh.
- Điều kiện: Dữ liệu theo struct đã định nghĩa; gọi trong luồng chính, không dùng đa luồng.
- Nơi gọi: boundaryFill (graphics/Chapter3_2D.cpp); FrameBuffer::getPixel (graphics/FrameBuffer.cpp); FrameBuffer::putPixel (graphics/FrameBuffer.cpp).
- Ví dụ gọi thực tế: `if(!image.contains(x,y)) continue;`

## FrameBuffer::FrameBuffer — graphics/FrameBuffer.cpp:4

```cpp
FrameBuffer::FrameBuffer(int width,int height):width(width),height(height);
```

- Mục đích: Cấp phát mảng màu và độ sâu, kiểm tra kích thước trong 1..4096.
- Vị trí: dòng 4–7.
- Tham số `int width`: Chiều rộng ảnh/panel, pixel dương.
- Tham số `int height`: Chiều cao trụ/nón hoặc ảnh/panel, theo ngữ cảnh.
- Biến quan trọng: Không có biến cục bộ riêng; tính trực tiếp từ tham số; xem các phép gán và vòng lặp trong thân hàm.
- Trả về: Khởi tạo đối tượng, không có kiểu trả về.
- Tác động phụ: Có thể sửa tham chiếu hoặc thành viên của đối tượng, xem các phép gán.
- Các bước: Cấp phát mảng màu và độ sâu, kiểm tra kích thước trong 1..4096.
- Điều kiện: Dữ liệu theo struct đã định nghĩa; gọi trong luồng chính, không dùng đa luồng.
- Nơi gọi: keyboard (main.cpp).
- Ví dụ gọi thực tế: `renderer.image=FrameBuffer(width,width*9/16); renderer.focal=width*0.65;`

## FrameBuffer::getPixel — graphics/FrameBuffer.cpp:30

```cpp
Color FrameBuffer::getPixel(int x,int y) const;
```

- Mục đích: Đọc màu tại pixel; ngoài ảnh trả đen.
- Vị trí: dòng 30–37.
- Tham số `int x`: Hoành độ pixel hoặc điểm xét, theo không gian hàm gọi.
- Tham số `int y`: Tung độ pixel hoặc điểm xét, theo không gian hàm gọi.
- Biến quan trọng: Không có biến cục bộ riêng; tính trực tiếp từ tham số; xem các phép gán và vòng lặp trong thân hàm.
- Trả về: Color là kết quả biểu thức hoặc dữ liệu dựng.
- Tác động phụ: Có thể sửa tham chiếu hoặc thành viên của đối tượng, xem các phép gán.
- Các bước: Đọc màu tại pixel; ngoài ảnh trả đen.
- Điều kiện: Dữ liệu theo struct đã định nghĩa; gọi trong luồng chính, không dùng đa luồng.
- Nơi gọi: drawLab2D (game/AlgorithmLab.cpp); boundaryFill (graphics/Chapter3_2D.cpp); test2D (tests/test_algorithms.cpp); testRendererAndGame (tests/test_algorithms.cpp).
- Ví dụ gọi thực tế: `for(int dy=0;dy<scale-1;dy++) for(int dx=0;dx<scale-1;dx++) image.putPixel(24+x*scale+dx,135+y*scale+dy,pixels.getPixel(x,y));`

## FrameBuffer::putPixel — graphics/FrameBuffer.cpp:23

```cpp
void FrameBuffer::putPixel(int x,int y,Color color);
```

- Mục đích: Ghi màu nếu tọa độ nằm trong ảnh.
- Vị trí: dòng 23–29.
- Tham số `int x`: Hoành độ pixel hoặc điểm xét, theo không gian hàm gọi.
- Tham số `int y`: Tung độ pixel hoặc điểm xét, theo không gian hàm gọi.
- Tham số `Color color`: Màu RGB 0..255 mỗi kênh.
- Biến quan trọng: Không có biến cục bộ riêng; tính trực tiếp từ tham số; xem các phép gán và vòng lặp trong thân hàm.
- Trả về: Không trả giá trị.
- Tác động phụ: Có thể ghi framebuffer màu/độ sâu. Có thể sửa tham chiếu hoặc thành viên của đối tượng, xem các phép gán.
- Các bước: Ghi màu nếu tọa độ nằm trong ảnh.
- Điều kiện: Dữ liệu theo struct đã định nghĩa; gọi trong luồng chính, không dùng đa luồng.
- Nơi gọi: drawLab2D (game/AlgorithmLab.cpp); drawStars (game/UI.cpp); drawText (game/UI.cpp); boundaryFill (graphics/Chapter3_2D.cpp); drawLineBresenham (graphics/Chapter3_2D.cpp); drawLineMidpoint (graphics/Chapter3_2D.cpp); fillPolygonScanline (graphics/Chapter3_2D.cpp); putSymmetricPixels (graphics/Chapter3_2D.cpp); drawTriangleZBuffer (graphics/Chapter6_Rendering.cpp).
- Ví dụ gọi thực tế: `for(int dy=0;dy<scale-1;dy++) for(int dx=0;dx<scale-1;dx++) image.putPixel(24+x*scale+dx,135+y*scale+dy,pixels.getPixel(x,y));`

## FrameBuffer::savePPM — graphics/FrameBuffer.cpp:38

```cpp
void FrameBuffer::savePPM(const std::string& path) const;
```

- Mục đích: Ghi ảnh RGB dạng P6 nhị phân ra tệp.
- Vị trí: dòng 38–48.
- Tham số `const std::string& path`: Đường dẫn xuất ảnh PPM nhị phân.
- Biến quan trọng: Không có biến cục bộ riêng; tính trực tiếp từ tham số; xem các phép gán và vòng lặp trong thân hàm.
- Trả về: Không trả giá trị.
- Tác động phụ: Đọc/ghi tệp theo đường dẫn hoặc thư mục làm việc.
- Các bước: Ghi ảnh RGB dạng P6 nhị phân ra tệp.
- Điều kiện: Dữ liệu theo struct đã định nghĩa; gọi trong luồng chính, không dùng đa luồng.
- Nơi gọi: display (main.cpp); main (main.cpp).
- Ví dụ gọi thực tế: `renderer.image.savePPM("smoke.ppm");`

## Renderer::begin — graphics/Renderer.cpp:6

```cpp
void Renderer::begin();
```

- Mục đích: Xóa ảnh, hàng đợi mặt, đường pháp tuyến và chuyển hướng ánh sáng sang camera.
- Vị trí: dòng 6–14.
- Tham số: không; dùng các thành viên struct hoặc trạng thái callback được nêu trong thân hàm.
- Biến quan trọng: Không có biến cục bộ riêng; tính trực tiếp từ tham số; xem các phép gán và vòng lặp trong thân hàm.
- Trả về: Không trả giá trị.
- Tác động phụ: Có thể ghi framebuffer màu/độ sâu. Có thể sửa tham chiếu hoặc thành viên của đối tượng, xem các phép gán.
- Các bước: Xóa ảnh, hàng đợi mặt, đường pháp tuyến và chuyển hướng ánh sáng sang camera.
- Điều kiện: Dữ liệu theo struct đã định nghĩa; gọi trong luồng chính, không dùng đa luồng.
- Nơi gọi: AlgorithmLab::draw (game/AlgorithmLab.cpp); Game::update (game/Game.cpp); fillPolygonScanline (graphics/Chapter3_2D.cpp); sortFacesByDepth (graphics/Chapter6_Rendering.cpp); FrameBuffer::clear (graphics/FrameBuffer.cpp); drawFrame (main.cpp).
- Ví dụ gọi thực tế: `renderer.begin(); drawStars(renderer.image,time);`

## Renderer::flush — graphics/Renderer.cpp:169

```cpp
void Renderer::flush();
```

- Mục đích: Vẽ hàng đợi mặt theo chế độ, sau đó vẽ các đường pháp tuyến.
- Vị trí: dòng 169–203.
- Tham số: không; dùng các thành viên struct hoặc trạng thái callback được nêu trong thân hàm.
- Biến quan trọng: `edge`, `first`; xem các phép gán và vòng lặp trong thân hàm.
- Trả về: Không trả giá trị.
- Tác động phụ: Có thể ghi framebuffer màu/độ sâu. Có thể sửa tham chiếu hoặc thành viên của đối tượng, xem các phép gán.
- Các bước: Vẽ hàng đợi mặt theo chế độ, sau đó vẽ các đường pháp tuyến.
- Điều kiện: Dữ liệu theo struct đã định nghĩa; gọi trong luồng chính, không dùng đa luồng.
- Nơi gọi: AlgorithmLab::draw (game/AlgorithmLab.cpp); drawFrame (main.cpp).
- Ví dụ gọi thực tế: `renderer.flush();`

## Renderer::Renderer — graphics/Renderer.cpp:2

```cpp
Renderer::Renderer(int width,int height):image(width,height);
```

- Mục đích: Khởi tạo ảnh và tiêu cự bằng width*0.65.
- Vị trí: dòng 2–2.
- Tham số `int width`: Chiều rộng ảnh/panel, pixel dương.
- Tham số `int height`: Chiều cao trụ/nón hoặc ảnh/panel, theo ngữ cảnh.
- Biến quan trọng: Không có biến cục bộ riêng; tính trực tiếp từ tham số; xem các phép gán và vòng lặp trong thân hàm.
- Trả về: Khởi tạo đối tượng, không có kiểu trả về.
- Tác động phụ: Có thể sửa tham chiếu hoặc thành viên của đối tượng, xem các phép gán.
- Các bước: Khởi tạo ảnh và tiêu cự bằng width*0.65.
- Điều kiện: Dữ liệu theo struct đã định nghĩa; gọi trong luồng chính, không dùng đa luồng.
- Nơi gọi: Được gọi qua khởi tạo, callback hoặc điểm vào hệ điều hành.
- Ví dụ gọi thực tế: Khởi động chương trình/target chứa hàm để callback hoặc constructor được gọi.

## Renderer::screen — graphics/Renderer.cpp:15

```cpp
bool Renderer::screen(Point3D cameraPoint,Point2D& point) const;
```

- Mục đích: Chiếu tọa độ camera rồi ánh xạ về tọa độ pixel.
- Vị trí: dòng 15–36.
- Tham số `Point3D cameraPoint`: Đầu vào theo tên biến; xem lời gọi ví dụ trong mã nguồn..
- Tham số `Point2D& point`: Điểm/vector trong không gian đang xét.
- Biến quan trọng: Không có biến cục bộ riêng; tính trực tiếp từ tham số; xem các phép gán và vòng lặp trong thân hàm.
- Trả về: bool: true khi điều kiện/kiểm tra thành công; false khi từ chối.
- Tác động phụ: Có thể ghi framebuffer màu/độ sâu. Có thể sửa tham chiếu hoặc thành viên của đối tượng, xem các phép gán.
- Các bước: Chiếu tọa độ camera rồi ánh xạ về tọa độ pixel.
- Điều kiện: Dữ liệu theo struct đã định nghĩa; gọi trong luồng chính, không dùng đa luồng.
- Nơi gọi: AlgorithmLab::draw (game/AlgorithmLab.cpp); Renderer::submit (graphics/Renderer.cpp).
- Ví dụ gọi thực tế: `if(renderer.screen(transform3D(curve,renderer.view),point)) {`

## Renderer::submit — graphics/Renderer.cpp:37

```cpp
void Renderer::submit(const Mesh& mesh,Matrix4 model,Color color);
```

- Mục đích: Biến đổi mesh, tính normal world, xét back-face, xén near, chiếu và gom tam giác.
- Vị trí: dòng 37–168.
- Tham số `const Mesh& mesh`: Lưới đỉnh và chỉ số mặt hợp lệ.
- Tham số `Matrix4 model`: Ma trận model→world; normal tính lại từ đỉnh world.
- Tham số `Color color`: Màu RGB 0..255 mỗi kênh.
- Biến quan trọng: `axisX`, `axisY`, `axisZ`, `orientation`, `normal`, `cameraOrigin`, `worldNormal`, `vertexNormal`, `face`, `valid`, `vertex`, `point`; xem các phép gán và vòng lặp trong thân hàm.
- Trả về: Không trả giá trị.
- Tác động phụ: Có thể ghi framebuffer màu/độ sâu. Có thể sửa tham chiếu hoặc thành viên của đối tượng, xem các phép gán.
- Các bước: Biến đổi mesh, tính normal world, xét back-face, xén near, chiếu và gom tam giác.
- Điều kiện: Dữ liệu theo struct đã định nghĩa; gọi trong luồng chính, không dùng đa luồng.
- Nơi gọi: AlgorithmLab::draw (game/AlgorithmLab.cpp); drawWorld (game/Game.cpp); drawBoss (game/Models.cpp); drawFrame (main.cpp).
- Ví dụ gọi thực tế: `renderer.submit(models.ship,model,{58,225,255});`

## add — graphics/Types.h:44

```cpp
inline Vector3D add(Vector3D first, Vector3D second);
```

- Mục đích: Cộng hai vector theo từng thành phần.
- Vị trí: dòng 44–47.
- Tham số `Vector3D first`: Toán hạng/điểm đầu; với ma trận là biến đổi thực hiện trước.
- Tham số `Vector3D second`: Toán hạng/điểm thứ hai; với ma trận là biến đổi thực hiện sau.
- Biến quan trọng: Không có biến cục bộ riêng; tính trực tiếp từ tham số; xem các phép gán và vòng lặp trong thân hàm.
- Trả về: Điểm/vector ba hoặc hai thành phần đã tính.
- Tác động phụ: Không sửa trạng thái toàn cục; một số hàm sửa tham chiếu được đánh dấu ở cú pháp.
- Các bước: Cộng hai vector theo từng thành phần.
- Điều kiện: Dữ liệu theo struct đã định nghĩa; gọi trong luồng chính, không dùng đa luồng.
- Nơi gọi: segmentHitsSphere (game/Collision.cpp); bezierBernstein (graphics/Chapter5_Curves.cpp); bezierCasteljau (graphics/Chapter5_Curves.cpp); createRuledSurface (graphics/Chapter5_Curves.cpp); clipNearPlane (graphics/Chapter6_Rendering.cpp); shadePhong (graphics/Chapter6_Rendering.cpp); Renderer::submit (graphics/Renderer.cpp).
- Ví dụ gọi thực tế: `return spheresCollide(add(start,multiply(direction,t)),0,center,radius);`

## cross — graphics/Types.h:60

```cpp
inline Vector3D cross(Vector3D first, Vector3D second);
```

- Mục đích: Tích có hướng theo quy tắc bàn tay phải.
- Vị trí: dòng 60–64.
- Tham số `Vector3D first`: Toán hạng/điểm đầu; với ma trận là biến đổi thực hiện trước.
- Tham số `Vector3D second`: Toán hạng/điểm thứ hai; với ma trận là biến đổi thực hiện sau.
- Biến quan trọng: Không có biến cục bộ riêng; tính trực tiếp từ tham số; xem các phép gán và vòng lặp trong thân hàm.
- Trả về: Điểm/vector ba hoặc hai thành phần đã tính.
- Tác động phụ: Không sửa trạng thái toàn cục; một số hàm sửa tham chiếu được đánh dấu ở cú pháp.
- Các bước: Tích có hướng theo quy tắc bàn tay phải.
- Điều kiện: Dữ liệu theo struct đã định nghĩa; gọi trong luồng chính, không dùng đa luồng.
- Nơi gọi: Renderer::submit (graphics/Renderer.cpp); test3DAndCurves (tests/test_algorithms.cpp).
- Ví dụ gọi thực tế: `double orientation=dot(cross(axisX,axisY),axisZ)<0?-1:1;`

## dot — graphics/Types.h:56

```cpp
inline double dot(Vector3D first, Vector3D second);
```

- Mục đích: Tích vô hướng ba chiều.
- Vị trí: dòng 56–59.
- Tham số `Vector3D first`: Toán hạng/điểm đầu; với ma trận là biến đổi thực hiện trước.
- Tham số `Vector3D second`: Toán hạng/điểm thứ hai; với ma trận là biến đổi thực hiện sau.
- Biến quan trọng: Không có biến cục bộ riêng; tính trực tiếp từ tham số; xem các phép gán và vòng lặp trong thân hàm.
- Trả về: double là kết quả biểu thức hoặc dữ liệu dựng.
- Tác động phụ: Không sửa trạng thái toàn cục; một số hàm sửa tham chiếu được đánh dấu ở cú pháp.
- Các bước: Tích vô hướng ba chiều.
- Điều kiện: Dữ liệu theo struct đã định nghĩa; gọi trong luồng chính, không dùng đa luồng.
- Nơi gọi: segmentHitsSphere (game/Collision.cpp); spheresCollide (game/Collision.cpp); rotateAxis (graphics/Chapter4_3D.cpp); isBackFace (graphics/Chapter6_Rendering.cpp); shadeLambert (graphics/Chapter6_Rendering.cpp); Renderer::submit (graphics/Renderer.cpp); normalize (graphics/Types.h); test3DAndCurves (tests/test_algorithms.cpp).
- Ví dụ gọi thực tế: `double squared=dot(direction,direction);`

## multiply — graphics/Types.h:52

```cpp
inline Vector3D multiply(Vector3D vector, double factor);
```

- Mục đích: Nhân vector với vô hướng.
- Vị trí: dòng 52–55.
- Tham số `Vector3D vector`: Vector ba chiều.
- Tham số `double factor`: Hệ số nhân vô hướng.
- Biến quan trọng: Không có biến cục bộ riêng; tính trực tiếp từ tham số; xem các phép gán và vòng lặp trong thân hàm.
- Trả về: Điểm/vector ba hoặc hai thành phần đã tính.
- Tác động phụ: Không sửa trạng thái toàn cục; một số hàm sửa tham chiếu được đánh dấu ở cú pháp.
- Các bước: Nhân vector với vô hướng.
- Điều kiện: Dữ liệu theo struct đã định nghĩa; gọi trong luồng chính, không dùng đa luồng.
- Nơi gọi: segmentHitsSphere (game/Collision.cpp); Models::rebuild (game/Models.cpp); bezierBernstein (graphics/Chapter5_Curves.cpp); bezierCasteljau (graphics/Chapter5_Curves.cpp); createRuledSurface (graphics/Chapter5_Curves.cpp); clipNearPlane (graphics/Chapter6_Rendering.cpp); isBackFace (graphics/Chapter6_Rendering.cpp); shadePhong (graphics/Chapter6_Rendering.cpp); Renderer::submit (graphics/Renderer.cpp); normalize (graphics/Types.h).
- Ví dụ gọi thực tế: `return spheresCollide(add(start,multiply(direction,t)),0,center,radius);`

## normalize — graphics/Types.h:65

```cpp
inline Vector3D normalize(Vector3D vector);
```

- Mục đích: Chia vector cho độ dài; vector không trả gốc.
- Vị trí: dòng 65–73.
- Tham số `Vector3D vector`: Vector ba chiều.
- Biến quan trọng: `length`; xem các phép gán và vòng lặp trong thân hàm.
- Trả về: Điểm/vector ba hoặc hai thành phần đã tính.
- Tác động phụ: Không sửa trạng thái toàn cục; một số hàm sửa tham chiếu được đánh dấu ở cú pháp.
- Các bước: Chia vector cho độ dài; vector không trả gốc.
- Điều kiện: Dữ liệu theo struct đã định nghĩa; gọi trong luồng chính, không dùng đa luồng.
- Nơi gọi: shadeLambert (graphics/Chapter6_Rendering.cpp); shadePhong (graphics/Chapter6_Rendering.cpp); Renderer::begin (graphics/Renderer.cpp); Renderer::submit (graphics/Renderer.cpp); test3DAndCurves (tests/test_algorithms.cpp).
- Ví dụ gọi thực tế: `return 0.18+0.82*std::max(0.0,dot(normalize(normal),normalize(lightDirection)));`

## sameColor — graphics/Types.h:80

```cpp
inline bool sameColor(Color first, Color second);
```

- Mục đích: So bằng ba kênh màu.
- Vị trí: dòng 80–83.
- Tham số `Color first`: Toán hạng/điểm đầu; với ma trận là biến đổi thực hiện trước.
- Tham số `Color second`: Toán hạng/điểm thứ hai; với ma trận là biến đổi thực hiện sau.
- Biến quan trọng: Không có biến cục bộ riêng; tính trực tiếp từ tham số; xem các phép gán và vòng lặp trong thân hàm.
- Trả về: bool: true khi điều kiện/kiểm tra thành công; false khi từ chối.
- Tác động phụ: Không sửa trạng thái toàn cục; một số hàm sửa tham chiếu được đánh dấu ở cú pháp.
- Các bước: So bằng ba kênh màu.
- Điều kiện: Dữ liệu theo struct đã định nghĩa; gọi trong luồng chính, không dùng đa luồng.
- Nơi gọi: boundaryFill (graphics/Chapter3_2D.cpp); countPixels (tests/test_algorithms.cpp); test2D (tests/test_algorithms.cpp); testRendererAndGame (tests/test_algorithms.cpp).
- Ví dụ gọi thực tế: `if(sameColor(old,fill)||sameColor(old,boundary)) continue;`

## subtract — graphics/Types.h:48

```cpp
inline Vector3D subtract(Vector3D first, Vector3D second);
```

- Mục đích: Lấy độ dời giữa hai điểm/vector.
- Vị trí: dòng 48–51.
- Tham số `Vector3D first`: Toán hạng/điểm đầu; với ma trận là biến đổi thực hiện trước.
- Tham số `Vector3D second`: Toán hạng/điểm thứ hai; với ma trận là biến đổi thực hiện sau.
- Biến quan trọng: Không có biến cục bộ riêng; tính trực tiếp từ tham số; xem các phép gán và vòng lặp trong thân hàm.
- Trả về: Điểm/vector ba hoặc hai thành phần đã tính.
- Tác động phụ: Không sửa trạng thái toàn cục; một số hàm sửa tham chiếu được đánh dấu ở cú pháp.
- Các bước: Lấy độ dời giữa hai điểm/vector.
- Điều kiện: Dữ liệu theo struct đã định nghĩa; gọi trong luồng chính, không dùng đa luồng.
- Nơi gọi: segmentHitsSphere (game/Collision.cpp); spheresCollide (game/Collision.cpp); rotateAxis (graphics/Chapter4_3D.cpp); clipNearPlane (graphics/Chapter6_Rendering.cpp); Renderer::begin (graphics/Renderer.cpp); Renderer::submit (graphics/Renderer.cpp); test3DAndCurves (tests/test_algorithms.cpp).
- Ví dụ gọi thực tế: `Vector3D direction=subtract(end,start);`

## tint — graphics/Types.h:74

```cpp
inline Color tint(Color color, double intensity);
```

- Mục đích: Nhân RGB với cường độ bị chặn vào [0,1].
- Vị trí: dòng 74–79.
- Tham số `Color color`: Màu RGB 0..255 mỗi kênh.
- Tham số `double intensity`: Cường độ ánh sáng; tint chặn [0,1].
- Biến quan trọng: Không có biến cục bộ riêng; tính trực tiếp từ tham số; xem các phép gán và vòng lặp trong thân hàm.
- Trả về: Color là kết quả biểu thức hoặc dữ liệu dựng.
- Tác động phụ: Không sửa trạng thái toàn cục; một số hàm sửa tham chiếu được đánh dấu ở cú pháp.
- Các bước: Nhân RGB với cường độ bị chặn vào [0,1].
- Điều kiện: Dữ liệu theo struct đã định nghĩa; gọi trong luồng chính, không dùng đa luồng.
- Nơi gọi: drawTriangleZBuffer (graphics/Chapter6_Rendering.cpp).
- Ví dụ gọi thực tế: `image.putPixel(x,y,tint(face.color,intensity));`

## display — main.cpp:47

```cpp
void display();
```

- Mục đích: Dựng khung, chuyển RGB qua glDrawPixels, đổi buffer và xử lý smoke.
- Vị trí: dòng 47–102.
- Tham số: không; dùng các thành viên struct hoặc trạng thái callback được nêu trong thân hàm.
- Biến quan trọng: Không có biến cục bộ riêng; tính trực tiếp từ tham số; xem các phép gán và vòng lặp trong thân hàm.
- Trả về: Không trả giá trị.
- Tác động phụ: Có thể ghi framebuffer màu/độ sâu. Có thể sửa tham chiếu hoặc thành viên của đối tượng, xem các phép gán.
- Các bước: Dựng khung, chuyển RGB qua glDrawPixels, đổi buffer và xử lý smoke.
- Điều kiện: Dữ liệu theo struct đã định nghĩa; gọi trong luồng chính, không dùng đa luồng.
- Nơi gọi: Được gọi qua khởi tạo, callback hoặc điểm vào hệ điều hành.
- Ví dụ gọi thực tế: Khởi động chương trình/target chứa hàm để callback hoặc constructor được gọi.

## drawFrame — main.cpp:18

```cpp
void drawFrame();
```

- Mục đích: Chọn cảnh menu, gameplay hoặc Lab và dựng đầy đủ ảnh CPU.
- Vị trí: dòng 18–46.
- Tham số: không; dùng các thành viên struct hoặc trạng thái callback được nêu trong thân hàm.
- Biến quan trọng: `model`; xem các phép gán và vòng lặp trong thân hàm.
- Trả về: Không trả giá trị.
- Tác động phụ: Có thể sửa tham chiếu hoặc thành viên của đối tượng, xem các phép gán.
- Các bước: Chọn cảnh menu, gameplay hoặc Lab và dựng đầy đủ ảnh CPU.
- Điều kiện: Dữ liệu theo struct đã định nghĩa; gọi trong luồng chính, không dùng đa luồng.
- Nơi gọi: display (main.cpp); main (main.cpp).
- Ví dụ gọi thực tế: `drawFrame();`

## keyboard — main.cpp:109

```cpp
void keyboard(unsigned char key,int,int);
```

- Mục đích: Điều phối menu, trạng thái, phím giữ, chế độ renderer và Lab.
- Vị trí: dòng 109–227.
- Tham số `unsigned char key`: Mã phím ASCII hoặc phím đặc biệt GLUT.
- Tham số `int`: Đầu vào theo tên biến; xem lời gọi ví dụ trong mã nguồn..
- Tham số `int`: Đầu vào theo tên biến; xem lời gọi ví dụ trong mã nguồn..
- Biến quan trọng: `width`; xem các phép gán và vòng lặp trong thân hàm.
- Trả về: Không trả giá trị.
- Tác động phụ: Có thể ghi framebuffer màu/độ sâu. Thay đổi trạng thái game/Lab; các thao tác điểm cao có I/O tệp.
- Các bước: Điều phối menu, trạng thái, phím giữ, chế độ renderer và Lab.
- Điều kiện: Dữ liệu theo struct đã định nghĩa; gọi trong luồng chính, không dùng đa luồng.
- Nơi gọi: special (main.cpp).
- Ví dụ gọi thực tế: `if(game.state==State::Menu) { if(key==GLUT_KEY_UP) keyboard('w',x,y); if(key==GLUT_KEY_DOWN) keyboard('s',x,y); return; }`

## keyboardUp — main.cpp:228

```cpp
void keyboardUp(unsigned char key,int,int);
```

- Mục đích: Xóa trạng thái phím ASCII khi nhả.
- Vị trí: dòng 228–235.
- Tham số `unsigned char key`: Mã phím ASCII hoặc phím đặc biệt GLUT.
- Tham số `int`: Đầu vào theo tên biến; xem lời gọi ví dụ trong mã nguồn..
- Tham số `int`: Đầu vào theo tên biến; xem lời gọi ví dụ trong mã nguồn..
- Biến quan trọng: Không có biến cục bộ riêng; tính trực tiếp từ tham số; xem các phép gán và vòng lặp trong thân hàm.
- Trả về: Không trả giá trị.
- Tác động phụ: Thay đổi trạng thái game/Lab; các thao tác điểm cao có I/O tệp.
- Các bước: Xóa trạng thái phím ASCII khi nhả.
- Điều kiện: Dữ liệu theo struct đã định nghĩa; gọi trong luồng chính, không dùng đa luồng.
- Nơi gọi: specialUp (main.cpp).
- Ví dụ gọi thực tế: `if(key==GLUT_KEY_LEFT) keyboardUp('a',x,y); if(key==GLUT_KEY_RIGHT) keyboardUp('d',x,y);`

## main — main.cpp:304

```cpp
int main(int argc,char** argv);
```

- Mục đích: Điểm vào chương trình hoặc bộ kiểm thử; xem tệp nguồn tương ứng.
- Vị trí: dòng 304–358.
- Tham số `int argc`: Số đối số dòng lệnh.
- Tham số `char** argv`: Mảng chuỗi đối số.
- Biến quan trọng: `index`, `group`; xem các phép gán và vòng lặp trong thân hàm.
- Trả về: int là kết quả biểu thức hoặc dữ liệu dựng.
- Tác động phụ: Có thể ghi framebuffer màu/độ sâu. Không sửa trạng thái toàn cục; một số hàm sửa tham chiếu được đánh dấu ở cú pháp.
- Các bước: Điểm vào chương trình hoặc bộ kiểm thử; xem tệp nguồn tương ứng.
- Điều kiện: Dữ liệu theo struct đã định nghĩa; gọi trong luồng chính, không dùng đa luồng.
- Nơi gọi: Được gọi qua khởi tạo, callback hoặc điểm vào hệ điều hành.
- Ví dụ gọi thực tế: `int main() {`

## reshape — main.cpp:103

```cpp
void reshape(int width,int height);
```

- Mục đích: Ghi kích thước cửa sổ và cập nhật viewport.
- Vị trí: dòng 103–108.
- Tham số `int width`: Chiều rộng ảnh/panel, pixel dương.
- Tham số `int height`: Chiều cao trụ/nón hoặc ảnh/panel, theo ngữ cảnh.
- Biến quan trọng: Không có biến cục bộ riêng; tính trực tiếp từ tham số; xem các phép gán và vòng lặp trong thân hàm.
- Trả về: Không trả giá trị.
- Tác động phụ: Có thể sửa tham chiếu hoặc thành viên của đối tượng, xem các phép gán.
- Các bước: Ghi kích thước cửa sổ và cập nhật viewport.
- Điều kiện: Dữ liệu theo struct đã định nghĩa; gọi trong luồng chính, không dùng đa luồng.
- Nơi gọi: Được gọi qua khởi tạo, callback hoặc điểm vào hệ điều hành.
- Ví dụ gọi thực tế: Khởi động chương trình/target chứa hàm để callback hoặc constructor được gọi.

## special — main.cpp:236

```cpp
void special(int key,int x,int y);
```

- Mục đích: Ánh xạ phím mũi tên sang WASD.
- Vị trí: dòng 236–266.
- Tham số `int key`: Mã phím ASCII hoặc phím đặc biệt GLUT.
- Tham số `int x`: Hoành độ pixel hoặc điểm xét, theo không gian hàm gọi.
- Tham số `int y`: Tung độ pixel hoặc điểm xét, theo không gian hàm gọi.
- Biến quan trọng: Không có biến cục bộ riêng; tính trực tiếp từ tham số; xem các phép gán và vòng lặp trong thân hàm.
- Trả về: Không trả giá trị.
- Tác động phụ: Có thể sửa tham chiếu hoặc thành viên của đối tượng, xem các phép gán.
- Các bước: Ánh xạ phím mũi tên sang WASD.
- Điều kiện: Dữ liệu theo struct đã định nghĩa; gọi trong luồng chính, không dùng đa luồng.
- Nơi gọi: Được gọi qua khởi tạo, callback hoặc điểm vào hệ điều hành.
- Ví dụ gọi thực tế: Khởi động chương trình/target chứa hàm để callback hoặc constructor được gọi.

## specialUp — main.cpp:267

```cpp
void specialUp(int key,int x,int y);
```

- Mục đích: Ánh xạ sự kiện nhả mũi tên.
- Vị trí: dòng 267–285.
- Tham số `int key`: Mã phím ASCII hoặc phím đặc biệt GLUT.
- Tham số `int x`: Hoành độ pixel hoặc điểm xét, theo không gian hàm gọi.
- Tham số `int y`: Tung độ pixel hoặc điểm xét, theo không gian hàm gọi.
- Biến quan trọng: Không có biến cục bộ riêng; tính trực tiếp từ tham số; xem các phép gán và vòng lặp trong thân hàm.
- Trả về: Không trả giá trị.
- Tác động phụ: Có thể sửa tham chiếu hoặc thành viên của đối tượng, xem các phép gán.
- Các bước: Ánh xạ sự kiện nhả mũi tên.
- Điều kiện: Dữ liệu theo struct đã định nghĩa; gọi trong luồng chính, không dùng đa luồng.
- Nơi gọi: Được gọi qua khởi tạo, callback hoặc điểm vào hệ điều hành.
- Ví dụ gọi thực tế: Khởi động chương trình/target chứa hàm để callback hoặc constructor được gọi.

## timer — main.cpp:286

```cpp
void timer(int);
```

- Mục đích: Đo dt/fps, cập nhật hoạt họa/game và lên lịch callback kế tiếp.
- Vị trí: dòng 286–303.
- Tham số `int`: Đầu vào theo tên biến; xem lời gọi ví dụ trong mã nguồn..
- Biến quan trọng: `dt`; xem các phép gán và vòng lặp trong thân hàm.
- Trả về: Không trả giá trị.
- Tác động phụ: Thay đổi trạng thái game/Lab; các thao tác điểm cao có I/O tệp.
- Các bước: Đo dt/fps, cập nhật hoạt họa/game và lên lịch callback kế tiếp.
- Điều kiện: Dữ liệu theo struct đã định nghĩa; gọi trong luồng chính, không dùng đa luồng.
- Nơi gọi: Được gọi qua khởi tạo, callback hoặc điểm vào hệ điều hành.
- Ví dụ gọi thực tế: Khởi động chương trình/target chứa hàm để callback hoặc constructor được gọi.

## check — tests/test_algorithms.cpp:6

```cpp
void check(bool condition,const std::string& name);
```

- Mục đích: Tăng số kiểm tra và ném lỗi nếu điều kiện sai.
- Vị trí: dòng 6–13.
- Tham số `bool condition`: Điều kiện kiểm thử phải đúng.
- Tham số `const std::string& name`: Tên kiểm thử để báo khi lỗi.
- Biến quan trọng: Không có biến cục bộ riêng; tính trực tiếp từ tham số; xem các phép gán và vòng lặp trong thân hàm.
- Trả về: Không trả giá trị.
- Tác động phụ: Có thể sửa tham chiếu hoặc thành viên của đối tượng, xem các phép gán.
- Các bước: Tăng số kiểm tra và ném lỗi nếu điều kiện sai.
- Điều kiện: Dữ liệu theo struct đã định nghĩa; gọi trong luồng chính, không dùng đa luồng.
- Nơi gọi: test2D (tests/test_algorithms.cpp); test3DAndCurves (tests/test_algorithms.cpp); testRendererAndGame (tests/test_algorithms.cpp).
- Ví dụ gọi thực tế: `check(countPixels(first,white)==std::max(std::abs(dx),std::abs(dy))+1,"line pixel count incl point");`

## countPixels — tests/test_algorithms.cpp:22

```cpp
int countPixels(const FrameBuffer& image,Color color);
```

- Mục đích: Đếm pixel trùng RGB.
- Vị trí: dòng 22–33.
- Tham số `const FrameBuffer& image`: Framebuffer đích; tọa độ pixel, gốc trên trái; bị ghi màu/độ sâu.
- Tham số `Color color`: Màu RGB 0..255 mỗi kênh.
- Biến quan trọng: `count`; xem các phép gán và vòng lặp trong thân hàm.
- Trả về: int là kết quả biểu thức hoặc dữ liệu dựng.
- Tác động phụ: Có thể ghi framebuffer màu/độ sâu. Không sửa trạng thái toàn cục; một số hàm sửa tham chiếu được đánh dấu ở cú pháp.
- Các bước: Đếm pixel trùng RGB.
- Điều kiện: Dữ liệu theo struct đã định nghĩa; gọi trong luồng chính, không dùng đa luồng.
- Nơi gọi: test2D (tests/test_algorithms.cpp); testRendererAndGame (tests/test_algorithms.cpp).
- Ví dụ gọi thực tế: `check(countPixels(first,white)==std::max(std::abs(dx),std::abs(dy))+1,"line pixel count incl point");`

## main — tests/test_algorithms.cpp:402

```cpp
int main();
```

- Mục đích: Điểm vào chương trình hoặc bộ kiểm thử; xem tệp nguồn tương ứng.
- Vị trí: dòng 402–417.
- Tham số: không; dùng các thành viên struct hoặc trạng thái callback được nêu trong thân hàm.
- Biến quan trọng: Không có biến cục bộ riêng; tính trực tiếp từ tham số; xem các phép gán và vòng lặp trong thân hàm.
- Trả về: int là kết quả biểu thức hoặc dữ liệu dựng.
- Tác động phụ: Không sửa trạng thái toàn cục; một số hàm sửa tham chiếu được đánh dấu ở cú pháp.
- Các bước: Điểm vào chương trình hoặc bộ kiểm thử; xem tệp nguồn tương ứng.
- Điều kiện: Dữ liệu theo struct đã định nghĩa; gọi trong luồng chính, không dùng đa luồng.
- Nơi gọi: Được gọi qua khởi tạo, callback hoặc điểm vào hệ điều hành.
- Ví dụ gọi thực tế: `int main(int argc,char** argv) {`

## near — tests/test_algorithms.cpp:14

```cpp
bool near(double first,double second,double tolerance=1e-6);
```

- Mục đích: So hai số thực theo sai số tuyệt đối.
- Vị trí: dòng 14–17.
- Tham số `double first`: Toán hạng/điểm đầu; với ma trận là biến đổi thực hiện trước.
- Tham số `double second`: Toán hạng/điểm thứ hai; với ma trận là biến đổi thực hiện sau.
- Tham số `double tolerance=1e-6`: Ngưỡng sai số tuyệt đối, mặc định 1e-6.
- Biến quan trọng: `tolerance`; xem các phép gán và vòng lặp trong thân hàm.
- Trả về: bool: true khi điều kiện/kiểm tra thành công; false khi từ chối.
- Tác động phụ: Không sửa trạng thái toàn cục; một số hàm sửa tham chiếu được đánh dấu ở cú pháp.
- Các bước: So hai số thực theo sai số tuyệt đối.
- Điều kiện: Dữ liệu theo struct đã định nghĩa; gọi trong luồng chính, không dùng đa luồng.
- Nơi gọi: nearPoint (tests/test_algorithms.cpp); test2D (tests/test_algorithms.cpp); test3DAndCurves (tests/test_algorithms.cpp); testRendererAndGame (tests/test_algorithms.cpp).
- Ví dụ gọi thực tế: `bool nearPoint(Point3D first,Point3D second) { return near(first.x,second.x)&&near(first.y,second.y)&&near(first.z,second.z); }`

## nearPoint — tests/test_algorithms.cpp:18

```cpp
bool nearPoint(Point3D first,Point3D second);
```

- Mục đích: So ba thành phần điểm bằng near.
- Vị trí: dòng 18–21.
- Tham số `Point3D first`: Toán hạng/điểm đầu; với ma trận là biến đổi thực hiện trước.
- Tham số `Point3D second`: Toán hạng/điểm thứ hai; với ma trận là biến đổi thực hiện sau.
- Biến quan trọng: Không có biến cục bộ riêng; tính trực tiếp từ tham số; xem các phép gán và vòng lặp trong thân hàm.
- Trả về: bool: true khi điều kiện/kiểm tra thành công; false khi từ chối.
- Tác động phụ: Không sửa trạng thái toàn cục; một số hàm sửa tham chiếu được đánh dấu ở cú pháp.
- Các bước: So ba thành phần điểm bằng near.
- Điều kiện: Dữ liệu theo struct đã định nghĩa; gọi trong luồng chính, không dùng đa luồng.
- Nơi gọi: test3DAndCurves (tests/test_algorithms.cpp).
- Ví dụ gọi thực tế: `check(nearPoint(transform3D(point,identity3D()),point),"identity");`

## test2D — tests/test_algorithms.cpp:45

```cpp
void test2D();
```

- Mục đích: Kiểm thử raster, clipping, fill và ma trận 2D.
- Vị trí: dòng 45–149.
- Tham số: không; dùng các thành viên struct hoặc trạng thái callback được nêu trong thân hàm.
- Biến quan trọng: `white`, `dx`, `dy`, `y`, `x`, `index`, `first`, `accepted`, `point`; xem các phép gán và vòng lặp trong thân hàm.
- Trả về: Không trả giá trị.
- Tác động phụ: Có thể ghi framebuffer màu/độ sâu. Có thể sửa tham chiếu hoặc thành viên của đối tượng, xem các phép gán.
- Các bước: Kiểm thử raster, clipping, fill và ma trận 2D.
- Điều kiện: Dữ liệu theo struct đã định nghĩa; gọi trong luồng chính, không dùng đa luồng.
- Nơi gọi: main (tests/test_algorithms.cpp).
- Ví dụ gọi thực tế: `try { test2D(); test3DAndCurves(); testRendererAndGame(); std::cout<<"PASS "<<checks<<" checks\n"; return 0; }`

## test3DAndCurves — tests/test_algorithms.cpp:150

```cpp
void test3DAndCurves();
```

- Mục đích: Kiểm thử ma trận, camera, chiếu, Bézier và mặt tham số.
- Vị trí: dòng 150–200.
- Tham số: không; dùng các thành viên struct hoặc trạng thái callback được nêu trong thân hàm.
- Biến quan trọng: `point`, `combined`, `sample`, `sphere`, `vertex`, `normal`; xem các phép gán và vòng lặp trong thân hàm.
- Trả về: Không trả giá trị.
- Tác động phụ: Có thể sửa tham chiếu hoặc thành viên của đối tượng, xem các phép gán.
- Các bước: Kiểm thử ma trận, camera, chiếu, Bézier và mặt tham số.
- Điều kiện: Dữ liệu theo struct đã định nghĩa; gọi trong luồng chính, không dùng đa luồng.
- Nơi gọi: main (tests/test_algorithms.cpp).
- Ví dụ gọi thực tế: `try { test2D(); test3DAndCurves(); testRendererAndGame(); std::cout<<"PASS "<<checks<<" checks\n"; return 0; }`

## testFace — tests/test_algorithms.cpp:34

```cpp
RenderFace testFace(double firstDepth,double secondDepth,double thirdDepth,Color color);
```

- Mục đích: Tạo tam giác chuẩn trong ảnh 64×64 với ba độ sâu.
- Vị trí: dòng 34–44.
- Tham số `double firstDepth`: Độ sâu tại đỉnh 0.
- Tham số `double secondDepth`: Độ sâu tại đỉnh 1.
- Tham số `double thirdDepth`: Độ sâu tại đỉnh 2.
- Tham số `Color color`: Màu RGB 0..255 mỗi kênh.
- Biến quan trọng: `face`; xem các phép gán và vòng lặp trong thân hàm.
- Trả về: RenderFace là kết quả biểu thức hoặc dữ liệu dựng.
- Tác động phụ: Không sửa trạng thái toàn cục; một số hàm sửa tham chiếu được đánh dấu ở cú pháp.
- Các bước: Tạo tam giác chuẩn trong ảnh 64×64 với ba độ sâu.
- Điều kiện: Dữ liệu theo struct đã định nghĩa; gọi trong luồng chính, không dùng đa luồng.
- Nơi gọi: testRendererAndGame (tests/test_algorithms.cpp).
- Ví dụ gọi thực tế: `RenderFace far=testFace(6,6,6,blue),close=testFace(2,2,2,red);`

## testRendererAndGame — tests/test_algorithms.cpp:201

```cpp
void testRendererAndGame();
```

- Mục đích: Kiểm thử visibility, shading, near clip, collision và state machine.
- Vị trí: dòng 201–401.
- Tham số: không; dùng các thành viên struct hoặc trạng thái callback được nêu trong thân hàm.
- Biến quan trọng: `red`, `far`, `crossing`, `differences`, `degenerate`; xem các phép gán và vòng lặp trong thân hàm.
- Trả về: Không trả giá trị.
- Tác động phụ: Có thể ghi framebuffer màu/độ sâu. Có thể sửa tham chiếu hoặc thành viên của đối tượng, xem các phép gán.
- Các bước: Kiểm thử visibility, shading, near clip, collision và state machine.
- Điều kiện: Dữ liệu theo struct đã định nghĩa; gọi trong luồng chính, không dùng đa luồng.
- Nơi gọi: main (tests/test_algorithms.cpp).
- Ví dụ gọi thực tế: `try { test2D(); test3DAndCurves(); testRendererAndGame(); std::cout<<"PASS "<<checks<<" checks\n"; return 0; }`


