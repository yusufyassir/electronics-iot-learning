#include <Arduino.h>
#include <WiFi.h>
#include <WebServer.h>
#include <DHT.h>
#include <ArduinoJson.h>
#include "secrets.h"

#define DHT_PIN 4

DHT dht(DHT_PIN, DHT11);
WebServer server(80);

void handleRoot() {
  server.send(200, "text/plain", "ESP32 is alive");
}

void handleData() {
  float t = dht.readTemperature();
  float h = dht.readHumidity();

  JsonDocument doc;
  doc["t"] = t;
  doc["h"] = h;

  String body;
  serializeJson(doc, body);
  server.send(200, "application/json", body);
}

void handleNotFound() {
  server.send(404, "text/plain", "Not found");
}

void setup() {
  Serial.begin(115200);
  dht.begin();

  WiFi.begin(WIFI_SSID, WIFI_PASS);
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  WiFi.setSleep(false);
  Serial.println();
  Serial.print("IP: ");
  Serial.println(WiFi.localIP());

  server.on("/", handleRoot);
  server.on("/data", handleData);
  server.onNotFound(handleNotFound);
  server.begin();
}

void loop() {
  server.handleClient();
}