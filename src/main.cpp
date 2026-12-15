#include <Arduino.h>
#include <TFT_eSPI.h>
#include <math.h>

TFT_eSPI tft = TFT_eSPI();

const uint16_t EYE_COLOR = 0x06FB;

void drawFace(int gazeX, int gazeY, int eyeHeight) {
  tft.fillScreen(TFT_BLACK);

  // قاب چهره
  tft.drawRoundRect(6, 6, 228, 228, 18, TFT_CYAN);

  // دو چشم متحرک و توپر
  tft.fillEllipse(78 + gazeX, 92 + gazeY,
                  24, eyeHeight, EYE_COLOR);

  tft.fillEllipse(162 + gazeX, 92 + gazeY,
                  24, eyeHeight, EYE_COLOR);

  // نام اختصاصی
  tft.setTextColor(TFT_WHITE, TFT_BLACK);
  tft.setTextSize(2);
  tft.setCursor(54, 183);
  tft.print("AMIRHOSSEIN");

  // عنوان ربات
  tft.setTextColor(TFT_CYAN, TFT_BLACK);
  tft.setTextSize(1);
  tft.setCursor(94, 210);
  tft.print("EMO ROBOT");
}

void setup() {
  Serial.begin(115200);
  tft.init();
  tft.setRotation(0);
  tft.fillScreen(TFT_BLACK);
}

void loop() {
  unsigned long now = millis();

  // حرکت نرم چشم‌ها
  int gazeX = (int)(6.0 * sin(now / 850.0));
  int gazeY = (int)(3.0 * sin(now / 1200.0));

  // پلک‌زدن دوره‌ای
  unsigned long blink = now % 4800UL;
  int eyeHeight = 24;

  if (blink < 120) {
    eyeHeight = 24 - (int)(21 * blink / 120);
  }
  else if (blink < 240) {
    eyeHeight = 3 + (int)(21 * (blink - 120) / 120);
  }

  drawFace(gazeX, gazeY, eyeHeight);

  delay(35);
}
