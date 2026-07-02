#include <M5Unified.h>
#include <FastLED.h>
#include <WiFi.h>
#include <WebServer.h>

// ---- 設定 ----
const char* AP_SSID = "AtomMatrix-Magnet";
const char* AP_PASS = "00000000";      // 8文字以上必須
const int SIG_PIN = 33;                // Grove白線(G33)を使用

// Atom Matrix 内蔵LED
const int MATRIX_LED_PIN = 27;
const int NUM_LEDS = 25;
const int LED_BRIGHTNESS = 20;

CRGB leds[NUM_LEDS];

WebServer server(80);
int currentPWM = 0;

// ブラウザに返すHTML（スライダーUI）
const char* HTML_PAGE = R"rawliteral(
<!DOCTYPE html>
<html>
<head>
  <meta charset="utf-8">
  <meta name="viewport" content="width=device-width, initial-scale=1">
  <style>
    body { font-family: sans-serif; text-align: center; padding: 40px; background:#fff; color:#000; }
    input[type=range] { width: 80%; height: 48px; }
    #val { font-size: 2em; margin: 24px; }
  </style>
</head>
<body>
  <div id="val">0</div>
  <input type="range" min="0" max="255" value="0" id="slider">
  <script>
    const slider = document.getElementById('slider');
    const val = document.getElementById('val');
    slider.addEventListener('input', () => {
      val.textContent = slider.value;
      fetch('/set?value=' + slider.value);
    });
  </script>
</body>
</html>
)rawliteral";

// PWM値: 0 = 青、255 = 赤
void updateMatrixLED(int value) {
    value = constrain(value, 0, 255);
  
    uint8_t red  = value;
    uint8_t blue = 255 - value;
  
    for (int i = 0; i < NUM_LEDS; i++) {
      leds[i] = CRGB(red, 0, blue);
    }
  
    FastLED.show();
  }

void handleRoot() {
  server.send(200, "text/html", HTML_PAGE);
}

void handleSet() {
  if (server.hasArg("value")) {
    currentPWM = server.arg("value").toInt();
    currentPWM = constrain(currentPWM, 0, 255);
    analogWrite(SIG_PIN, currentPWM);
    updateMatrixLED(currentPWM);
  }
  server.send(200, "text/plain", "OK");
}

void setup() {
  auto cfg = M5.config();
  M5.begin(cfg);

  pinMode(SIG_PIN, OUTPUT);
  analogWrite(SIG_PIN, 0);

  // Atom Matrix の5×5 LEDを初期化
  FastLED.addLeds<NEOPIXEL, MATRIX_LED_PIN>(leds, NUM_LEDS);
  FastLED.setBrightness(LED_BRIGHTNESS);
  
  // 初期値 0 は青
  updateMatrixLED(0);

  WiFi.mode(WIFI_AP);
  WiFi.softAP(AP_SSID, AP_PASS);

  IPAddress ip = WiFi.softAPIP();
  Serial.begin(115200);
  Serial.print("AP IP address: ");
  Serial.println(ip); // 通常 192.168.4.1

  server.on("/", handleRoot);
  server.on("/set", handleSet);
  server.begin();
}

void loop() {
  server.handleClient();
}