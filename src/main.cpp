#include <Arduino.h>
#include <TFT_eSPI.h>

TFT_eSPI tft = TFT_eSPI();

int eyeX1 = 75;
int eyeX2 = 165;
int eyeY = 105;
int eyeRadius = 23;

void drawEyes(bool blink = false) {
  tft.fillScreen(TFT_BLACK);

  if (blink) {
    tft.drawLine(eyeX1 - 25, eyeY, eyeX1 + 25, eyeY, TFT_CYAN);
    tft.drawLine(eyeX2 - 25, eyeY, eyeX2 + 25, eyeY, TFT_CYAN);
  } else {
    tft.fillCircle(eyeX1, eyeY, eyeRadius, TFT_CYAN);
    tft.fillCircle(eyeX2, eyeY, eyeRadius, TFT_CYAN);

    tft.fillCircle(eyeX1 - 6, eyeY - 6, 7, TFT_WHITE);
    tft.fillCircle(eyeX2 - 6, eyeY - 6, 7, TFT_WHITE);
  }

  tft.setTextColor(TFT_WHITE, TFT_BLACK);
  tft.setTextSize(2);
  tft.setCursor(35, 185);
  tft.print("AMIRHOSSEIN");
}

void setup() {
  Serial.begin(115200);

  tft.init();
  tft.setRotation(0);
  tft.fillScreen(TFT_BLACK);

  tft.drawRect(5, 5, 230, 230, TFT_BLUE);

  tft.setTextColor(TFT_CYAN, TFT_BLACK);
  tft.setTextSize(2);
  tft.setCursor(25, 85);
  tft.println("HELLO");
  tft.setCursor(15, 115);
  tft.println("AMIRHOSSEIN");

  delay(2500);
  drawEyes();
}

void loop() {
  drawEyes();
  delay(1800);

  drawEyes(true);
  delay(180);

  drawEyes();
  delay(1800);

  eyeX1 = 80;
  eyeX2 = 170;
  drawEyes();
  delay(500);

  eyeX1 = 75;
  eyeX2 = 165;
}
