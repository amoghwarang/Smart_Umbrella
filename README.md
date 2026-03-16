# Smart Umbrella ESP32

This project runs on ESP32 to detect Bluetooth disconnect and notify via Telegram, and display rain forecast on an SSD1306 OLED.

## Features
- WiFi connect
- Bluetooth pairing status
- OpenWeather forecast check for rain
- Telegram alert when user disconnects (umbrella left behind)
- OLED status display

## Files
- `smart_umbrella.ino` — main firmware
- `secrets.h` — hidden user configuration (not committed)
- `.gitignore` — ignores generated files and `secrets.h`

## Setup
1. Clone this repo.
2. Copy `secrets.h` and fill in your values:
   - `WIFI_SSID`, `WIFI_PASSWORD`
   - `TELEGRAM_BOT_TOKEN`, `TELEGRAM_CHAT_ID`
   - `OPENWEATHER_API_KEY`, `LATITUDE`, `LONGITUDE`
3. Install Arduino libraries:
   - `WiFi`, `HTTPClient`, `WiFiClientSecure`
   - `UniversalTelegramBot`
   - `ArduinoJson`
   - `BluetoothSerial`
   - `Adafruit GFX`, `Adafruit SSD1306`
4. Open `smart_umbrella.ino` in Arduino IDE or PlatformIO.
5. Select ESP32 board and flash.

## Usage
- Pair phone with Bluetooth name `Smart_Umbrella`.
- If Bluetooth disconnects and rain is forecast, bot sends message.
- OLED displays Bluetooth status and rain/clear forecast.

## Security
Do not commit `secrets.h` to GitHub. It is ignored by `.gitignore`.

## License
MIT
