#include <Arduino.h>
#include <TFT_eSPI.h>

TFT_eSPI tft = TFT_eSPI();

#define BLUE 0x05FF
#define SILVER 0xC618

// لوگوی اختصاصی
void drawLogo() {
  tft.fillScreen(TFT_BLACK);

  // چرخ دنده
  tft.drawCircle(120, 75, 43, SILVER);
  tft.drawCircle(120, 75, 36, BLUE);

  for (int a = 0; a < 8; a++) {
    float angle = a * 0.785398;
    int x1 = 120 + cos(angle) * 42;
    int y1 = 75 + sin(angle) * 42;
    int x2 = 120 + cos(angle) * 50;
    int y2 = 75 + sin(angle) * 50;
    tft.drawLine(x1, y1, x2, y2, SILVER);
  }

  // حروف AH
  tft.setTextColor(TFT_WHITE, TFT_BLACK);
  tft.setTextSize(4);
  tft.setCursor(66, 60);
  tft.print("AH");

  // مدارهای الکترونیکی
  tft.drawLine(10, 40, 35, 40, BLUE);
  tft.drawLine(35, 40, 50, 25, BLUE);
  tft.fillCircle(10, 40, 3, TFT_CYAN);

  tft.drawLine(190, 25, 205, 40, BLUE);
  tft.drawLine(205, 40, 230, 40, BLUE);
  tft.fillCircle(230, 40, 3, TFT_CYAN);

  // تراشه
  tft.drawRect(108, 125, 24, 24, BLUE);
  tft.drawRect(113, 130, 14, 14, SILVER);

  // نام انگلیسی
  tft.setTextColor(TFT_WHITE, TFT_BLACK);
  tft.setTextSize(2);
  tft.setCursor(25, 165);
  tft.print("AMIRHOSSEIN");

  tft.setTextColor(BLUE, TFT_BLACK);
  tft.setTextSize(1);
  tft.setCursor(65, 190);
  tft.print("ELECTRONICS");

  tft.drawLine(25, 205, 215, 205, BLUE);
}

// صفحه سلام
void drawWelcome() {
  tft.fillScreen(TFT_BLACK);

  tft.drawRoundRect(5, 5, 230, 230, 15, BLUE);

  tft.setTextColor(TFT_WHITE, TFT_BLACK);
  tft.setTextSize(2);
  tft.setCursor(80, 65);
  tft.print("HELLO");

  tft.setTextColor(TFT_CYAN, TFT_BLACK);
  tft.setTextSize(2);
  tft.setCursor(25, 105);
  tft.print("AMIRHOSSEIN");

  tft.setTextColor(TFT_WHITE, TFT_BLACK);
  tft.setTextSize(1);
  tft.setCursor(65, 150);
  tft.print("NICE TO SEE YOU");
}

// دو چشم کاملاً خالی
void drawEyes(bool blink = false) {
  tft.fillScreen(TFT_BLACK);

  if (blink) {
    tft.drawLine(48, 105, 102, 105, BLUE);
    tft.drawLine(138, 105, 192, 105, BLUE);
  } else {
    // فقط حلقه، بدون مردمک
    tft.drawCircle(75, 105, 29, BLUE);
    tft.drawCircle(75, 105, 26, TFT_CYAN);

    tft.drawCircle(165, 105, 29, BLUE);
    tft.drawCircle(165, 105, 26, TFT_CYAN);
  }

  // لبخند
  tft.drawLine(105, 160, 120, 168, BLUE);
  tft.drawLine(120, 168, 135, 160, BLUE);

  tft.setTextColor(TFT_WHITE, TFT_BLACK);
  tft.setTextSize(2);
  tft.setCursor(25, 205);
  tft.print("AMIRHOSSEIN");
}

void setup() {
  tft.init();
  tft.setRotation(0);

  drawLogo();
  delay(3000);

  drawWelcome();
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
}
