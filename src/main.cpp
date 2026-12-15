#include <Arduino.h>
#include <TFT_eSPI.h>

TFT_eSPI tft = TFT_eSPI();

const int touchPins[5] = {32, 33, 13, 14, 16};

const int eyeY = 100;
const int leftX = 78;
const int rightX = 162;
const int eyeR = 27;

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

void blinkEyes(int count) {
  for (int i = 0; i < count; i++) {
    drawBlink(8);
    delay(100);
    drawOpenEyes();
    delay(100);
  }
}

void reaction(int number) {
  switch (number) {
    case 0:
      blinkEyes(4);
      break;

    case 1:
      blinkEyes(2);
      break;

    case 2:
      tft.fillScreen(TFT_BLACK);
      tft.fillCircle(leftX, eyeY, 32, TFT_CYAN);
      tft.fillCircle(rightX, eyeY, 32, TFT_CYAN);
      delay(700);
      break;

    case 3:
      blinkEyes(3);
      break;

    case 4:
      for (int i = 0; i < 3; i++) {
        tft.fillCircle(leftX, eyeY, 20, TFT_CYAN);
        tft.fillCircle(rightX, eyeY, 20, TFT_CYAN);
        delay(180);
        drawOpenEyes();
        delay(180);
      }
      break;
  }

  tft.fillScreen(TFT_BLACK);
  tft.drawRoundRect(6, 6, 228, 228, 18, TFT_CYAN);
  drawOpenEyes();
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
}

void loop() {
  for (int i = 0; i < 5; i++) {
    if (digitalRead(touchPins[i]) == HIGH) {
      reaction(i);

      while (digitalRead(touchPins[i]) == HIGH) {
        delay(20);
      }
    }
  }

  delay(20);
}
