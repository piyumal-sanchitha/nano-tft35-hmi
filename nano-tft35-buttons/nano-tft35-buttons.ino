/*
  Button test screen: Arduino Nano + 3.5" ILI9486 parallel shield with resistive touch.
  START / STOP, three ON/OFF toggles, and a value with - / + (hold to repeat).
  Every press is also printed to Serial (115200).
  Wiring: see ../WIRING.md
*/
#include <Adafruit_GFX.h>
#include <MCUFRIEND_kbv.h>
#include <TouchScreen.h>
#include "logo.h"

MCUFRIEND_kbv tft;
#define YP A3
#define XM A2
#define YM 9
#define XP 8
TouchScreen ts(XP, YP, XM, YM, 300);

// Touch calibration for rotation 1 (measured on this panel)
#define TS_LEFT 943
#define TS_RIGHT 105
#define TS_TOP 897
#define TS_BOT 157

#define BLACK 0x0000
#define WHITE 0xFFFF
#define GREY 0x4208
#define DGREEN 0x0320
#define GREEN 0x07E0
#define DRED 0x7800
#define RED 0xF800
#define BLUE 0x021F
#define YELLOW 0xFFE0
#define NAVY 0x000F

struct Btn { int16_t x, y, w, h; };
enum { B_START, B_STOP, B_O1, B_O2, B_O3, B_MINUS, B_PLUS, NBTN };
const Btn btns[NBTN] = {
  { 10,  55, 220, 70}, {250,  55, 220, 70},
  { 10, 140, 146, 60}, {167, 140, 146, 60}, {324, 140, 146, 60},
  { 10, 215, 100, 90}, {370, 215, 100, 90}
};

bool running = false;
bool outs[3] = {false, false, false};
int value = 50;

void centerText(const Btn &b, const char *s, uint8_t size, uint16_t col) {
  tft.setTextSize(size); tft.setTextColor(col);
  tft.setCursor(b.x + (b.w - (int16_t)strlen(s) * 6 * size) / 2, b.y + (b.h - 8 * size) / 2);
  tft.print(s);
}

void drawBtn(uint8_t i) {
  const Btn &b = btns[i];
  uint16_t bg, fg = WHITE; uint8_t size = 3;
  char txt[10];
  switch (i) {
    case B_START: bg = running ? GREEN : DGREEN; if (running) fg = BLACK; strcpy_P(txt, PSTR("START")); break;
    case B_STOP:  bg = running ? DRED : RED; strcpy_P(txt, PSTR("STOP")); break;
    case B_MINUS: bg = BLUE; size = 5; strcpy_P(txt, PSTR("-")); break;
    case B_PLUS:  bg = BLUE; size = 5; strcpy_P(txt, PSTR("+")); break;
    default: {
      bool on = outs[i - B_O1];
      bg = on ? YELLOW : GREY; if (on) fg = BLACK; size = 2;
      strcpy_P(txt, on ? PSTR("OUT1 ON") : PSTR("OUT1 OFF"));
      txt[3] = '1' + (i - B_O1);
    }
  }
  tft.fillRoundRect(b.x, b.y, b.w, b.h, 8, bg);
  tft.drawRoundRect(b.x, b.y, b.w, b.h, 8, WHITE);
  centerText(b, txt, size, fg);
}

void drawStatus() {
  tft.fillRect(300, 0, 180, 40, NAVY);
  tft.setTextSize(3); tft.setTextColor(running ? GREEN : RED);
  tft.setCursor(340, 9); tft.print(running ? F("RUNNING") : F("STOPPED"));
}

void drawValue() {
  const Btn box = {120, 215, 240, 90};
  tft.fillRect(box.x, box.y, box.w, box.h, BLACK);
  tft.drawRect(box.x, box.y, box.w, box.h, WHITE);
  char s[5]; itoa(value, s, 10);
  centerText(box, s, 6, YELLOW);
}

void press(uint8_t i) {
  switch (i) {
    case B_START: running = true;  drawBtn(B_START); drawBtn(B_STOP); drawStatus(); Serial.println(F("START")); break;
    case B_STOP:  running = false; drawBtn(B_START); drawBtn(B_STOP); drawStatus(); Serial.println(F("STOP")); break;
    case B_MINUS: if (value > 0)   { value--; drawValue(); } Serial.print(F("VALUE ")); Serial.println(value); break;
    case B_PLUS:  if (value < 100) { value++; drawValue(); } Serial.print(F("VALUE ")); Serial.println(value); break;
    default:
      outs[i - B_O1] = !outs[i - B_O1]; drawBtn(i);
      Serial.print(F("OUT")); Serial.print(i - B_O1 + 1); Serial.println(outs[i - B_O1] ? F(" ON") : F(" OFF"));
  }
}

bool getTouch(int &x, int &y) {
  long sx = 0, sy = 0;
  for (uint8_t n = 0; n < 2; n++) {           // two good samples in a row = real touch
    TSPoint p = ts.getPoint();
    pinMode(XM, OUTPUT); pinMode(YP, OUTPUT);  // pins are shared with the LCD
    if (p.z < 150 || p.z > 1000) return false;
    sx += p.x; sy += p.y;
  }
  x = map(sy / 2, TS_LEFT, TS_RIGHT, 0, tft.width());
  y = map(sx / 2, TS_TOP, TS_BOT, 0, tft.height());
  return true;
}

