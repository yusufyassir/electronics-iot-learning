#include <Arduino.h>
#include <WiFi.h>
#include "secrets.h"

WiFiServer server(80);

void setup() {
  Serial.begin(115200);
  delay(1000);

  WiFi.mode(WIFI_STA);
  WiFi.setSleep(false);
  WiFi.begin(WIFI_SSID, WIFI_PASS);
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println();

  server.begin();
  Serial.print("Open http://");
  Serial.println(WiFi.localIP());
}

void loop() {
  WiFiClient client = server.available();
  if (!client) return;

  String firstLine = "";
  bool gotFirst = false;
  unsigned long start = millis();

  while (client.connected() && millis() - start < 2000) {
    if (client.available()) {
      String line = client.readStringUntil('\n');
      if (!gotFirst) {
        firstLine = line;
        gotFirst = true;
      }
      if (line == "\r") break;
    }
  }

  Serial.println(firstLine);

  client.println("HTTP/1.1 200 OK");
  client.println("Content-Type: text/html");
  client.println("Connection: close");
  client.println();
  client.println("<h1>Hello from ESP32</h1>");
  client.print("<p>RSSI: ");
  client.print(WiFi.RSSI());
  client.println(" dBm</p>");

  client.stop();
}