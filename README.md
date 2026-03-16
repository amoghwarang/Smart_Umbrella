# Smart Umbrella ESP32

This is a full ESP32 project that checks OpenWeather rain forecast, monitors Bluetooth connection, and sends Telegram alerts when the umbrella is left behind.

## ✅ Included Files
- `smart_umbrella.ino` — main Arduino sketch
- `secrets.h` — credentials and API keys (replace placeholders before use)
- `platformio.ini` — PlatformIO build configuration for ESP32
- `.gitignore` — ignores build artifacts and `secrets.h`

## 🔧 Hardware
- ESP32 dev board
- SSD1306 OLED (I2C address 0x3C)
- Bluetooth phone pairing

## 📦 Software Dependencies
- ESP32 Arduino core
- WiFi
- HTTPClient
- WiFiClientSecure
- UniversalTelegramBot
- ArduinoJson
- BluetoothSerial
- Adafruit GFX
- Adafruit SSD1306

## 🚀 Setup (PlatformIO)
1. Install [PlatformIO](https://platformio.org/install) in VS Code.
2. Open this folder in VS Code.
3. In `secrets.h`, replace placeholder values:
   - `WIFI_SSID`, `WIFI_PASSWORD`
   - `TELEGRAM_BOT_TOKEN`, `TELEGRAM_CHAT_ID`
   - `OPENWEATHER_API_KEY`, `LATITUDE`, `LONGITUDE`
4. Build and upload to your ESP32 using PlatformIO.

## 🚀 Setup (Arduino IDE)
1. Install ESP32 board support in Arduino IDE.
2. Install libraries from Library Manager:
   - `UniversalTelegramBot`
   - `ArduinoJson`
   - `Adafruit SSD1306`
   - `Adafruit GFX` (if not already)
3. Copy `smart_umbrella.ino` and `secrets.h` to Arduino sketch folder.
4. Open `smart_umbrella.ino`, select ESP32 board, and upload.

## 🧠 How It Works
1. On startup, OLED shows status and connects to WiFi.
2. It fetches 5-day forecast from OpenWeather API and checks next 8 entries for rain.
3. It runs Bluetooth server (`Smart_Umbrella`).
4. On Bluetooth disconnect event, if rain forecast is true, it sends a Telegram message.

## 🔐 Important
- Never commit real credentials or API keys.
- Keep `secrets.h` private and never push it to GitHub.

## 🛠️ Troubleshooting
- If WiFi fails to connect, verify SSID/password in `secrets.h`.
- If Telegram fails, verify bot token and chat ID.
- If forecasts fail, verify OpenWeather API key and coordinates.

## 📁 GitHub Upload
This repo is already pushed to: https://github.com/amoghwarang/Smart_Umbrella

## 🔗 More Projects
- [Play](https://github.com/amoghwarang/play)
- [Pro](https://github.com/amoghwarang/pro)
- [PS](https://github.com/amoghwarang/ps)
- [Paysa](https://github.com/amoghwarang/paysa)

## License
MIT

