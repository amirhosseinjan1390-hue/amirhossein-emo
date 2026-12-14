#include <Arduino.h>

void setup() {
  Serial.begin(115200);
  delay(1000);
  Serial.println();
  Serial.println("AMIRHOSSEIN EMO - ESP32 connection test");
  Serial.println("Board started successfully.");
}

void loop() {
  Serial.println("ESP32 is running.");
  delay(2000);
}
