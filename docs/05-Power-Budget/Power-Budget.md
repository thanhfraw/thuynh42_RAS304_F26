---
title: Power Budget
---

## Overview

The power budget estimates how much current each rail of the Spray Actuator board must deliver, so that the regulator, the fuse, the traces and the external supply could be sized before the PCB was ordered.
The board has two rails: **VIN** (9–12 V straight from the barrel jack, which powers the actuator) and **+5 V** (from the LM7805, which powers the microcontroller and logic). The budget follows the course template: every load, its maximum current, a subtotal, a 25 % safety margin, and the current left over.

The spreadsheet with all formulas: [Huynh_Thanh_Team101_Power_Budget.xlsx](Huynh_Thanh_Team101_Power_Budget.xlsx).

> Values are design estimates (datasheet maximums or worst-case calculations), not lab measurements. The DC-motor column covers the bring-up configuration; the final board uses the solenoid column.

## A. Major components

| Component | Part number | Supply range | Qty | Max current (mA) |
|:--|:--|:--|:--:|--:|
| PIC18F57Q43 Curiosity Nano (target side) | DM164150 | 1.8–5.5 V | 1 | 50 |
| Spray solenoid (final) | 9–12 V solenoid (Adafruit 412 class) | 9–12 V | 1 | 300 |
| DC motor (bring-up tests only) | 3–6 V brushed DC motor | 3–6 V (PWM-capped) | 1 | 1000 |
| Logic-level N-MOSFET (gate) | 30N06LE / IRLZ44NPBF | V<sub>GS</sub> 5 V | 1 | ≈ 0 |

## +5 V rail

| Load | Max current (mA) |
|:--|--:|
| PIC18F57Q43 Curiosity Nano (target side; the debugger is powered from USB) | 50 |
| D3 debug LED, (5 − 2.1) V / 500 Ω | 6 |
| SW1 pull-up, 5 V / 10 kΩ | 0.5 |
| J4 expansion header (reserved) | 20 |
| **Subtotal** | **76.5** |
| Safety margin | 25 % |
| **Total required on +5 V** | **95.6** |
| LM7805 rating | 1000 |
| **Remaining on +5 V** | **≈ 904** |

## VIN rail (9–12 V)

| Load | Bring-up — DC motor (mA) | Final — 9–12 V solenoid (mA) |
|:--|--:|--:|
| Actuator | 1000 | 300 |
| D2 "SPRAY ON" LED, (9 − 1.8) V / 2 kΩ | 4 | 4 |
| LM7805 input (+5 V total 95.6 + 8 mA quiescent) | 103.6 | 103.6 |
| **Subtotal** | **1107.6** | **407.6** |
| Safety margin | 25 % | 25 % |
| **Total required on VIN** | **≈ 1385** | **≈ 510** |
| Fuse | 1 A time-lag would open | 1 A time-lag |
| **Margin below 1 A fuse rating** | not enough | **≈ 490** |

## Conclusions

1. **The 5 V rail is lightly loaded.** At about 96 mA with margin, the LM7805 runs at under 10 % of its rating. The real limit is heat: the regulator dissipates (VIN − 5 V) × I = **0.38 W at 9 V** and **0.67 W at 12 V** in the worst case. With roughly 50–65 °C/W for a TO-220 in free air, that is a 20–45 °C rise, so **no heatsink is needed**, and in practice the board draws far less than the worst case.
2. **The actuator dominates the budget**, and it is on VIN, not on the regulator. This was the reason for powering the actuator directly from VIN and switching it with a MOSFET: actuator current never passes through, or loads down, the 5 V logic supply.
3. **The fuse follows the actuator.** For the 9–12 V solenoid (≈ 510 mA with margin) a **1 A time-lag** fuse leaves about 0.5 A of margin and rides through the coil's pull-in current. The DC motor used during bring-up could draw over 1 A at start-up, which is one reason it was only run from a current-limited bench supply and with a soft-start PWM ramp.
4. **External supply sizing:** a 9–12 V supply of at least **0.6 A** for the solenoid. During bring-up a bench supply limited to 0.5–1 A was used, which also protects the board while debugging.
5. **Traces:** the VIN and actuator paths were routed 1.5 mm wide, which is comfortably above what 1–1.5 A needs on 1 oz copper; all other nets carry under 100 mA.
6. **MOSFET losses are negligible:** at 1 A and an R<sub>DS(on)</sub> of a few tens of mΩ at 5 V gate drive, Q1 dissipates well under 0.1 W, so it needs no heatsink either.
