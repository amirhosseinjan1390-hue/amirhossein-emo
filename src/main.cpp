#include <Arduino.h>
#include <TFT_eSPI.h>

TFT_eSPI tft = TFT_eSPI();

const int touchPins[5] = {32, 33, 13, 14, 16};

const int eyeY = 100;
const int leftX = 78;
const int rightX = 162;
const int eyeR = 27;

unsigned long lastBlink = 0;
const unsigned long blinkInterval = 2800;

void drawOpenEyes() {
  tft.fillCircle(leftX, eyeY, eyeR, TFT_CYAN);
  tft.fillCircle(rightX, eyeY, eyeR, TFT_CYAN);
}

void drawBlink(int h) {
  tft.fillRect(48, 70, 60, 60, TFT_BLACK);
  tft.fillRect(132, 70, 60, 60, TFT_BLACK);

  if (h > 0) {
    tft.fillRoundRect(51, eyeY - h / 2, 54, h, 12, TFT_CYAN);
    tft.fillRoundRect(135, eyeY - h / 2, 54, h, 12, TFT_CYAN);
  }
}

void normalBlink() {
  for (int h = 54; h >= 2; h -= 6) {
    drawBlink(h);
    delay(25);
  }

  delay(100);

  for (int h = 2; h <= 54; h += 6) {
    drawBlink(h);
    delay(25);
  }

  drawOpenEyes();
}

void reaction(int n) {
  switch (n) {
    case 0: // غلغلک
      for (int i = 0; i < 5; i++) {
        drawBlink(12);
        delay(90);
        drawOpenEyes();
        delay(90);
      }
      break;

    case 1: // چشمک سریع
      for (int i = 0; i < 3; i++) {
        drawBlink(5);
        delay(100);
        drawOpenEyes();
        delay(100);
      }
      break;

    case 2: // تعجب
      tft.fillScreen(TFT_BLACK);
      tft.fillCircle(leftX, eyeY, 32, TFT_CYAN);
      tft.fillCircle(rightX, eyeY, 32, TFT_CYAN);
      delay(700);
      break;

    case 3: // شادی
      for (int i = 0; i < 3; i++) {
        tft.fillCircle(leftX, eyeY, 22, TFT_CYAN);
        tft.fillCircle(rightX, eyeY, 22, TFT_CYAN);
        delay(150);
        drawOpenEyes();
        delay(150);
      }
      break;

    case 4: // واکنش ویژه
      for (int h = 54; h >= 8; h -= 8) {
        drawBlink(h);
        delay(35);
      }
      for (int h = 8; h <= 54; h += 8) {
        drawBlink(h);
        delay(35);
      }
      break;
  }

  tft.fillScreen(TFT_BLACK);
  tft.drawRoundRect(6, 6, 228, 228, 18, TFT_CYAN);
  drawOpenEyes();
  lastBlink = millis();
}

void setup() {
  for (int i = 0; i < 5; i++) {
    pinMode(touchPins[i], INPUT);
  }

  tft.init();
  tft.setRotation(0);
  tft.fillScreen(TFT_BLACK);
  tft.drawRoundRect(6, 6, 228, 228, 18, TFT_CYAN);
  drawOpenEyes();
  lastBlink = millis();
}

void loop() {
  for (int i = 0; i < 5; i++) {
    if (digitalRead(touchPins[i]) == HIGH) {
      reaction(i);

      while (digitalRead(touchPins[i]) == HIGH) {
        delay(10);
      }
    }
  }

  if (millis() - lastBlink >= blinkInterval) {
    normalBlink();
    lastBlink = millis();
  }
}
