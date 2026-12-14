#include <Arduino.h>
#include <TFT_eSPI.h>

TFT_eSPI tft = TFT_eSPI();

int eyeX1 = 75;
int eyeX2 = 165;
int eyeY = 105;

uint16_t blue = TFT_CYAN;
uint16_t darkBlue = TFT_BLUE;

// لوگوی اختصاصی AMIRHOSSEIN
void drawLogo() {
  tft.fillScreen(TFT_BLACK);

  // قاب دایره‌ای لوگو
  tft.drawCircle(120, 105, 83, blue);
  tft.drawCircle(120, 105, 78, TFT_WHITE);

  // مسیرهای مدار الکترونیکی
  tft.drawLine(20, 70, 45, 70, blue);
  tft.drawLine(45, 70, 58, 55, blue);
  tft.fillCircle(20, 70, 3, TFT_WHITE);

  tft.drawLine(180, 55, 195, 70, blue);
  tft.drawLine(195, 70, 220, 70, blue);
  tft.fillCircle(220, 70, 3, TFT_WHITE);

  // حروف AH
  tft.setTextColor(TFT_WHITE, TFT_BLACK);
  tft.setTextSize(5);
  tft.setCursor(65, 78);
  tft.print("AH");

  // نماد تراشه
  tft.drawRect(101, 145, 38, 25, blue);
  tft.drawRect(107, 151, 26, 13, TFT_WHITE);

  // نام
  tft.setTextSize(2);
  tft.setTextColor(blue, TFT_BLACK);
  tft.setCursor(25, 185);
  tft.print("AMIRHOSSEIN");

  tft.setTextSize(1);
  tft.setTextColor(TFT_WHITE, TFT_BLACK);
  tft.setCursor(67, 210);
  tft.print("ELECTRONICS");
}

// صفحه خوشامدگویی
void drawWelcome() {
  tft.fillScreen(TFT_BLACK);

  tft.drawRoundRect(5, 5, 230, 230, 15, blue);

  tft.setTextColor(TFT_WHITE, TFT_BLACK);
  tft.setTextSize(2);
  tft.setCursor(48, 75);
  tft.print("HELLO");

  tft.setTextColor(blue, TFT_BLACK);
  tft.setCursor(25, 110);
  tft.print("AMIRHOSSEIN");

  tft.setTextColor(TFT_WHITE, TFT_BLACK);
  tft.setTextSize(1);
  tft.setCursor(55, 155);
  tft.print("YOUR ROBOT IS READY");
}

// چشم‌های ربات
void drawEyes(bool blink = false, int look = 0) {
  tft.fillScreen(TFT_BLACK);

  // قاب چشم‌ها
  tft.drawRoundRect(eyeX1 - 29, eyeY - 35, 58, 70, 15, blue);
  tft.drawRoundRect(eyeX2 - 29, eyeY - 35, 58, 70, 15, blue);

  if (blink) {
    tft.drawLine(eyeX1 - 20, eyeY, eyeX1 + 20, eyeY, TFT_CYAN);
    tft.drawLine(eyeX2 - 20, eyeY, eyeX2 + 20, eyeY, TFT_CYAN);
  } else {
    // سفیدی چشم
    tft.fillCircle(eyeX1, eyeY, 22, TFT_WHITE);
    tft.fillCircle(eyeX2, eyeY, 22, TFT_WHITE);

    // مردمک متحرک
    tft.fillCircle(eyeX1 + look, eyeY, 12, darkBlue);
    tft.fillCircle(eyeX2 + look, eyeY, 12, darkBlue);

    // نور چشم
    tft.fillCircle(eyeX1 + look - 4, eyeY - 5, 4, TFT_WHITE);
    tft.fillCircle(eyeX2 + look - 4, eyeY - 5, 4, TFT_WHITE);
  }

  // لبخند کوچک
  tft.drawLine(105, 155, 120, 162, blue);
  tft.drawLine(120, 162, 135, 155, blue);

  tft.setTextColor(TFT_WHITE, TFT_BLACK);
  tft.setTextSize(2);
  tft.setCursor(35, 195);
  tft.print("AMIRHOSSEIN");
}

void setup() {
  Serial.begin(115200);

  tft.init();
  tft.setRotation(0);
  tft.fillScreen(TFT_BLACK);

  drawLogo();
  delay(2500);

  drawWelcome();
  delay(2500);

  drawEyes();
}

void loop() {
  drawEyes(false, 0);
  delay(1200);

  drawEyes(false, 7);
  delay(500);

  drawEyes(false, -7);
  delay(500);

  drawEyes(true);
  delay(180);

  drawEyes(false, 0);
  delay(1200);
}
