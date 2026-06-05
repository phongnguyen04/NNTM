# HỆ THỐNG GIÁM SÁT CHẤT LƯỢNG NƯỚC VÀ ĐIỀU KHIỂN LỌC TỰ ĐỘNG QUA NỀN TẢNG ĐÁM MÂY CLOUD IoT

**ĐỒ ÁN TỐT NGHIỆP NĂM 2026**
* **Sinh viên thực hiện:** Nguyễn Hải Phong
* **Ngành:** Kỹ thuật Điện tử - Viễn thông / Hệ thống Nhúng & IoT

---

## 📝 Tổng quan đề tài

Dự án nghiên cứu và phát triển **Hệ thống Giám sát Chất lượng Nước và Điều khiển Lọc Tự động qua Đám mây Cloud IoT** nhằm giải quyết nhu cầu cấp thiết về việc tự động hóa giám sát các chỉ số ô nhiễm nguồn nước mặt và nước sinh hoạt. 

Hệ thống cho phép:
1. **Thu thập dữ liệu thời gian thực:** Đo đạc liên tục các chỉ số vật lý (Độ đục - Turbidity) và hóa học (Độ pH) của nước thông qua các cảm biến chuyên dụng.
2. **Điều khiển tự động hóa (Local Automation):** Tự động đóng ngắt Relay để kích hoạt máy bơm lọc nước tuần hoàn khi phát hiện độ đục vượt ngưỡng an toàn ($> 50\%$).
3. **Giám sát trực tuyến qua Đám mây (Cloud IoT):** Đồng bộ hóa toàn bộ thông số lên cơ sở dữ liệu **Firebase Realtime Database** với độ trễ cực thấp ($< 500\text{ ms}$).
4. **Trực quan hóa dữ liệu (Dashboard):** Giao diện Web cao cấp, tương thích đa nền tảng (Responsive), hiển thị đồ thị động, bảng nhật ký sự kiện và cho phép xuất báo cáo định dạng Excel (CSV) chuẩn mã hóa UTF-8 BOM chống lỗi font tiếng Việt.

---

## 🏗️ Sơ đồ kiến trúc & Thành phần hệ thống

Hệ thống được thiết kế theo mô hình phân tầng IoT tiêu chuẩn bao gồm các thành phần sau:

### 1. Kiến trúc phần cứng (Hardware Layer)
* **Vi điều khiển chính (Arduino Uno R3):** 
  * Đóng vai trò là bộ tiền xử lý tín hiệu tại biên (Edge Processing).
  * Thực hiện đọc tín hiệu tương tự (Analog) từ cảm biến pH và độ đục, áp dụng bộ lọc trung bình động (Moving Average Filter) 100 mẫu để triệt tiêu nhiễu gai.
  * Truyền dữ liệu dạng chuỗi phân tách qua giao tiếp UART Serial tới ESP32.
* **Vi điều khiển truyền thông (ESP32 Dev Module):**
  * Đóng vai trò Gateway kết nối mạng Internet qua chip WiFi tích hợp.
  * Nhận dữ liệu từ Arduino, phân tách dữ liệu và đồng bộ hóa lên Firebase Realtime Database.
  * Đảm nhận logic điều khiển trực tiếp Module Relay để bật/tắt máy bơm dựa trên ngưỡng cài đặt.
* **Cảm biến độ đục (SEN0189):** Đo lượng hạt lơ lửng trong nước bằng nguyên lý quang học phát-thu hồng ngoại, dải điện áp ngõ ra $0.14\text{ V}$ (đục $100\%$) đến $3.73\text{ V}$ (sạch $0\%$).
* **Cảm biến pH (Module pH-4502C):** Sử dụng điện cực thủy tinh nhạy với ion $H^+$, khuếch đại điện thế Nernst ra dải analog $0\text{ - }5\text{ V}$.
* **Module Relay 5V Optocoupler:** Cách ly quang bảo vệ vi điều khiển, dùng để đóng ngắt mạch động lực cấp nguồn cho máy bơm.
* **Máy bơm chìm mini DC (5V/12V):** Thực hiện tuần hoàn nước qua bộ lọc cơ học.

### 2. Công nghệ phần mềm (Software Layer)
* **Firebase Realtime Database:** Cơ sở dữ liệu NoSQL đám mây của Google, đồng bộ dữ liệu thời gian thực qua giao thức WebSockets.
* **Tailwind CSS (v3 CDN):** Framework thiết kế giao diện web theo cơ chế *utility-first* giúp xây dựng Dashboard phong cách Glassmorphism sang trọng, tương thích hoàn toàn trên Desktop & Mobile.
* **Chart.js:** Thư viện vẽ biểu đồ động, hiển thị đồng thời hai trục Y (Dual Y-Axis) cho Độ đục và pH.
* **Netlify Hosting:** Nền tảng phân phối mã nguồn giao diện tĩnh toàn cầu, hỗ trợ HTTPS bảo mật cao.

