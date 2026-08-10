#include <WiFi.h>
#include <HTTPClient.h>

// Smart Care - Arduino Nano ESP32 prototype
// V0: Wi-Fi connection + event upload placeholder

const char* WIFI_SSID = "YOUR_WIFI_NAME";
const char* WIFI_PASSWORD = "YOUR_WIFI_PASSWORD";

const char* SERVER_URL = "http://YOUR_COMPUTER_IP:5000/record";

const int BUTTON_PIN = 2;

void uploadEvent(String type, String content) {
  if (WiFi.status() == WL_CONNECTED) {
    HTTPClient http;
    http.begin(SERVER_URL);
    http.addHeader("Content-Type", "application/json");

    String payload = "{\"type\":\"" + type + "\",\"content\":\"" + content + "\"}";

    int response = http.POST(payload);
    Serial.println(response);

    http.end();
  }
}

void setup() {
  Serial.begin(115200);
  pinMode(BUTTON_PIN, INPUT_PULLUP);

  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println("\nWiFi connected");
  Serial.println(WiFi.localIP());
}

void loop() {
  if (digitalRead(BUTTON_PIN) == LOW) {
    uploadEvent("voice_check_in", "User interaction recorded");
    delay(1000);
  }
}
