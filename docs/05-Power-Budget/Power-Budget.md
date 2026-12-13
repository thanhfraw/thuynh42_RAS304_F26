---
title: Power Budget
---

## Overview

I made a power budget to figure out how much current my board needs, so I could pick the regulator, the fuse and the power supply. My board has two rails: VIN (9-12 V) for the solenoid and 5 V from the LM7805 for the PIC. I used the class template and added a 25% safety margin.

Spreadsheet: [Huynh_Thanh_Team101_Power_Budget.xlsx](Huynh_Thanh_Team101_Power_Budget.xlsx)

These numbers are estimates from datasheets, not measured.

## Major Components

| Component | Part number | Voltage | Qty | Max current (mA) |
|:--|:--|:--|:--:|--:|
| Curiosity Nano | DM164150 | 5 V | 1 | 50 |
| Solenoid | 9-12 V solenoid | 9-12 V | 1 | 300 |
| MOSFET | 30N06LE | - | 1 | ~0 |

## 5 V Rail

| Load | Current (mA) |
|:--|--:|
| Curiosity Nano | 50 |
| Green LED | 6 |
| Button pull-up | 0.5 |
| J4 extra header | 20 |
| **Subtotal** | **76.5** |
| With 25% margin | **95.6** |
| LM7805 max | 1000 |
| **Left over** | **about 904** |

## VIN Rail

| Load | Current (mA) |
|:--|--:|
| Solenoid | 300 |
| Red LED | 4 |
| LM7805 (5 V rail + 8 mA for the regulator) | 103.6 |
| **Subtotal** | **407.6** |
| With 25% margin | **about 510** |
| Fuse | 1000 |
| **Left over** | **about 490** |

## Regulator and Power Source

| Rail | Needed (with 25% margin) | Regulator or source choice | Max current |
|:--|--:|:--|--:|
| 5 V | 95.6 mA | LM7805CT linear regulator | 1000 mA |
| VIN 9-12 V | about 510 mA | 12 V 1 A wall adapter (Adafruit 798) | 1000 mA |

I compared regulator and power source options on the [Component Selection](../02-Component-Selection/Component-Selection.md) page.

**External power source check:** the 12 V 1 A adapter powers both rails at the same time (the LM7805 runs off VIN). Total needed is about 510 mA, so there is about 490 mA left over, which is not negative.

**Battery life:** my final design uses a wall adapter, not a battery, so there is no battery life to calculate. If a 9 V battery (about 500 mAh) were used, it would only last about 500 / 510 = about 1 hour with everything on.

## Conclusions

* The 5 V rail only uses about 10% of what the LM7805 can give, so it is fine.
* The LM7805 turns the extra voltage into heat. At 12 V that is about 0.67 W at worst, which is OK without a heatsink.
* The solenoid uses the most current, which is why it runs from VIN and not from the 5 V regulator.
* A 1 A fuse is enough for the solenoid and still leaves some room.
* The power supply should be 9-12 V and at least 0.6 A.
