---
title: Component Selection
---

## Overview

For my board I needed parts that could run from 9-12 V, give the PIC 5 V, switch a solenoid from a 5 V pin, and be easy to hand solder. I used only through-hole parts. Some parts were changed during assembly because I used what I already had in my parts stock.

## Final Major Components

| Function | Designed part | Part on the final board |
|:--|:--|:--|
| Microcontroller | PIC18F57Q43 Curiosity Nano | Same |
| 5 V regulator | LM7805 (TO-220) | Same |
| Solenoid switch | IRLZ44N MOSFET | 30N06LE MOSFET |
| Flyback diode | 1N5819 | 1N4007 |
| Fuse | 1 A slow-blow 5x20 mm in clips | 5x20 mm glass fuse in clips |
| Power jack | Wurth 694106301002 | Same |
| Team connector | 2x4 box header | Same |
| Actuator | 12 V solenoid | 9-12 V solenoid |

## Solenoid Driver

| Option | Pros | Cons |
|:--|:--|:--|
| Logic-level MOSFET | Turns fully on at 5 V, gets barely warm, cheap | Only one direction |
| TIP120 transistor | Common and easy to use | Big voltage drop, gets hot |
| Relay | Isolated | Slow, can't do PWM, needs its own driver |

**Choice:** logic-level MOSFET.

**Rationale:** The solenoid only needs to turn on and off, so one MOSFET is enough. I first picked the IRLZ44N but used a 30N06LE on the final board because I had it. Both are logic-level and have the same pinout. There is a 220 Ω gate resistor and a 100 kΩ pull-down so the solenoid stays off when the PIC is resetting.

## Flyback Diode

**Choice:** 1N5819 in the design, 1N4007 on the board.

**Rationale:** The solenoid makes a voltage spike when it turns off, so it needs a diode across it. The 1N5819 is faster, but I only had a 1N4007. Because the 1N4007 is slow, I kept the PWM at around 1 kHz.

## 5 V Regulator

| Option | Pros | Cons |
|:--|:--|:--|
| LM7805 | Simple, only needs a few capacitors | Wastes some power as heat |
| Buck module | More efficient | More noise, it is a module |
| USB power | No extra parts | Only works plugged into a laptop |

**Choice:** LM7805.

**Rationale:** The 5 V side only uses around 35-100 mA, so the LM7805 doesn't get too hot and doesn't need a heatsink.

## Fuse

**Choice:** 5x20 mm fuse in two clips.

**Rationale:** The fuse can be swapped out without soldering if it blows. A slow-blow fuse is good because the solenoid pulls more current for a short moment when it turns on.

## MCC / Pin Configuration

I set the registers directly in my code instead of using MCC, but these are the settings:

| Setting | Value |
|:--|:--|
| Clock | Internal 64 MHz |
| UART1 | 9600 baud, 8N1 |
| UART1 TX | RC2 (to J2 pin 5) and RF0 (USB serial) |
| UART1 RX | RC3 (from J2 pin 7), weak pull-up on |
| PWM | Software PWM on RB3, about 1 kHz |

| Pin | Nano pin | Use |
|:--|:--:|:--|
| RB3 | 47 | Solenoid control (MOSFET gate) |
| RC2 | 7 | UART TX to Master |
| RC3 | 8 | UART RX from Master |
| RD5 | 39 | Pushbutton SW1 |
| RD6 | 40 | Green debug LED |
| RA0, RA1, RA2, RA5 | 43, 44, 45, 48 | Extra pins on J4 (not used) |
| VTG | 51 | 5 V from the board |
| VOFF | 55 | Tied to GND |
