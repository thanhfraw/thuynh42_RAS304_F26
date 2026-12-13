---
title: Component Selection
---

## Overview

Each major part was chosen against the subsystem requirements: run from a 9–12 V field supply, give the microcontroller a clean 5 V rail, switch the spray actuator from a 5 V logic pin, survive a short or a stalled actuator, and be easy to solder (through-hole only) and debug.
This page explains each decision, records the changes made since the first submission, and lists the final microcontroller configuration.

## Final Major Components (summary)

*Table 1: Final major components. Passive parts, LEDs, pushbuttons, headers and test points are listed in the [BOM](../03-BOM/BOM.md).*

| Function | Designed part | Part fitted on the built board | Key reason |
|:--|:--|:--|:--|
| Microcontroller | Microchip PIC18F57Q43 Curiosity Nano | Same | Team-standard MCU, on-board USB programmer/debugger, UART with PPS |
| 5 V regulator | TI LM7805CT (TO-220) | LM7805 (TO-220) | Simple, robust, accepts 9–12 V, ample current for the logic rail |
| Actuator switch | Infineon IRLZ44NPBF logic-level N-MOSFET | 30N06LE logic-level N-MOSFET | Fully on at 5 V gate drive, very low R<sub>DS(on)</sub>, TO-220 |
| Flyback diode | 1N5819 Schottky | 1N4007 rectifier | Clamp actuator turn-off spike (see trade-off below) |
| Input fuse | Littelfuse 0218001.MXP 1 A T 5×20 mm + 2× Keystone 3517 clips | 5×20 mm glass fuse in Keystone-style clips | Short-circuit protection of supply and traces |
| Power input | Würth 694106301002 barrel jack | Same | Standard 5.5 × 2.1 mm through-hole jack |
| Team connector | Würth 61200821621 2×4 box header | 2×4 box header | Team-standard 8-pin ribbon cable |
| Actuator | 12 V solenoid valve (Adafruit #412) | 9–12 V push/pull solenoid | Spray output |

## Decisions

### 1. Actuator driver: logic-level MOSFET (low side)

| Option | Pros | Cons |
|:--|:--|:--|
| **Logic-level N-MOSFET (IRLZ44N / 30N06LE)** | Fully enhanced at 5 V gate, milliohm R<sub>DS(on)</sub>, almost no heat at < 2 A, cheap, through-hole | Single direction only; needs a flyback diode and gate pull-down |
| NPN Darlington (TIP120) | Very common, easy to drive | ~1 V+ saturation drop → heat and less actuator voltage |
| Relay module | Electrical isolation | Slow, cannot PWM, needs its own driver and flyback diode, noisy |
| H-bridge IC (L298N, DRV8871) | Can reverse a motor | Overkill for an on/off valve, more parts, extra pins |

**Choice:** logic-level N-MOSFET as a low-side switch.
**Rationale:** the spray actuator only needs to be on or off (or, for a pump, a controlled speed), which a single MOSFET does with the lowest loss and part count. A 220 Ω gate resistor limits the gate-charge current from the PIC pin, and a gate pull-down keeps the actuator off while the PIC is in reset or being programmed.
**Change since the first submission:** the IRLZ44N was not available when assembling, so a **30N06LE** (also logic-level, 60 V, TO-220, same pinout G-D-S) was fitted. No layout change was needed.

### 2. Flyback diode

| Option | Pros | Cons |
|:--|:--|:--|
| **1N5819 Schottky** (designed) | Fast, low forward drop; good for high-frequency PWM | Had to be ordered |
| **1N4007** (fitted) | Available in the lab kit, 1 A / 1000 V | Slow reverse recovery |

**Choice:** 1N5819 in the design; **1N4007 on the built board**. Because the 1N4007 recovers slowly, the firmware keeps the PWM frequency at about **1 kHz** instead of a silent 20 kHz. Returning to a Schottky is listed in [Hardware V2.0](../08-Hardware-V2/Hardware-V2.md).

### 3. 5 V regulation

| Option | Pros | Cons |
|:--|:--|:--|
| **LM7805 linear** | Two capacitors, no layout sensitivity, very robust | Wastes (VIN − 5 V) × I as heat |
| Buck converter module | High efficiency | Breakout module (needs approval), switching noise, layout-sensitive |
| Curiosity Nano USB power | No parts | Board would only work tethered to a PC |

**Choice:** LM7805. The 5 V load is small (about 35 mA, see [Power Budget](../05-Power-Budget/Power-Budget.md)), so the dissipation is only 0.14–0.25 W and no heatsink is needed. The actuator current never passes through the regulator.

### 4. Input protection

**Choice:** a 1 A time-lag 5×20 mm fuse in two Keystone 3517 clips, as designed. The fuse is **removable**, so a blown fuse is replaced without soldering, and the time-lag type rides through the solenoid's turn-on current while still opening on a short. The fuse fitted on the built board is a 5×20 mm glass fuse from student stock in the same clips.

### 5. Actuator

The final board drives a **9–12 V solenoid**, which is the spray valve's actuator: energized = spray, de-energized = closed. During bring-up, before the solenoid was available, the driver was tested with a small 3–6 V DC motor; this is why the firmware has a soft start and a PWM duty cap. With the solenoid, the same cap acts as a **reduced holding drive**: a solenoid needs full voltage to pull in, but much less to hold, so the lower average voltage cuts coil heating and supply current.

## Microcontroller (MCC) Configuration — PIC18F57Q43

The firmware sets the registers directly (no MCC-generated files), but the configuration is equivalent to the following MCC setup:

*Table 2: Clock and peripherals.*

| Module | Setting |
|:--|:--|
| Clock | HFINTOSC, 64 MHz (`RSTOSC = HFINTOSC_64MHZ`), no external oscillator |
| WDT | Off |
| MCLR | External MCLR enabled, LVP on (programming over the Nano's USB debugger) |
| UART1 | Asynchronous 8-bit, **9600 baud** (BRG = 416, BRGS = 0), TX and RX enabled |
| PWM | Software PWM on RB3, 100 steps × 10 µs ≈ **1 kHz**, duty 0–60 % with soft start |
| PPS | U1TX → **RC2** (J2 pin 5) and **RF0** (USB virtual COM); U1RX ← **RC3** (J2 pin 7, team mode) or **RF1** (USB virtual COM, bench mode) |
| RC3 input | Weak pull-up on (WPUC3), TTL input level (INLVLC3 = 0) |

*Table 3: Pin usage.*

| Pin | Curiosity Nano pin | Direction | Function | Net |
|:--|:--:|:--|:--|:--|
| RB3 | 47 | Digital out | Actuator PWM / enable → JP1 → R4 → Q1 gate | SPRAY_GPIO |
| RC2 | 7 | Digital out (UART1 TX) | Status to the Master, through R2 1 kΩ to J2 pin 5 | SPRAY_TX |
| RC3 | 8 | Digital in (UART1 RX) | Commands from the Master, from J2 pin 7 through R1 1 kΩ | SPRAY_RX |
| RD5 | 39 | Digital in | SW1, active low, 10 kΩ pull-up + RC debounce | BTN_N |
| RD6 | 40 | Digital out | D3 green debug LED (on while spraying) | DBG_LED |
| RF0 / RF1 | 3 / 4 | UART1 TX / RX | Nano USB virtual COM port (laptop terminal) | on-board |
| RA0, RA1, RA2, RA5 | 43, 44, 45, 48 | Unused | Brought out to expansion header J4 | EXP |
| VTG | 51 | Power in | Board +5 V rail | +5V |
| VOFF | 55 | — | Tied to GND, disables the Nano's own regulator | GND |