// ---------- Intro / loading screen (TeraTronic Automation) ----------
#define BRAND_BG   0x18CB   // logo navy
#define BRAND_SHDW 0x0845   // darker navy for the drop shadow
#define BRAND_LITE 0x6E3F   // light sky blue
#define BRAND_BLUE 0x1C3A   // deeper brand blue

uint16_t lerp565(uint16_t a, uint16_t b, int16_t i, int16_t n) {
  int16_t r = (a >> 11) + ((int16_t)((b >> 11) - (a >> 11)) * i) / n;
  int16_t g = ((a >> 5) & 63) + ((int16_t)(((b >> 5) & 63) - ((a >> 5) & 63)) * i) / n;
  int16_t bl = (a & 31) + ((int16_t)((b & 31) - (a & 31)) * i) / n;
  return (r << 11) | (g << 5) | bl;
}

// 1-bit PROGMEM bitmap drawn with a top-to-bottom colour gradient
void drawBitmapGrad(int16_t x0, int16_t y0, const uint8_t *bmp, int16_t w, int16_t h, uint16_t cTop, uint16_t cBot) {
  uint8_t bw = (w + 7) / 8;
  for (int16_t j = 0; j < h; j++) {
    uint16_t col = lerp565(cTop, cBot, j, h - 1);
    int16_t run = -1;
    for (int16_t i = 0; i <= w; i++) {
      bool on = i < w && (pgm_read_byte(bmp + j * bw + i / 8) & (0x80 >> (i & 7)));
      if (on) { if (run < 0) run = i; }
      else if (run >= 0) { tft.drawFastHLine(x0 + run, y0 + j, i - run, col); run = -1; }
    }
  }
}

void intro() {
  uint32_t t0 = millis();
  tft.fillScreen(BRAND_BG);
  drawBitmapGrad(174, 12, emblem, EMBLEM_W, EMBLEM_H, BRAND_SHDW, BRAND_SHDW);   // shadow
  drawBitmapGrad(170, 8, emblem, EMBLEM_W, EMBLEM_H, BRAND_LITE, BRAND_BLUE);
  drawBitmapGrad(112, 178, wordmark, WORDMARK_W, WORDMARK_H, BRAND_SHDW, BRAND_SHDW);
  drawBitmapGrad(110, 176, wordmark, WORDMARK_W, WORDMARK_H, WHITE, BRAND_LITE);
  tft.setTextSize(2); tft.setTextColor(BRAND_LITE);
  const char *a = "AUTOMATION";
  for (uint8_t i = 0; i < 10; i++) { tft.setCursor(126 + i * 24, 228); tft.print(a[i]); }
  tft.setTextSize(1); tft.setTextColor(WHITE);
  tft.setCursor(213, 292); tft.print(F("Loading..."));
  tft.drawRoundRect(88, 264, 304, 18, 6, BRAND_LITE);
  for (int16_t i = 0; i < 296; i += 2) {            // bar fills until 5 s have passed
    tft.fillRect(92 + i, 268, 2, 10, lerp565(BRAND_BLUE, BRAND_LITE, i, 295));
    while (millis() - t0 < 1000UL + (uint32_t)i * 4000 / 296) {}
  }
  while (millis() - t0 < 5000) {}
}

void setup() {
  Serial.begin(115200);
  uint16_t id = tft.readID();
  if (id == 0xD3D3 || id == 0x0000 || id == 0xFFFF) id = 0x9486;
  tft.begin(id);
  tft.setRotation(1);
  intro();
  tft.fillScreen(BLACK);
  tft.fillRect(0, 0, 480, 40, NAVY);
  tft.setTextSize(3); tft.setTextColor(WHITE);
  tft.setCursor(10, 9); tft.print(F("TEST PANEL"));
  drawStatus();
  for (uint8_t i = 0; i < NBTN; i++) drawBtn(i);
  drawValue();
  Serial.println(F("READY"));
}

void loop() {
  static int8_t held = -1;          // -1 none, NBTN = touch outside any button
  static uint32_t tDown, tRep;
  static uint8_t relCnt;
  int x, y;
  if (getTouch(x, y)) {
    relCnt = 0;
    if (held < 0) {
      held = NBTN;
      for (uint8_t i = 0; i < NBTN; i++) {
        const Btn &b = btns[i];
        if (x >= b.x && x < b.x + b.w && y >= b.y && y < b.y + b.h) { held = i; break; }
      }
      if (held < NBTN) { press(held); tDown = tRep = millis(); }
    } else if ((held == B_MINUS || held == B_PLUS) && millis() - tDown > 500 && millis() - tRep > 100) {
      press(held); tRep = millis();   // auto-repeat while held
    }
  } else if (held >= 0 && ++relCnt > 5) {
    held = -1;
  }
  delay(10);
}
