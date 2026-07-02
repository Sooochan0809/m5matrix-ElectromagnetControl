#include <M5Unified.h>
#include <WiFi.h>
#include <WebServer.h>

// ---- 設定 ----
const char* AP_SSID = "AtomMatrix-Magnet";
const char* AP_PASS = "00000000";      // 8文字以上必須
const int SIG_PIN = 33;                // Grove白線(G32)を使用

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
    body { font-family: sans-serif; text-align: center; padding: 40px; background:#111; color:#eee; }
    input[type=range] { width: 80%; height: 40px; }
    #val { font-size: 2em; margin: 20px; }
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

void handleRoot() {
  server.send(200, "text/html", HTML_PAGE);
}

void handleSet() {
  if (server.hasArg("value")) {
    currentPWM = server.arg("value").toInt();
    currentPWM = constrain(currentPWM, 0, 255);
    analogWrite(SIG_PIN, currentPWM);
  }
  server.send(200, "text/plain", "OK");
}

void setup() {
  auto cfg = M5.config();
  M5.begin(cfg);

  pinMode(SIG_PIN, OUTPUT);
  analogWrite(SIG_PIN, 0);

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