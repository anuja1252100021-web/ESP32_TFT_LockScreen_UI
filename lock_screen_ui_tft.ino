#include <TFT_eSPI.h>
#include <SPI.h>

TFT_eSPI tft = TFT_eSPI();

uint16_t calData[5] = {292, 3565, 288, 3379, 1};

bool unlocked = false;

// Smaller Unlock Button
#define UNLOCK_X 160
#define UNLOCK_Y 250
#define UNLOCK_W 160
#define UNLOCK_H 40

String days[] =
{
  "Sunday",
  "Monday",
  "Tuesday",
  "Wednesday",
  "Thursday",
  "Friday",
  "Saturday"
};

bool inButton(uint16_t x, uint16_t y,
              int bx, int by,
              int bw, int bh)
{
  return (x >= bx && x <= bx + bw &&
          y >= by && y <= by + bh);
}

void drawLockScreen()
{
  tft.fillScreen(TFT_BLACK);

  // Background Glow
  tft.fillRect(0,0,480,320,TFT_NAVY);

  // Header
  tft.setTextColor(TFT_CYAN,TFT_NAVY);
  tft.drawString("TRAGON MiniOS",10,10,2);

  // Random Values
  int battery = random(50,100);
  int temp = random(20,35);

  String day = days[random(0,7)];

  // Battery %
  tft.setTextColor(TFT_WHITE,TFT_NAVY);
  tft.drawString(String(battery)+"%",420,10,2);

  // Date Box
  tft.drawRoundRect(20,50,120,70,8,TFT_BLUE);

  tft.setTextColor(TFT_CYAN,TFT_NAVY);
  tft.drawCentreString(day,80,65,2);

  tft.setTextColor(TFT_WHITE,TFT_NAVY);
  tft.drawCentreString("25 MAY 2026",80,95,2);

  // Temperature Box
  tft.drawRoundRect(20,135,120,70,8,TFT_RED);

  tft.setTextColor(TFT_RED,TFT_NAVY);
  tft.drawCentreString(String(temp)+" C",80,150,4);

  tft.setTextColor(TFT_WHITE,TFT_NAVY);
  tft.drawCentreString("Clear Sky",80,180,2);

  // Battery Box
  tft.drawRoundRect(20,220,120,70,8,TFT_GREEN);

  tft.setTextColor(TFT_GREEN,TFT_NAVY);
  tft.drawCentreString(String(battery)+"%",80,235,4);

  tft.setTextColor(TFT_WHITE,TFT_NAVY);
  tft.drawCentreString("Battery",80,265,2);

  // LOCK TEXT
  tft.setTextColor(TFT_WHITE,TFT_NAVY);
  tft.drawCentreString("LOCKED",240,40,4);

  // BIG DIGITAL TIME
  tft.setTextColor(TFT_WHITE,TFT_NAVY);
  tft.drawCentreString("10:45",240,95,7);

  // Date
  tft.setTextColor(TFT_CYAN,TFT_NAVY);
  tft.drawCentreString(
      "Saturday, 25 May 2026",
      240,
      190,
      2);

  // Unlock Button
  tft.fillRoundRect(
      UNLOCK_X,
      UNLOCK_Y,
      UNLOCK_W,
      UNLOCK_H,
      15,
      TFT_CYAN);

  tft.setTextColor(TFT_BLACK,TFT_CYAN);
  tft.drawCentreString(
      "TOUCH TO UNLOCK",
      240,
      262,
      2);
}

void drawHomeScreen()
{
  tft.fillScreen(TFT_BLACK);

  tft.setTextColor(TFT_GREEN);

  tft.drawCentreString(
      "WELCOME TO",
      240,
      100,
      4);

  tft.drawCentreString(
      "ESP32 MiniOS",
      240,
      150,
      4);

  tft.drawCentreString(
      "UNLOCK SUCCESSFUL",
      240,
      220,
      2);
}

void setup()
{
  Serial.begin(115200);

  randomSeed(millis());

  tft.init();
  tft.setRotation(1);

  tft.setTouch(calData);

  drawLockScreen();
}

void loop()
{
  uint16_t x,y;

  if(!unlocked)
  {
    if(tft.getTouch(&x,&y))
    {
      if(inButton(
            x,y,
            UNLOCK_X,
            UNLOCK_Y,
            UNLOCK_W,
            UNLOCK_H))
      {
        unlocked = true;

        drawHomeScreen();

        delay(300);
      }
    }
  }
}
