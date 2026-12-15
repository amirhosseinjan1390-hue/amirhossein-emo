#include <Arduino.h>
#include <TFT_eSPI.h>

TFT_eSPI tft = TFT_eSPI();

const int eyeY = 100;
const int leftX = 78;
const int rightX = 162;
const int eyeR = 27;

void drawOpenEyes() {
  tft.fillCircle(leftX, eyeY, eyeR, TFT_CYAN);
  tft.fillCircle(rightX, eyeY, eyeR, TFT_CYAN);
}

void drawBlink(int h) {
  // فقط محدوده چشم‌ها پاک می‌شود
  tft.fillRect(48, 70, 60, 60, TFT_BLACK);
  tft.fillRect(132, 70, 60, 60, TFT_BLACK);

  if (h > 0) {
    tft.fillRoundRect(51, eyeY - h / 2, 54, h, 12, TFT_CYAN);
    tft.fillRoundRect(135, eyeY - h / 2, 54, h, 12, TFT_CYAN);
  }
}

void setup() {
  tft.init();
  tft.setRotation(0);
  tft.fillScreen(TFT_BLACK);

  tft.drawRoundRect(6, 6, 228, 228, 18, TFT_CYAN);
  drawOpenEyes();
}

void loop() {
  delay(2800);

  // بستن تدریجی چشم‌ها
  for (int h = 54; h >= 2; h -= 6) {
    drawBlink(h);
    delay(25);
  }

  delay(100);

  // باز شدن تدریجی چشم‌ها
  for (int h = 2; h <= 54; h += 6) {
    drawBlink(h);
    delay(25);
  }

  drawOpenEyes();
}
