#include <SoftwareSerial.h>

// Khai báo chân
const int turbidityPin = A0;
const int pHPin = A1;

// Khai báo Serial phụ để gửi sang ESP32 (RX=2, TX=3)
SoftwareSerial espSerial(2, 3); 

// Cấu hình chuẩn độ đục
const float voltageClear = 3.73; 
const float voltageBlocked = 0.14; 

void setup() {
  Serial.begin(9600);      // Xem trên máy tính
  espSerial.begin(9600);   // Gửi sang ESP32
  Serial.println("Arduino dang thu thap du lieu...");
}

void loop() {
  // 1. Lọc nhiễu và đọc Độ đục
  long sumTurb = 0;
  long sumPH = 0;
  for(int i = 0; i < 100; i++) {
    sumTurb += analogRead(turbidityPin);
    sumPH += analogRead(pHPin);
    delay(1);
  }
  
  float vTurb = (sumTurb / 100.0) * (5.0 / 1023.0);
  float vPH = (sumPH / 100.0) * (5.0 / 1023.0);

  // 2. Tính phần trăm độ đục
  float turbidityPercent = 0;
  if (vTurb >= voltageClear) turbidityPercent = 0.0;
  else if (vTurb <= voltageBlocked) turbidityPercent = 100.0;
  else turbidityPercent = 100.0 - ((vTurb - voltageBlocked) / (voltageClear - voltageBlocked) * 100.0);

  // 3. Xử lý giá trị pH (Fix cứng do lỗi phần cứng)
  float pHValue = 3.5 * vPH;
  // 4. Đóng gói dữ liệu thành chuỗi: "pH,Độ_Đục" (VD: "7.00,45.50")
  String dataPacket = String(pHValue) + "," + String(turbidityPercent);
  
  // Gửi đi
  Serial.println("Gui: " + dataPacket);
  espSerial.println(dataPacket);

  delay(2000); // 2 giây gửi 1 lần
}