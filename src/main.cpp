#include <Arduino.h>
#include <WiFi.h>
#include <WebServer.h>
#include <ESPmDNS.h>

const char* WIFI_SSID = "SEU_SSID";
const char* WIFI_PASS = "SUA_SENHA";
const char* HOSTNAME = "okcompiuter";

// IP estático — ajuste para sua rede
IPAddress staticIP(192, 168, 3, 67);
IPAddress gateway(192, 168, 3, 1);
IPAddress subnet(255, 255, 255, 0);
IPAddress dns(192, 168, 3, 1);

const int POWER_PIN = 2;

WebServer server(80);

void pressButton(int durationMs) {
  digitalWrite(POWER_PIN, HIGH);
  delay(durationMs);
  digitalWrite(POWER_PIN, LOW);
}

void handleOn() {
  pressButton(500);
  server.send(200, "application/json", "{\"status\":\"on\",\"duration_ms\":500}");
}

void handleOff() {
  pressButton(1500);
  server.send(200, "application/json", "{\"status\":\"off\",\"duration_ms\":1500}");
}

void handleRoot() {
  server.send(200, "text/plain", "OK Compiuter API\nPOST /on  - liga\nPOST /off - desliga");
}

void setup() {
  Serial.begin(115200);

  pinMode(POWER_PIN, OUTPUT);
  digitalWrite(POWER_PIN, LOW);

  WiFi.config(staticIP, gateway, subnet, dns);
  WiFi.setHostname(HOSTNAME);
  WiFi.begin(WIFI_SSID, WIFI_PASS);
  Serial.print("Conectando ao WiFi");
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println();
  Serial.print("IP: ");
  Serial.println(WiFi.localIP());

  if (MDNS.begin(HOSTNAME)) {
    Serial.println("mDNS: okcompiuter.local");
    MDNS.addService("http", "tcp", 80);
  }

  server.on("/", handleRoot);
  server.on("/on", HTTP_POST, handleOn);
  server.on("/off", HTTP_POST, handleOff);
  server.begin();
}

void loop() {
  server.handleClient();
}