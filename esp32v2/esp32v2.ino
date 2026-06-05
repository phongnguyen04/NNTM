#include <WiFi.h>
#include <Firebase_ESP_Client.h>

// Bắt buộc phải có 2 thư viện phụ trợ này
#include "addons/TokenHelper.h"
#include "addons/RTDBHelper.h"

// 1. CẤU HÌNH WIFI VÀ FIREBASE
const char* ssid = "HH";
const char* password = "2004191223";

// ĐÃ ĐIỀN API KEY CỦA BẠN VÀO ĐÂY:
#define API_KEY "AIzaSyDWA7tenTlTzf3BGgzO7oAmW6V2TUjNV7M" 

// BẠN CẦN LẤY NỐT ĐƯỜNG LINK DATABASE VÀ DÁN VÀO DƯỚI NÀY:
#define DATABASE_URL "https://doan-iot-nuoc-default-rtdb.asia-southeast1.firebasedatabase.app" 

// 2. KHAI BÁO CÁC ĐỐI TƯỢNG FIREBASE VÀ CHÂN CẮM
FirebaseData fbdo;
FirebaseAuth auth;
FirebaseConfig config;

const int relayPin = 23; 
const float NGUONG_DO_DUC = 50.0; 

float currentPH = 0.0;
float currentTurbidity = 0.0;

void setup() {
  Serial.begin(115200); 
  Serial2.begin(9600, SERIAL_8N1, 16, 17); // Kết nối với Arduino
  
  pinMode(relayPin, OUTPUT);
  digitalWrite(relayPin, LOW); 

  // Kết nối WiFi
  Serial.print("Dang ket noi WiFi...");
  WiFi.begin(ssid, password);
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println("\nWiFi ket noi thanh cong!");

  // Cấu hình Firebase
  Serial.printf("Dang ket noi Firebase...\n");
  config.api_key = API_KEY;
  config.database_url = DATABASE_URL;

  // Bật chế độ tự động đăng nhập ẩn danh (Test mode)
  if (Firebase.signUp(&config, &auth, "", "")) {
    Serial.println("Xac thuc Firebase thanh cong");
  } else {
    Serial.printf("Loi xac thuc Firebase: %s\n", config.signer.signupError.message.c_str());
  }

  // Khởi tạo kết nối Firebase
  Firebase.begin(&config, &auth);
  Firebase.reconnectWiFi(true);
}

void loop() {
  // Lắng nghe dữ liệu từ Arduino
  if (Serial2.available() > 0) {
    String incomingData = Serial2.readStringUntil('\n');
    incomingData.trim(); 
    
    int commaIndex = incomingData.indexOf(',');
    if (commaIndex > 0) {
      String phString = incomingData.substring(0, commaIndex);
      String turbString = incomingData.substring(commaIndex + 1);
      
      currentPH = phString.toFloat();
      currentTurbidity = turbString.toFloat();
      
      Serial.print("Da nhan tu Arduino -> pH: ");
      Serial.print(currentPH);
      Serial.print(" | Do duc: ");
      Serial.print(currentTurbidity);
      Serial.println("%");

      // Logic điều khiển máy bơm
      int trangThaiBom = 0; // 0 là Tắt, 1 là Bật
      if (currentTurbidity > NGUONG_DO_DUC) {
        digitalWrite(relayPin, HIGH); 
        trangThaiBom = 1;
        Serial.println("--> CANH BAO: Nuoc duc! Da bat may bom.");
      } else {
        digitalWrite(relayPin, LOW);  
        trangThaiBom = 0;
      }

      // ĐẨY DỮ LIỆU LÊN FIREBASE
      if (Firebase.ready()) {
        Firebase.RTDB.setFloat(&fbdo, "/ThongSo/pH", currentPH);
        Firebase.RTDB.setFloat(&fbdo, "/ThongSo/DoDuc", currentTurbidity);
        Firebase.RTDB.setInt(&fbdo, "/ThongSo/MayBom", trangThaiBom);
        Serial.println("--> Đã đẩy dữ liệu lên Firebase thành công!");
      }
    }
  }
}