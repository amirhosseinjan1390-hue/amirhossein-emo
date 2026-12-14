#include <Arduino.h>
#include <TFT_eSPI.h>

TFT_eSPI tft = TFT_eSPI();

void setup() {
  Serial.begin(115200);
  delay(500);

  tft.init();
  tft.setRotation(0);
  tft.fillScreen(TFT_BLACK);

  tft.setTextColor(TFT_WHITE, TFT_BLACK);
  tft.setTextSize(2);
  tft.setCursor(25, 70);
  tft.println("AMIRHOSSEIN");

  tft.setTextColor(TFT_CYAN, TFT_BLACK);
  tft.setCursor(45, 110);
  tft.println("EMO ROBOT");

  tft.drawRect(10, 10, 220, 220, TFT_GREEN);

  Serial.println("Display test started!");
}

void loop() {
  tft.fillCircle(120, 190, 8, TFT_YELLOW);
  delay(500);
  tft.fillCircle(120, 190, 8, TFT_BLACK);
  delay(500);
}
