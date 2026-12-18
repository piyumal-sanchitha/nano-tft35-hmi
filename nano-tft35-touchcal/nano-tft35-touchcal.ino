// Touch calibration helper: shows 4 crosses, prints averaged raw touch values to serial.
#include <Adafruit_GFX.h>
#include <MCUFRIEND_kbv.h>
#include <TouchScreen.h>

MCUFRIEND_kbv tft;
#define YP A3
#define XM A2
#define YM 9
#define XP 8
TouchScreen ts(XP, YP, XM, YM, 300);

#define MARGIN 20

TSPoint readTouch() {
  TSPoint p = ts.getPoint();
  pinMode(XM, OUTPUT); pinMode(YP, OUTPUT);
  return p;
}

void cross(int x, int y, uint16_t c) {
  tft.drawFastHLine(x - 15, y, 31, c);
  tft.drawFastVLine(x, y - 15, 31, c);
  tft.drawCircle(x, y, 8, c);
}

void target(uint8_t n, int x, int y) {
  cross(x, y, 0xFFFF);
  long sx = 0, sy = 0, sz = 0; uint8_t cnt = 0;
  while (cnt < 16) {
    TSPoint p = readTouch();
    if (p.z > 150 && p.z < 1000) { sx += p.x; sy += p.y; sz += p.z; cnt++; }
    else { sx = sy = sz = 0; cnt = 0; }
    delay(10);
  }
  Serial.print('T'); Serial.print(n); Serial.print(' ');
  Serial.print(sx / 16); Serial.print(' '); Serial.print(sy / 16); Serial.print(' '); Serial.println(sz / 16);
  cross(x, y, 0x07E0);
  uint8_t rel = 0;                      // wait for release
  while (rel < 20) { TSPoint p = readTouch(); rel = (p.z < 50) ? rel + 1 : 0; delay(10); }
}

void setup() {
  Serial.begin(115200);
  uint16_t id = tft.readID();
  if (id == 0xD3D3 || id == 0x0000 || id == 0xFFFF) id = 0x9486;
  tft.begin(id);
  tft.setRotation(1);
}

void loop() {
  int w = tft.width(), h = tft.height();
  tft.fillScreen(0x0000);
  tft.setTextColor(0xFFE0); tft.setTextSize(2);
  tft.setCursor(90, 150); tft.print(F("Press and hold each cross"));
  Serial.println(F("START"));
  target(0, MARGIN, MARGIN);            // top-left
  target(1, w - MARGIN, MARGIN);        // top-right
  target(2, w - MARGIN, h - MARGIN);    // bottom-right
  target(3, MARGIN, h - MARGIN);        // bottom-left
  Serial.println(F("DONE"));
  tft.setCursor(170, 190); tft.print(F("Done - thanks"));
  delay(4000);
}
