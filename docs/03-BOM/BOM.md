---
title: Bill of Materials
---

## Overview

This is the bill of materials for my spray board. I made it from the KiCad BOM export (bom_csv_grouped_by_value) and added the part numbers and datasheet links. The datasheet links go to the DigiKey page for each part. All the parts came from my own parts stock, so I did not need to order anything.

## Bill of Materials (as designed)

*Table 1: BOM from the schematic.*

| **Part Name / Description** | **Qty** | **Unit Cost** | **Total Cost** | **Manufacturer** | **Manufacturer #** | **Source** | **Datasheet** | **Schematic Reference Designators** |
|:--|:--:|:--|:--|:--|:--|:--|:--|:--|
| PIC18F57Q43 Curiosity Nano evaluation board | 1 | $0 | $0 | Microchip | DM164150 | Student stock | [DigiKey](https://www.digikey.com/en/products/result?keywords=DM164150) | U1 |
| 5 V 1 A linear regulator, TO-220 | 1 | $0 | $0 | Texas Instruments | LM7805CT/NOPB | Student stock | [DigiKey](https://www.digikey.com/en/products/result?keywords=LM7805CT%2FNOPB) | U2 |
| Logic-level N-MOSFET 55 V 47 A, TO-220 | 1 | $0 | $0 | Infineon | IRLZ44NPBF | Substituted, see Table 2 | [DigiKey](https://www.digikey.com/en/products/result?keywords=IRLZ44NPBF) | Q1 |
| Schottky diode 40 V 1 A, DO-41 | 1 | $0 | $0 | onsemi | 1N5819G | Substituted, see Table 2 | [DigiKey](https://www.digikey.com/en/products/result?keywords=1N5819G) | D1 |
| DC barrel jack 5.5 × 2.1 mm, THT | 1 | $0 | $0 | Würth Elektronik | 694106301002 | Student stock | [DigiKey](https://www.digikey.com/en/products/result?keywords=694106301002) | J1 |
| Fuse 1 A time-lag, 5 × 20 mm | 1 (+2 spare) | $0 | $0 | Littelfuse | 0218001.MXP | Student stock | [DigiKey](https://www.digikey.com/en/products/result?keywords=0218001.MXP) | F1 |
| Fuse clip 5 × 20 mm, PCB mount | 2 | $0 | $0 | Keystone | 3517 | Student stock | [DigiKey](https://www.digikey.com/en/products/result?keywords=3517) | F1 |
| Box header 2 × 4, 2.54 mm, vertical | 1 | $0 | $0 | Würth Elektronik | 61200821621 | Student stock | [DigiKey](https://www.digikey.com/en/products/result?keywords=61200821621) | J2 |
| Terminal block 2-pos, 5.08 mm | 1 | $0 | $0 | Phoenix Contact | 1715721 | Student stock | [DigiKey](https://www.digikey.com/en/products/result?keywords=1715721) | J5 |
| Tactile switch 6 × 6 mm, THT | 1 | $0 | $0 | Omron | B3F-1000 | Student stock | [DigiKey](https://www.digikey.com/en/products/result?keywords=B3F-1000) | SW1 |
| LED 3 mm red | 1 | $0 | $0 | generic | — | Student stock | n/a | D2 |
| LED 3 mm green | 1 | $0 | $0 | generic | — | Student stock | n/a | D3 |
| Pin header 1 × 2, 2.54 mm + jumper shunt | 1 | $0 | $0 | generic | — | Student stock | n/a | JP1 |
| Pin header 1 × 6, 2.54 mm | 1 | $0 | $0 | generic | — | Student stock | n/a | J4 |
| Pin header 1 × 28 / socket for Curiosity Nano | 2 | $0 | $0 | generic | — | Student stock | n/a | U1 |
| Aluminum electrolytic 100 µF 25 V, 2.5 mm pitch | 1 | $0 | $0 | Panasonic | EEU-FR1E101 | Student stock | [DigiKey](https://www.digikey.com/en/products/result?keywords=EEU-FR1E101) | C3 |
| Aluminum electrolytic 10 µF 16 V, 2.0 mm pitch | 1 | $0 | $0 | generic | — | Student stock | n/a | C4 |
| Ceramic capacitor 0.33 µF 50 V | 1 | $0 | $0 | generic | — | Student stock | n/a | C1 |
| Ceramic capacitor 0.1 µF 50 V X7R | 2 | $0 | $0 | TDK | FG28X7R1H104KNT06 | Student stock | [DigiKey](https://www.digikey.com/en/products/result?keywords=FG28X7R1H104KNT06) | C2, C5 |
| Ceramic capacitor 1 µF 50 V | 1 | $0 | $0 | generic | — | Student stock | n/a | C6 |
| Resistor 1 kΩ 1/4 W | 3 | $0 | $0 | generic | — | Student stock | n/a | R1, R2, R9 |
| Resistor 2.0 kΩ 1/4 W | 1 | $0 | $0 | generic | — | Student stock | n/a | R3 |
| Resistor 220 Ω 1/4 W | 1 | $0 | $0 | generic | — | Student stock | n/a | R4 |
| Resistor 100 kΩ 1/4 W | 1 | $0 | $0 | generic | — | Student stock | n/a | R5 |
| Resistor 2.2 kΩ 1/4 W | 1 | $0 | $0 | generic | — | Student stock | n/a | R6 |
| Resistor 10 kΩ 1/4 W | 1 | $0 | $0 | generic | — | Student stock | n/a | R7 |
| Resistor 470 Ω 1/4 W | 1 | $0 | $0 | generic | — | Student stock | n/a | R8 |
| Test point (THT pad, wire loop) | 8 | $0 | $0 | — | — | Student stock | n/a | TP1–TP8 |
| 12 V solenoid valve (off-board load) | 1 | $0 | $0 | Adafruit | 412 | Student stock | [DigiKey](https://www.digikey.com/en/products/result?keywords=Adafruit%20412) | (on J5) |
| Custom 2-layer PCB, 97 × 78 mm | 1 | $0 | $0 | JLCPCB | — | Class PCB order | n/a | — |

## Parts I changed

Some parts on the final board are different from the schematic because I used what I had. They all fit the same footprint.

*Table 2: Changed parts.*

| Ref | Designed | Fitted | Source | Notes |
|:--|:--|:--|:--|:--|
| Q1 | IRLZ44NPBF | 30N06LE | Student stock | Logic-level, same pinout |
| D1 | 1N5819G | 1N4007 | Student stock | Slower, so PWM stays at 1 kHz |
| C1 | 0.33 µF | 0.33 µF ceramic (code 334) | Student stock | As designed |
| C3 | EEU-FR1E101 | 100 µF 25 V electrolytic | Student stock | Same value and pitch |
| R6 | 2.2 kΩ | 2.0 kΩ | Student stock | Close enough |
| R8 | 470 Ω | 2 × 1 kΩ in parallel (500 Ω) | Student stock | Two resistors in the same holes |
| R3 | 2.0 kΩ, DNP by default | fitted, 2.0 kΩ | Student stock | TX to the Master is about 3.3 V, still reads as high |
| JP1 | header + shunt | header pins bridged with a wire | — | Always on |
| Load | 12 V solenoid (Adafruit 412) | 9–12 V push/pull solenoid | Student stock | Similar solenoid. I also tested with a small DC motor at first |

## Purchase Requests

I didn't submit an order form because I already had all the parts.
