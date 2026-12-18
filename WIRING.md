# Arduino Nano <-> 3.5" TFT shield (ILI9488/9486) wiring

Use female-to-male jumper wires from the shield's header pins to the Nano. Power off while wiring.
Touch uses the same wires as the LCD (no extra wires).

## Header J4 (5 pins, control)
| Shield pin | Nano pin |
|---|---|
| LCD_RST | A4 |
| LCD_CS  | A3 |
| LCD_RS  | A2 |
| LCD_WR  | A1 |
| LCD_RD  | A0 |

## Header J2 (data, 6 pins)
| Shield pin | Nano pin |
|---|---|
| LCD_D2 | D2 |
| LCD_D3 | D3 |
| LCD_D4 | D4 |
| LCD_D5 | D5 |
| LCD_D6 | D6 |
| LCD_D7 | D7 |

## Header J1 (6 pins)
| Shield pin | Nano pin |
|---|---|
| LCD_D0 | D8 |
| LCD_D1 | D9 |
| SD_CS  | D10 |
| SD_DI  | D11 |
| SD_DO  | D12 |
| SD_SCK | D13 |

## Header J3 (power)
| Shield pin | Nano pin |
|---|---|
| GND | GND |
| GND | GND (either one is enough) |
| 5V  | 5V |
| 3V3 | not connected |

```
 Shield J4: RST RS... -> A4 A3 A2 A1 A0     (RST,CS,RS,WR,RD in that order)
 Shield J2: D2..D7   -> D2..D7
 Shield J1: D0 D1 SD_CS DI DO SCK -> D8 D9 D10 D11 D12 D13
 Shield J3: GND, 5V  -> GND, 5V
```
