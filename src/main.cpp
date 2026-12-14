#include <Arduino.h>
#include <TFT_eSPI.h>

TFT_eSPI tft = TFT_eSPI();

void drawFace() {
  tft.fillScreen(TFT_BLACK);

  // دو چشم دایره‌ای توپر
  tft.fillCircle(75, 100, 30, TFT_CYAN);
  tft.fillCircle(165, 100, 30, TFT_CYAN);

  // نام ربات
  tft.setTextColor(TFT_WHITE, TFT_BLACK);
  tft.setTextSize(2);
  tft.setCursor(25, 175);
  tft.print("AMIRHOSSEIN");
}

void setup() {
  tft.init();
  tft.setRotation(0);
  drawFace();
}

void loop() {
}
