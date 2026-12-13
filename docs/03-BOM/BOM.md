---
title: Bill of Materials
---

## Overview

This is the complete bill of materials for the Spray Actuator board. It was generated from the KiCad schematic (`bom_csv_grouped_by_value`) and then completed with manufacturer part numbers, sources and the parts actually fitted.
Every part on the schematic is listed, including parts taken from the TECH 162 stock and from the lab kit, plus the debugging and error-proofing hardware (test points, jumper, headers, fuse).

> **Sourcing:** every part on this board came from my own existing student parts stock (lab kits and parts already purchased), so no new purchase was needed and the project cost to the class is **$0**. The manufacturer part numbers below are the parts the design was made for, for anyone rebuilding the board.

## Bill of Materials (as designed)

*Table 1: Bill of materials grouped by value.*

| **Part Name / Description** | **Qty** | **Unit Cost** | **Total Cost** | **Manufacturer** | **Manufacturer #** | **Source** | **Schematic Reference Designators** |
|:--|:--:|:--|:--|:--|:--|:--|:--|
| PIC18F57Q43 Curiosity Nano evaluation board | 1 | $0 | $0 | Microchip | DM164150 | Student stock | U1 |
| 5 V 1 A linear regulator, TO-220 | 1 | $0 | $0 | Texas Instruments | LM7805CT/NOPB | Student stock | U2 |
| Logic-level N-MOSFET 55 V 47 A, TO-220 | 1 | $0 | $0 | Infineon | IRLZ44NPBF | Substituted, see Table 2 | Q1 |
| Schottky diode 40 V 1 A, DO-41 | 1 | $0 | $0 | onsemi | 1N5819G | Substituted, see Table 2 | D1 |
| DC barrel jack 5.5 × 2.1 mm, THT | 1 | $0 | $0 | Würth Elektronik | 694106301002 | Student stock | J1 |
| Fuse 1 A time-lag, 5 × 20 mm | 1 (+2 spare) | $0 | $0 | Littelfuse | 0218001.MXP | Substituted, see Table 2 | F1 |
| Fuse clip 5 × 20 mm, PCB mount | 2 | $0 | $0 | Keystone | 3517 | Substituted, see Table 2 | F1 |
| Box header 2 × 4, 2.54 mm, vertical | 1 | $0 | $0 | Würth Elektronik | 61200821621 | Substituted, see Table 2 | J2 |
| Terminal block 2-pos, 5.08 mm | 1 | $0 | $0 | Phoenix Contact | 1715721 | Student stock | J5 |
| Tactile switch 6 × 6 mm, THT | 1 | $0 | $0 | Omron | B3F-1000 | Student stock | SW1 |
| LED 3 mm red | 1 | $0 | $0 | generic | — | Student stock | D2 |
| LED 3 mm green | 1 | $0 | $0 | generic | — | Student stock | D3 |
| Pin header 1 × 2, 2.54 mm + jumper shunt | 1 | $0 | $0 | generic | — | Student stock | JP1 |
| Pin header 1 × 6, 2.54 mm | 1 | $0 | $0 | generic | — | Student stock | J4 |
| Pin header 1 × 28 / socket for Curiosity Nano | 2 | $0 | $0 | generic | — | Student stock | U1 |
| Aluminum electrolytic 100 µF 25 V, 2.5 mm pitch | 1 | $0 | $0 | Panasonic | EEU-FR1E101 | Student stock | C3 |
| Aluminum electrolytic 10 µF 16 V, 2.0 mm pitch | 1 | $0 | $0 | generic | — | Student stock | C4 |
| Ceramic capacitor 0.33 µF 50 V | 1 | $0 | $0 | generic | — | Student stock | C1 |
| Ceramic capacitor 0.1 µF 50 V X7R | 2 | $0 | $0 | TDK | FG28X7R1H104KNT06 | Student stock | C2, C5 |
| Ceramic capacitor 1 µF 50 V | 1 | $0 | $0 | generic | — | Student stock | C6 |
| Resistor 1 kΩ 1/4 W | 3 | $0 | $0 | generic | — | Student stock | R1, R2, R9 |
| Resistor 2.0 kΩ 1/4 W (**DNP**) | 0 | $0 | $0 | generic | — | Student stock | R3 |
| Resistor 220 Ω 1/4 W | 1 | $0 | $0 | generic | — | Student stock | R4 |
| Resistor 100 kΩ 1/4 W | 1 | $0 | $0 | generic | — | Student stock | R5 |
| Resistor 2.2 kΩ 1/4 W | 1 | $0 | $0 | generic | — | Student stock | R6 |
| Resistor 10 kΩ 1/4 W | 1 | $0 | $0 | generic | — | Student stock | R7 |
| Resistor 470 Ω 1/4 W | 1 | $0 | $0 | generic | — | Student stock | R8 |
| Test point (THT pad, wire loop) | 8 | $0 | $0 | — | — | Student stock | TP1–TP8 |
| 12 V solenoid valve (off-board load) | 1 | $0 | $0 | Adafruit | 412 | Substituted, see Table 2 | (on J5) |
| Custom 2-layer PCB, 97 × 78 mm | 1 | $0 | $0 | JLCPCB | — | Class PCB order | — |

## As-built substitutions

The board was assembled with the parts below where the designed part was not available in time. All substitutions are pin- and footprint-compatible.

*Table 2: Parts fitted on the built board that differ from Table 1.*

| Ref | Designed | Fitted | Source | Notes |
|:--|:--|:--|:--|:--|
| Q1 | IRLZ44NPBF | 30N06LE | Student stock | Logic-level, same TO-220 G-D-S pinout |
| D1 | 1N5819G | 1N4007 | Student stock | Slower diode → PWM kept at ~1 kHz |
| F1 | 1 A T 5×20 mm + 2× Keystone 3517 | 2 A axial pico fuse, soldered across the clip holes | Student stock | Clips not available in time |
| C1 | 0.33 µF | 0.33 µF ceramic (code 334) | Student stock | As designed |
| C3 | EEU-FR1E101 | 100 µF 25 V electrolytic | Student stock | Same value and pitch |
| R6 | 2.2 kΩ | 2.0 kΩ | Student stock | LED slightly brighter, no functional change |
| R8 | 470 Ω | 2 × 1 kΩ in parallel (500 Ω) | Student stock | Both resistors in the same two holes |
| R3 | 2.0 kΩ DNP | not fitted | — | Master runs at 5 V logic, so no divider |
| JP1 | header + shunt | header pins bridged with a wire | — | Permanently enabled |
| J2 | Würth box header | 2 × 4 straight male header | Student stock | Same pinout; no polarity key |
| Load | 12 V solenoid | 3–6 V DC pump motor + 100 nF across its terminals | Student stock | Duty capped in firmware |

## Purchase requests

No purchase request was needed: all components were already available in my student parts stock. Where a designed part was not in stock, a compatible part from the same stock was fitted instead (Table 2).
