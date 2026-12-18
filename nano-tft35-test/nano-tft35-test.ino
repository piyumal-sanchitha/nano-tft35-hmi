/*
  3.5" TFT LCD Shield (ILI9488 / ILI9486, 8-bit parallel, UNO footprint) on Arduino Nano
  Test program: colour fill, text, shapes, resistive touch readout, SD card check.

  Libraries (Library Manager): MCUFRIEND_kbv, Adafruit GFX Library, TouchScreen (Adafruit)
  Board: Arduino Nano, Processor: ATmega328P (Old Bootloader if upload fails)

  WIRING (shield pin -> Nano pin, same as an UNO, so Nano pins map 1:1):
    LCD_RST -> A4      LCD_CS -> A3     LCD_RS(DC) -> A2    LCD_WR -> A1    LCD_RD -> A0
    LCD_D0  -> D8      LCD_D1 -> D9     LCD_D2 -> D2        LCD_D3 -> D3
    LCD_D4  -> D4      LCD_D5 -> D5     LCD_D6 -> D6        LCD_D7 -> D7
    SD_CS   -> D10     SD_DI  -> D11    SD_DO  -> D12       SD_SCK -> D13
    5V -> Nano 5V      GND (both pins) -> Nano GND      3V3 -> leave unconnected
  Touch (resistive, 4-wire) shares LCD lines: XM=A2, YP=A3, XP=D8, YM=D9.
*/
#include <Adafruit_GFX.h>
#include <MCUFRIEND_kbv.h>
#include <TouchScreen.h>
#include <SPI.h>
#include <SD.h>

MCUFRIEND_kbv tft;

#define SD_CS 10
#define YP A3
#define XM A2
#define YM 9
#define XP 8
TouchScreen ts(XP, YP, XM, YM, 300);

#define BLACK   0x0000
#define BLUE    0x001F
#define RED     0xF800
#define GREEN   0x07E0
#define CYAN    0x07FF
#define MAGENTA 0xF81F
#define YELLOW  0xFFE0
#define WHITE   0xFFFF

void setup() {
  Serial.begin(115200);
  uint16_t id = tft.readID();
  Serial.print(F("LCD ID: 0x")); Serial.println(id, HEX);   // expect 0x9488 or 0x9486
  if (id == 0xD3D3 || id == 0x0000 || id == 0xFFFF) id = 0x9486; // fallback if read fails
  tft.begin(id);
  tft.setRotation(1);                       // landscape 480x320

  uint16_t cols[] = {RED, GREEN, BLUE, WHITE, BLACK};
  for (uint8_t i = 0; i < 5; i++) { tft.fillScreen(cols[i]); delay(500); }

  tft.fillScreen(BLACK);
  tft.setTextColor(YELLOW); tft.setTextSize(3);
  tft.setCursor(10, 10);  tft.println(F("Nano + 3.5in TFT"));
  tft.setTextColor(WHITE); tft.setTextSize(2);
  tft.print(F("ID: 0x")); tft.println(id, HEX);
  tft.print(F("Size: ")); tft.print(tft.width()); tft.print('x'); tft.println(tft.height());

  tft.drawRect(5, 100, 470, 210, CYAN);
  tft.fillCircle(100, 200, 40, MAGENTA);
  tft.fillRect(180, 160, 80, 80, GREEN);
  tft.drawLine(300, 120, 460, 300, RED);

  // SD test (SPI pins are shared with D10-D13 on the shield)
  tft.setCursor(10, 70);
  if (SD.begin(SD_CS)) { tft.setTextColor(GREEN); tft.print(F("SD: OK")); }
  else                 { tft.setTextColor(RED);   tft.print(F("SD: none/fail")); }
  tft.setTextColor(WHITE);
  tft.setCursor(250, 70); tft.print(F("Touch the screen"));
}

void loop() {
  TSPoint p = ts.getPoint();
  // touch shares LCD pins: restore them as outputs after reading
  pinMode(XM, OUTPUT); pinMode(YP, OUTPUT);
  if (p.z > 100 && p.z < 1000) {
    // Calibrated for this panel in rotation 1 (measured 4-corner values, 2026-12-18)
    int x = map(p.y, 943, 105, 0, tft.width());
    int y = map(p.x, 897, 157, 0, tft.height());
    Serial.print(F("raw x=")); Serial.print(p.x);
    Serial.print(F(" y=")); Serial.print(p.y);
    Serial.print(F(" z=")); Serial.println(p.z);
    tft.fillCircle(constrain(x, 0, tft.width() - 1), constrain(y, 0, tft.height() - 1), 4, YELLOW);
  }
}
