---
title: Schematic
---

# Spray Subsystem - Schematic

## Overview

This is the final schematic for my spray subsystem for OpenField (Team 101). The board gets spray commands from the Master over UART and turns a solenoid on and off with a MOSFET. It runs from 9-12 V, and an LM7805 makes 5 V for the PIC.

[**Download Schematic PDF**](Huynh_Thanh_Team101_Schematic.pdf){ .md-button .md-button--primary }

![Final schematic](Huynh_Thanh_Team101_Schematic.png)
**Figure 1:** Final schematic (click to zoom in or download the PDF).

## Design Summary

| Part of the circuit | What it does |
|:--|:--|
| U1 Curiosity Nano | PIC18F57Q43. Gets 5 V on VTG, VOFF is tied to GND. |
| J1, F1 | 9-12 V barrel jack and a 5x20 mm fuse in clips. |
| U2 LM7805 | Makes 5 V. C1 and C2 are the regulator caps, C3 (100 µF) is on VIN, C4 and C5 are on 5 V. |
| Q1, R4, R5 | MOSFET that switches the solenoid. R4 (220 Ω) is the gate resistor and R5 (100 kΩ) keeps it off at reset. |
| D1 | Flyback diode across the solenoid. |
| J5, D2 | Solenoid connector and a red LED that is on when the solenoid is on. |
| J2, R1, R2, R3 | UART to the Master with 1 kΩ resistors. R3 can make a divider for a 3.3 V Master. |
| SW1, R7, R9, C6 | Pushbutton with a pull-up and an RC debounce. |
| D3, R8 | Green debug LED on RD6. |
| JP1 | Jumper between the PIC pin and the MOSFET, used for testing. |
| TP1-TP8 | Test points on VIN, 5 V, GND, the gate signal, the solenoid and UART. |
| J4 | Extra header with 5 V, GND and 4 unused PIC pins. |

### Team Connector (J2)

| J2 pin | Signal | Direction |
|:--:|:--|:--|
| 5 | Spray TX → Master RX | Spray → Master |
| 7 | Master TX → Spray RX | Master → Spray |
| 8 | GND | Ground |
| 1-4, 6 | Not used | - |

## How It Works

**Communication.** The Master sends a command over UART and my PIC reads it on RC3. My board replies on RC2. The 1 kΩ resistors on both lines protect the pins if something is wired wrong. On my board R3 is installed, so the TX signal going to the Master is about 3.3 V, which is still read as high.

**Switching the solenoid.** RB3 drives the gate of Q1. The solenoid is between VIN and the MOSFET drain, so when Q1 turns on, current flows through the solenoid. I used a logic-level MOSFET so it turns fully on with 5 V. R5 pulls the gate low so the solenoid doesn't turn on by accident when the PIC is starting up.

**Flyback diode.** A solenoid is a coil, so when it turns off it makes a voltage spike. D1 gives that current somewhere to go so it doesn't damage Q1.

**Power.** The solenoid runs on VIN and everything else runs on 5 V from the LM7805. This way the solenoid doesn't affect the PIC's power. The fuse protects the board if there is a short.

**Testing.** I added test points, two LEDs, a button and JP1 so I could test each part of the board on its own. These helped a lot when I was debugging the board.

## Changes on the Final Board

| Ref | Schematic | On the board |
|:--|:--|:--|
| Q1 | IRLZ44N | 30N06LE |
| D1 | 1N5819 | 1N4007 |
| R6 | 2.2 kΩ | 2.0 kΩ |
| R8 | 470 Ω | 2 x 1 kΩ in parallel |
| R3 | DNP | 2.0 kΩ installed |
| JP1 | Jumper | Wire between the two pins |

## Verification

The schematic passes KiCad ERC with 0 errors and 0 warnings.

## Resources

- [Download Schematic PDF](Huynh_Thanh_Team101_Schematic.pdf)
- The KiCad project and Gerbers are on the [PCB page](../06-PCB/PCB.md).