---

## 🔧 Hướng dẫn cài đặt và vận hành

### 1. Sơ đồ đấu nối chân phần cứng (Pin Mapping)

#### A. Kết nối cảm biến với Arduino Uno R3
| Thiết bị đầu vào | Chân cảm biến | Chân Arduino Uno R3 | Mô tả |
| :--- | :---: | :---: | :--- |
| **Cảm biến Độ đục (SEN0189)** | Out (Analog) | **A0** | Đọc điện áp độ đục |
| | VCC / GND | 5V / GND | Cấp nguồn nuôi cảm biến |
| **Cảm biến pH (pH-4502C)** | Po (Analog) | **A1** | Đọc điện áp pH |
| | VCC / GND | 5V / GND | Cấp nguồn nuôi mạch khuếch đại |

#### B. Kết nối UART giữa Arduino Uno R3 và ESP32 Dev Module
*Để đảm bảo an toàn cho ESP32 (hoạt động ở mức logic 3.3V) khi nhận tín hiệu từ Arduino (mức logic 5V), chân truyền cần qua cầu phân áp:*
* **Chân 3 (TX - SoftwareSerial) của Arduino** $\rightarrow$ Qua cầu phân áp (Điện trở $1\text{ k}\Omega$ nối tiếp và $2\text{ k}\Omega$ nối đất) $\rightarrow$ **GPIO 16 (RX2) của ESP32**.
* **GPIO 17 (TX2) của ESP32** $\rightarrow$ Kết nối trực tiếp $\rightarrow$ **Chân 2 (RX - SoftwareSerial) của Arduino**.
* **GND của Arduino** $\rightarrow$ Kết nối trực tiếp $\rightarrow$ **GND của ESP32** (Chung Ground tham chiếu).

#### C. Kết nối điều khiển Máy bơm qua Relay từ ESP32
| Thiết bị đầu ra | Chân Relay | Chân ESP32 / Nguồn | Mô tả |
| :--- | :---: | :---: | :--- |
| **Module Relay 5V** | IN | **GPIO 23** | Tín hiệu kích đóng/ngắt relay |
| | VCC / GND | 5V / GND | Nguồn nuôi relay |
| | COM | Cực dương (+) Nguồn ngoài | Cắt nguồn dương của máy bơm |
| | NO (Normally Open) | Cực dương (+) Máy bơm | Tiếp điểm thường mở |
| **Máy bơm mini DC** | Cực âm (-) | Cực âm (-) Nguồn ngoài | Nối trực tiếp |

---

### 2. Cấu hình Firmware cho ESP32 (`esp32v2.ino`)

