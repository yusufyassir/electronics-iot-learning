#include <Arduino.h>
#include <WiFi.h>
#include "secrets.h"

void setup() {
  Serial.begin(115200);
  delay(1000);
  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_SSID, WIFI_PASS);
}

void loop() {
  wl_status_t s = WiFi.status();
  Serial.print("status=");
  Serial.print(s);
  if (s == WL_CONNECTED) {
    Serial.print("  RSSI=");
    Serial.print(WiFi.RSSI());
  }
  Serial.println();
  delay(1000);
}