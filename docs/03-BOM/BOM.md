---
title: Bill of Materials
---

## Overview

This is the complete bill of materials for the Spray Actuator board. It was generated from the KiCad schematic (`bom_csv_grouped_by_value`) and then completed with manufacturer part numbers, sources and the parts actually fitted.
Every part on the schematic is listed, including parts taken from the TECH 162 stock and from the lab kit, plus the debugging and error-proofing hardware (test points, jumper, headers, fuse).

> **Cost column:** fill in the unit costs from the submitted Class Order Form(s). Parts marked *TECH 162 / kit* came from lab stock or the starter kit at no project cost.

## Bill of Materials (as designed)

*Table 1: Bill of materials grouped by value.*

| **Part Name / Description** | **Qty** | **Unit Cost** | **Total Cost** | **Manufacturer** | **Manufacturer #** | **Source** | **Schematic Reference Designators** |
|:--|:--:|:--|:--|:--|:--|:--|:--|
| PIC18F57Q43 Curiosity Nano evaluation board | 1 | | | Microchip | DM164150 | Microchip / DigiKey | U1 |
| 5 V 1 A linear regulator, TO-220 | 1 | | | Texas Instruments | LM7805CT/NOPB | DigiKey | U2 |
| Logic-level N-MOSFET 55 V 47 A, TO-220 | 1 | | | Infineon | IRLZ44NPBF | DigiKey | Q1 |
| Schottky diode 40 V 1 A, DO-41 | 1 | | | onsemi | 1N5819G | DigiKey | D1 |
| DC barrel jack 5.5 × 2.1 mm, THT | 1 | | | Würth Elektronik | 694106301002 | DigiKey | J1 |
| Fuse 1 A time-lag, 5 × 20 mm | 1 (+2 spare) | | | Littelfuse | 0218001.MXP | DigiKey | F1 |
| Fuse clip 5 × 20 mm, PCB mount | 2 | | | Keystone | 3517 | DigiKey | F1 |
| Box header 2 × 4, 2.54 mm, vertical | 1 | | | Würth Elektronik | 61200821621 | DigiKey | J2 |
| Terminal block 2-pos, 5.08 mm | 1 | | | Phoenix Contact | 1715721 | DigiKey | J5 |
| Tactile switch 6 × 6 mm, THT | 1 | | | Omron | B3F-1000 | TECH 162 / kit | SW1 |
| LED 3 mm red | 1 | | | generic | — | TECH 162 / kit | D2 |
| LED 3 mm green | 1 | | | generic | — | TECH 162 / kit | D3 |
| Pin header 1 × 2, 2.54 mm + jumper shunt | 1 | | | generic | — | TECH 162 | JP1 |
| Pin header 1 × 6, 2.54 mm | 1 | | | generic | — | TECH 162 | J4 |
| Pin header 1 × 28 / socket for Curiosity Nano | 2 | | | generic | — | TECH 162 | U1 |
| Aluminum electrolytic 100 µF 25 V, 2.5 mm pitch | 1 | | | Panasonic | EEU-FR1E101 | DigiKey | C3 |
| Aluminum electrolytic 10 µF 16 V, 2.0 mm pitch | 1 | | | generic | — | TECH 162 / kit | C4 |
| Ceramic capacitor 0.33 µF 50 V | 1 | | | generic | — | TECH 162 / kit | C1 |
| Ceramic capacitor 0.1 µF 50 V X7R | 2 | | | TDK | FG28X7R1H104KNT06 | DigiKey | C2, C5 |
| Ceramic capacitor 1 µF 50 V | 1 | | | generic | — | TECH 162 / kit | C6 |
| Resistor 1 kΩ 1/4 W | 3 | | | generic | — | TECH 162 / kit | R1, R2, R9 |
| Resistor 2.0 kΩ 1/4 W (**DNP**) | 0 | | | generic | — | — | R3 |
| Resistor 220 Ω 1/4 W | 1 | | | generic | — | TECH 162 / kit | R4 |
| Resistor 100 kΩ 1/4 W | 1 | | | generic | — | TECH 162 / kit | R5 |
| Resistor 2.2 kΩ 1/4 W | 1 | | | generic | — | TECH 162 / kit | R6 |
| Resistor 10 kΩ 1/4 W | 1 | | | generic | — | TECH 162 / kit | R7 |
| Resistor 470 Ω 1/4 W | 1 | | | generic | — | TECH 162 / kit | R8 |
| Test point (THT pad, wire loop) | 8 | | | — | — | PCB pad | TP1–TP8 |
| 12 V solenoid valve (off-board load) | 1 | | | Adafruit | 412 | Adafruit | (on J5) |
| Custom 2-layer PCB, 97 × 78 mm | 1 | | | JLCPCB | — | JLCPCB | — |

## As-built substitutions

The board was assembled with the parts below where the designed part was not available in time. All substitutions are pin- and footprint-compatible.

*Table 2: Parts fitted on the built board that differ from Table 1.*

| Ref | Designed | Fitted | Source | Notes |
|:--|:--|:--|:--|:--|
| Q1 | IRLZ44NPBF | 30N06LE | lab stock | Logic-level, same TO-220 G-D-S pinout |
| D1 | 1N5819G | 1N4007 | starter kit | Slower diode → PWM kept at ~1 kHz |
| F1 | 1 A T 5×20 mm + 2× Keystone 3517 | 2 A axial pico fuse, soldered across the clip holes | Micro Center | Clips not available in time |
| C1 | 0.33 µF | 0.33 µF ceramic (code 334) | Inland ceramic capacitor kit | As designed |
| C3 | EEU-FR1E101 | 100 µF 25 V electrolytic | Micro Center | Same value and pitch |
| R6 | 2.2 kΩ | 2.0 kΩ | lab stock | LED slightly brighter, no functional change |
| R8 | 470 Ω | 2 × 1 kΩ in parallel (500 Ω) | starter kit | Both resistors in the same two holes |
| R3 | 2.0 kΩ DNP | not fitted | — | Master runs at 5 V logic, so no divider |
| JP1 | header + shunt | header pins bridged with a wire | — | Permanently enabled |
| J2 | Würth box header | 2 × 4 straight male header | lab stock | Same pinout; no polarity key |
| Load | 12 V solenoid | 3–6 V DC pump motor + 100 nF across its terminals | starter kit | Duty capped in firmware |

## Purchase requests

The order form(s) submitted for approval are kept with this datasheet in the [Resources](../09-Resources/Resources.md) page (one Class Order Form per vendor).
