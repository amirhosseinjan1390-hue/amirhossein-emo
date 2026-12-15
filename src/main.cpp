#include <Arduino.h>
#include <TFT_eSPI.h>

TFT_eSPI tft = TFT_eSPI();

void setup() {
  Serial.begin(115200);
  delay(300);

  tft.init();
  tft.setRotation(0);
  tft.fillScreen(TFT_BLACK);

  // کادر نمایشگر
  tft.drawRoundRect(6, 6, 228, 228, 18, TFT_CYAN);

  // دو چشم کاملاً توپر
  tft.fillCircle(78, 94, 27, TFT_CYAN);
  tft.fillCircle(162, 94, 27, TFT_CYAN);

  // نام ربات
  tft.setTextColor(TFT_WHITE, TFT_BLACK);
  tft.setTextSize(2);
  tft.setCursor(54, 170);
  tft.print("AMIRHOSSEIN");

  tft.setTextColor(TFT_CYAN, TFT_BLACK);
  tft.setCursor(66, 198);
  tft.print("EMO ROBOT");
}

void loop() {
}
