#include <Arduino.h>
#include <TFT_eSPI.h>

TFT_eSPI tft = TFT_eSPI();

#define NEON  0x07FF
#define BLUE  0x001F
#define WHITE 0xFFFF
#define BLACK 0x0000
#define SILVER 0xC618

// ---------------- LOGO ----------------
void drawLogo() {
  tft.fillScreen(BLACK);

  // قاب حرفه‌ای
  tft.drawRoundRect(5, 5, 230, 230, 16, NEON);
  tft.drawRoundRect(10, 10, 220, 220, 13, BLUE);

  // مدارهای الکترونیکی
  tft.drawLine(18, 42, 48, 42, NEON);
  tft.drawLine(48, 42, 65, 25, NEON);
  tft.fillCircle(18, 42, 3, WHITE);
  tft.fillCircle(65, 25, 3, NEON);

  tft.drawLine(175, 25, 192, 42, NEON);
  tft.drawLine(192, 42, 222, 42, NEON);
  tft.fillCircle(222, 42, 3, WHITE);

  // نماد چرخ‌دنده
  tft.drawCircle(120, 78, 43, SILVER);
  tft.drawCircle(120, 78, 35, NEON);

  // نشان AH
  tft.setTextDatum(MC_DATUM);
  tft.setTextColor(WHITE, BLACK);
  tft.setTextFont(4);
  tft.drawString("AH", 120, 78);

  // تراشه
  tft.drawRoundRect(105, 132, 30, 30, 4, NEON);
  tft.drawRect(112, 139, 16, 16, SILVER);

  for (int i = 0; i < 4; i++) {
    int x = 109 + i * 7;
    tft.drawLine(x, 127, x, 132, NEON);
    tft.drawLine(x, 162, x, 167, NEON);
  }

  // نام کامل
  tft.setTextFont(2);
  tft.setTextColor(WHITE, BLACK);
  tft.drawString("AMIRHOSSEIN", 120, 185);

  tft.setTextFont(1);
  tft.setTextColor(NEON, BLACK);
  tft.drawString("ELECTRONICS ENGINEER", 120, 204);
}

// ---------------- WELCOME ----------------
void drawWelcome() {
  tft.fillScreen(BLACK);

  tft.drawRoundRect(5, 5, 230, 230, 18, NEON);

  tft.setTextDatum(MC_DATUM);

  tft.setTextColor(WHITE, BLACK);
  tft.setTextFont(4);
  tft.drawString("HELLO", 120, 75);

  tft.setTextColor(NEON, BLACK);
  tft.setTextFont(2);
  tft.drawString("AMIRHOSSEIN", 120, 115);

  tft.setTextFont(1);
  tft.setTextColor(SILVER, BLACK);
  tft.drawString("YOUR ROBOT IS READY", 120, 155);

  tft.drawLine(35, 185, 205, 185, BLUE);
}

// ---------------- ROBOT FACE ----------------
void drawFace(bool blink, int look) {
  tft.fillScreen(BLACK);

  // قاب چهره
  tft.drawRoundRect(5, 5, 230, 230, 18, BLUE);

  int leftX = 75;
  int rightX = 165;
  int eyeY = 105;

  if (blink) {
    // چشم بسته
    tft.drawLine(leftX - 28, eyeY, leftX + 28, eyeY, NEON);
    tft.drawLine(rightX - 28, eyeY, rightX + 28, eyeY, NEON);
  } else {
    // چشم‌های کاملاً خالی
    tft.drawCircle(leftX, eyeY, 31, BLUE);
    tft.drawCircle(leftX, eyeY, 28, NEON);
    tft.drawCircle(leftX, eyeY, 25, NEON);

    tft.drawCircle(rightX, eyeY, 31, BLUE);
    tft.drawCircle(rightX, eyeY, 28, NEON);
    tft.drawCircle(rightX, eyeY, 25, NEON);
  }

  // لبخند
  tft.drawLine(105, 160, 120, 168, NEON);
  tft.drawLine(120, 168, 135, 160, NEON);

  // نام ربات
  tft.setTextDatum(MC_DATUM);
  tft.setTextFont(2);
  tft.setTextColor(WHITE, BLACK);
  tft.drawString("AMIRHOSSEIN", 120, 205);
}

// ---------------- START ----------------
void setup() {
  Serial.begin(115200);

  tft.init();
  tft.setRotation(0);
  tft.fillScreen(BLACK);

  drawLogo();
  delay(3500);

  drawWelcome();
  delay(3000);

  drawFace(false, 0);
}

// ---------------- ANIMATION ----------------
void loop() {
  drawFace(false, 0);
  delay(1400);

  drawFace(false, 5);
  delay(400);

  drawFace(false, -5);
  delay(400);

  drawFace(true, 0);
  delay(180);

  drawFace(false, 0);
  delay(1400);
}
