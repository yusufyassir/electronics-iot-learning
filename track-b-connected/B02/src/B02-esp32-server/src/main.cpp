#include <Arduino.h>
#include <WiFi.h>
#include <WebServer.h>
#include <HTTPClient.h>
#include <DHT.h>
#include <ArduinoJson.h>
#include "secrets.h"

#define DHT_PIN 4

const char* SERVER_URL = "http://192.168.1.7:5000/reading";
const unsigned long PUSH_INTERVAL_MS = 10000;

DHT dht(DHT_PIN, DHT11);
WebServer server(80);
unsigned long lastPush = 0;

void handleRoot() {
  server.send(200, "text/plain", "ESP32 is alive");
}

void handleData() {
  float t = dht.readTemperature();
  float h = dht.readHumidity();

    if (isnan(t) || isnan(h)) {
    server.send(503, "application/json", "{\"error\":\"sensor read failed\"}");
    return;
  }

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

void pushReading() {
  float t = dht.readTemperature();
  float h = dht.readHumidity();

    if (isnan(t) || isnan(h)) {
    Serial.println("DHT11 read failed, skipping push");
    return;
  }
  
  JsonDocument doc;
  doc["t"] = t;
  doc["h"] = h;

  String body;
  serializeJson(doc, body);

  HTTPClient http;
  http.begin(SERVER_URL);
  http.setConnectTimeout(2000);
  http.setTimeout(2000);
  http.addHeader("Content-Type", "application/json");
  int code = http.POST(body);
  Serial.printf("POST %s -> %d\n", body.c_str(), code);
  http.end();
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

  if (millis() - lastPush >= PUSH_INTERVAL_MS) {
    lastPush = millis();
    pushReading();
  }
}