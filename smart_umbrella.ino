#include <WiFi.h>
#include <HTTPClient.h>
#include <WiFiClientSecure.h>
#include <UniversalTelegramBot.h>
#include <ArduinoJson.h>
#include "BluetoothSerial.h"
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include "secrets.h"

// ---------------- OLED ----------------
#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1);

// --- Your Details ---
const char* ssid = WIFI_SSID;
const char* password = WIFI_PASSWORD;
const char* BOT_TOKEN = TELEGRAM_BOT_TOKEN;
const char* CHAT_ID = TELEGRAM_CHAT_ID;
String OPENWEATHER_API_KEY = OPENWEATHER_API_KEY;
String LAT = LATITUDE;
String LON = LONGITUDE;

WiFiClientSecure secured_client;
UniversalTelegramBot bot(BOT_TOKEN, secured_client);
BluetoothSerial SerialBT;
DynamicJsonDocument doc(16384);
volatile bool triggerAlert = false;
bool rainForecastForToday = false;

void updateDisplay(const String &btStatus) {
  display.clearDisplay();
  display.setTextSize(1);
  display.setTextColor(SSD1306_WHITE);
  display.setCursor(0, 0);
  display.println("Smart Umbrella");
  display.setCursor(0, 18);
  display.print("Bluetooth: ");
  display.println(btStatus);
  display.setCursor(0, 36);
  if (rainForecastForToday) {
    display.println("Weather: RAIN");
  } else {
    display.println("Weather: NO RAIN");
  }
  display.display();
}

void bt_callback(esp_spp_cb_event_t event, esp_spp_cb_param_t *param) {
  if (event == ESP_SPP_CLOSE_EVT) {
    Serial.println("Bluetooth Disconnected");
    triggerAlert = true;
    updateDisplay("Disconnected");
  } else if (event == ESP_SPP_SRV_OPEN_EVT) {
    Serial.println("Bluetooth Connected");
    updateDisplay("Connected");
  }
}

void setup() {
  Serial.begin(115200);
  Serial.println("Booting Smart Umbrella...");

  if (!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    Serial.println("OLED not found");
    while (true) {
      delay(1000);
    }
  }

  display.clearDisplay();
  display.setTextSize(1);
  display.setTextColor(SSD1306_WHITE);
  display.setCursor(0, 0);
  display.println("Starting...");
  display.display();
  delay(1200);

  SerialBT.begin("Smart_Umbrella");
  SerialBT.register_callback(bt_callback);

  WiFi.mode(WIFI_STA);
  WiFi.begin(ssid, password);

  display.clearDisplay();
  display.setCursor(0, 0);
  display.println("Connecting WiFi...");
  display.display();

  unsigned long wifiStart = millis();
  while (WiFi.status() != WL_CONNECTED) {
    if (millis() - wifiStart > 20000) {
      Serial.println("WiFi connection timeout. Check ssid/password.");
      display.clearDisplay();
      display.setCursor(0, 0);
      display.println("WiFi timeout");
      display.display();
      while (true) {
        delay(1000);
      }
    }
    delay(500);
    Serial.print(".");
  }

  Serial.println("WiFi Connected");
  secured_client.setInsecure();

  String url = "https://api.openweathermap.org/data/2.5/forecast?lat=" + LAT + "&lon=" + LON + "&units=metric&appid=" + OPENWEATHER_API_KEY;
  HTTPClient http;
  http.begin(url);
  int httpCode = http.GET();
  if (httpCode == HTTP_CODE_OK) {
    DeserializationError error = deserializeJson(doc, http.getString());
    if (!error) {
      for (int i = 0; i < 8; i++) {
        int weatherId = doc["list"][i]["weather"][0]["id"];
        if (weatherId >= 200 && weatherId < 600) {
          rainForecastForToday = true;
          break;
        }
      }
    }
  }
  http.end();

  updateDisplay("Waiting...");
}

void loop() {
  if (triggerAlert) {
    if (rainForecastForToday) {
      String msg = "🚶‍♂️☔ You forgot your umbrella! Rain forecasted today.";
      bot.sendMessage(CHAT_ID, msg, "");
    }
    triggerAlert = false;
  }
  delay(200);
}
