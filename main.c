#include <WiFi.h>
#include <WebServer.h>

const char* ap_ssid = "ESP32_LED";      // ESP32自己的WiFi名称
const char* ap_password = "12345678";    // WiFi密码（至少8位）

WebServer server(80);
bool ledState = false;
const int ledPin = 2;

void setup() {
  Serial.begin(115200);
  pinMode(ledPin, OUTPUT);
  digitalWrite(ledPin, LOW);
  
  // 创建WiFi热点
  WiFi.softAP(ap_ssid, ap_password);
  Serial.println("WiFi AP 已启动");
  Serial.print("ESP32 IP 地址: ");
  Serial.println(WiFi.softAPIP());  // 默认是 192.168.4.1
  
  server.on("/", handleRoot);
  server.on("/on", handleOn);
  server.on("/off", handleOff);
  server.begin();
  Serial.println("Web 服务器已启动");
}

void loop() {
  server.handleClient();
}

// handleRoot, handleOn, handleOff 函数保持不变...

// ====================== 网页内容 ======================
void handleRoot() {
  String html = R"rawliteral(
<!DOCTYPE html>
<html>
<head>
  <meta charset="UTF-8">
  <title>ESP32 智能灯</title>
  <style>
    body { font-family: Arial; text-align: center; margin-top: 50px; }
    h1 { color: #333; }
    .btn { padding: 15px 30px; margin: 10px; font-size: 20px; border: none; border-radius: 8px; cursor: pointer; }
    .on { background: #4CAF50; color: white; }
    .off { background: #f44336; color: white; }
    .status { font-size: 24px; margin: 20px; }
  </style>
</head>
<body>
  <h1>ESP32 智能灯</h1>
  <div class="status">当前状态: <b id="state">)rawliteral";
  
  html += (ledState ? "✅ 已开启" : "❌ 已关闭");
  html += R"rawliteral(</b></div>
  
  <button class="btn on" onclick="location.href='/on'">开灯</button>
  <button class="btn off" onclick="location.href='/off'">关灯</button>
  
</body>
</html>
)rawliteral";
  
  server.send(200, "text/html", html);
}

void handleOn() {
  ledState = true;
  digitalWrite(ledPin, HIGH);
  server.sendHeader("Location", "/");
  server.send(303);
}

void handleOff() {
  ledState = false;
  digitalWrite(ledPin, LOW);
  server.sendHeader("Location", "/");
  server.send(303);
}