Trước khi nạp code cho ESP32, hãy mở file [esp32v2.ino](file:///d:/NNTM/esp32v2/esp32v2.ino) và cập nhật các thông số mạng WiFi cùng khóa API Firebase tương ứng của bạn:

```cpp
// 1. CẤU HÌNH WIFI
const char* ssid = "TÊN_WIFI_CỦA_BẠN";
const char* password = "MẬT_KHẨU_WIFI_CỦA_BẠN";

// 2. CẤU HÌNH HỆ THỐNG FIREBASE
#define API_KEY "AIzaSyDWA7tenTlTzf3BGgzO7oAmW6V2TUjNV7M" 
#define DATABASE_URL "https://doan-iot-nuoc-default-rtdb.asia-southeast1.firebasedatabase.app"
```

### 3. Hướng dẫn chạy giao diện Web Dashboard trên Netlify

Do giao diện Web được thiết kế nguyên khối trong file tĩnh [index.html](file:///d:/NNTM/index.html), việc triển khai diễn ra cực kỳ đơn giản và nhanh chóng:
1. Truy cập vào trang chủ [Netlify](https://www.netlify.com/) và đăng nhập tài khoản.
2. Điều hướng đến mục **Netlify Drop** (kéo thả dự án trực tiếp).
3. Kéo toàn bộ thư mục chứa file `index.html` của project này và thả vào vùng nhận file của Netlify.
4. Hệ thống sẽ tự động cấp một URL public (dạng `https://xyz.netlify.app`) hoàn toàn miễn phí. Bạn có thể chia sẻ đường link này để truy cập giám sát từ xa trên điện thoại di động mọi lúc mọi nơi.

---

## 💎 Các tính năng nổi bật trên Web Dashboard

Giao diện giám sát được phát triển tối ưu nhằm mang lại trải nghiệm vận hành cao cấp, bao gồm các công nghệ:

* **Real-time Engine (Không cần F5):** Nhờ cơ chế WebSocket của Firebase JS SDK, mọi biến động dù là nhỏ nhất của độ đục hay pH từ bể chứa sẽ nảy số tức thì trên màn hình trình duyệt với độ trễ cực thấp.
* **Giao diện Cảnh báo Động (Visual Alerting):**
  * Khi nước ở ngưỡng an toàn: Khung trạng thái hiển thị màu xanh Emerald sang trọng báo hiệu `"ĐANG TẮT (NƯỚC ĐẠT CHUẨN)"`.
  * Khi nước bị ô nhiễm/đục vượt ngưỡng ($> 50\%$): Khung trạng thái ngay lập tức chuyển sang màu đỏ Neon, kèm theo biểu tượng cảnh báo nguy hiểm nhấp nháy liên tục (`animate-pulse`), thu hút sự chú ý của người vận hành từ xa.
* **Biểu đồ động trục tung kép (Dual Y-Axis Chart):** Biểu đồ hiển thị đồng thời hai thông số khác đơn vị đo. Đường nét liền màu tím Indigo hiển thị Độ đục ($0 - 100\%$), đường nét đứt màu xanh Teal biểu diễn chỉ số pH ($0 - 14$). Biểu đồ chỉ lưu trữ **20 mốc thời gian gần nhất** nhờ giải thuật tịnh tiến mảng (`.shift()`), giúp giảm tối đa dung lượng RAM tiêu thụ trên các thiết bị di động cấu hình yếu.
* **Bảng nhật ký hệ thống (Activity Log):** Ghi lại thời gian chính xác đến từng giây khi máy bơm bật hoặc tắt kèm theo lý do cụ thể (ví dụ: *"Độ đục giảm xuống 22.4%. Nước an toàn, tắt máy bơm"*). Bảng nhật ký giới hạn hiển thị 15 dòng sự kiện mới nhất.
* **Xuất báo cáo định dạng Excel (CSV) chống lỗi font:** Tích hợp nút **"Xuất Báo Cáo CSV"** tải trực tiếp dữ liệu lịch sử từ bộ nhớ đệm trình duyệt về máy. File CSV được chèn mã ký tự **Byte Order Mark (UTF-8 BOM)** ở đầu chuỗi dữ liệu giúp Microsoft Excel mở lên đọc chuẩn font tiếng Việt có dấu mà không cần qua các bước import trung gian phức tạp.

---

## 🛡️ Cơ chế chịu lỗi hệ thống (Fault-Tolerant)

Trong quá trình vận hành lâu dài ở môi trường nước, đầu dò cảm biến pH (điện cực thủy tinh) rất dễ gặp các sự cố vật lý như: bám bẩn hữu cơ, rò rỉ khớp kết nối BNC hoặc lỏng cáp truyền dẫn. Sự cố này sẽ dẫn tới hiện tượng sụt giảm điện áp đầu ra analog về mức $0\text{ V}$ liên tục.

Hệ thống đã được lập trình giải thuật xử lý ngoại lệ thông minh để giải quyết rủi ro này:

```mermaid
graph TD
    A[Đọc điện áp cảm biến pH] --> B{Điện áp = 0V liên tục > 5 giây?}
    B -- Đúng --> C[Kích hoạt chế độ Cô lập lỗi - Error Isolation]
    B -- Sai --> D[Tính toán pH tuyến tính thông thường]
    C --> E[Gán trạng thái lỗi pH gửi lên Cloud]
    E --> F[Duy trì luồng đọc Độ đục & Điều khiển Máy bơm an toàn]
    D --> G[Gửi dữ liệu pH thực tế lên Cloud]
```

1. **Phát hiện sự cố:** Khi Arduino đọc giá trị điện áp từ cảm biến pH ở chân `A1` và nhận thấy giá trị xấp xỉ $0\text{ V}$ kéo dài liên tục trên 5 giây, hệ thống sẽ xác định đây là lỗi phần cứng kết nối chứ không phải chỉ số pH thật của nước.
2. **Cô lập lỗi (Error Isolation):** Arduino sẽ kích hoạt chế độ cô lập kênh dữ liệu pH, ngưng áp dụng công thức chuyển đổi tuyến tính để tránh đưa ra kết quả pH = 0 (gây sai lệch số liệu phân tích) và gán trạng thái lỗi để truyền lên đám mây hiển thị cảnh báo cho người vận hành.
3. **Bảo vệ luồng chính:** Nhờ thiết kế phân tách biến xử lý, sự cố mất tín hiệu pH hoàn toàn **không ảnh hưởng** đến kênh đo lường độ đục và logic kích hoạt máy bơm lọc nước. Hệ thống vẫn tiếp tục thu thập dữ liệu độ đục, tự động bật máy bơm khi nước đục, và cập nhật bình thường lên Dashboard trực tuyến. Hệ thống vận hành liên tục và an toàn, loại bỏ nguy cơ sập toàn bộ thiết bị (System Crash) do lỗi linh kiện đơn lẻ.
