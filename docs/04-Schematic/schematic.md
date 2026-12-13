---
title: Schematic
---

# Spray Actuator Subsystem — Final Schematic

## Overview

This page presents the final schematic of my individual subsystem, the **Spray Actuator**, for the **OpenField** project (**Team 101**, designer Thanh Huynh — TTH).
The subsystem receives spray commands from the team's Master board over UART and drives the spray actuator (designed for a 12 V solenoid valve; built and verified with a small DC pump motor) through a logic-level MOSFET. It is powered from a 9–12 V DC input that also supplies a local 5 V rail for the microcontroller.

[**Download Final Schematic PDF**](Huynh_Thanh_Team101_Schematic.pdf){ .md-button .md-button--primary }

![Final schematic of the Spray Actuator subsystem](Huynh_Thanh_Team101_Schematic.png)
**Figure 1:** Final schematic — OpenField Spray Actuator subsystem, Team 101 (click to enlarge, or download the PDF for full resolution).

## Design Summary

| Function | Implementation |
|:--|:--|
| **Controller** | Microchip **PIC18F57Q43 Curiosity Nano** (U1), mounted on two 1×28 sockets. The external 5 V rail feeds the Nano's VTG pin, and VOFF is tied to GND. |
| **Power input** | **9–12 V DC** barrel jack (J1), with test point TP1 on the input rail (VIN). |
| **Fuse** | **Removable** 1 A time-lag 5×20 mm fuse (F1) in two Keystone 3517 clips, between the jack and the VIN rail. |
| **5 V regulator** | **LM7805** (U2, TO-220) with 0.33 µF input and 0.1 µF / 10 µF output capacitors, a 100 µF bulk capacitor on VIN, and 0.1 µF decoupling at the Nano. Test point TP2 on +5V. |
| **Solenoid driver** | **IRLZ44N** logic-level N-MOSFET (Q1) as a low-side switch. Gate driven from RB3 through the SPRAY_EN jumper (JP1) and a 220 Ω gate resistor, with a 100 kΩ gate pull-down so the solenoid stays off at reset. |
| **Flyback protection** | **1N5819** Schottky diode (D1) across the solenoid (cathode to VIN, anode to the MOSFET drain). |
| **Actuator** | **12 V solenoid** valve connected at the 2-pin screw terminal J5 (+ = VIN, − = MOSFET drain). A red "SPRAY ON" LED (D2, 2.2 kΩ) lights while the solenoid is energized. |
| **UART to Master** | Nano UART on RC2 (TX) / RC3 (RX) with 1 kΩ series resistors, through the 2×4 team ribbon header **J2**. R3 is an optional, unpopulated (DNP) level-shift resistor position. |
| **Debug LED** | Green debug LED (D3) on RD6 through a 470 Ω resistor. |
| **Pushbutton** | **Hardware-debounced** pushbutton (SW1) on RD5: 10 kΩ pull-up, 1 kΩ series resistor and 1 µF capacitor (RC debounce). |
| **Test points** | TP1 VIN, TP2 +5V, TP3/TP8 GND, TP4 SPRAY_EN, TP5 solenoid drain, TP6 SPRAY_RX, TP7 SPRAY_TX. |
| **Expansion header** | J4 (1×6): +5V, RA0, RA1, RA2, RA5, GND. |

### Team UART connector (J2)

| J2 pin | Signal | Direction |
|:--:|:--|:--|
| **5** | Spray TX → Master RX | Spray subsystem → Master |
| **7** | Master TX → Spray RX | Master → Spray subsystem |
| **8** | GND | Shared signal return |
| 1–4, 6 | Not used (reserved) | — |

## How the Schematic Meets the User Needs and Product Requirements

**1. Reliable spraying on command.** The Master board decides when to spray. My board listens on UART1 (RC3, from J2 pin 7) and answers on RC2 (to J2 pin 5). Both lines have **1 kΩ series resistors** (R1, R2), so a miswired cable or two outputs fighting each other cannot destroy either microcontroller. J2 pin 8 is the shared ground, without which the UART levels have no reference. The optional R3 position lets R2/R3 form a 1 k / 2 k divider (5 V → 3.33 V) if a 3.3 V Master is ever used; with the team's 5 V Master it is left empty.

**2. Switching the actuator from a 5 V logic pin.** RB3 drives the gate of **Q1**, a logic-level N-MOSFET used as a low-side switch: the actuator sits between VIN and the drain, and the source goes to ground. Because Q1 is fully on at V<sub>GS</sub> = 5 V, the actuator receives almost the whole supply with negligible loss. **R4 (220 Ω)** limits the gate-charging current spike seen by the PIC pin. **R5 (100 kΩ)** pulls the gate low, so the actuator is guaranteed off while the PIC is reset, being programmed, or unplugged — a safety requirement for a sprayer.

**3. Surviving inductive loads.** Both a solenoid and a motor store energy in their windings. When Q1 turns off, **D1** gives that current a path back to VIN instead of letting the drain voltage spike above Q1's rating.

**4. Speed / power control.** Because Q1 can be switched quickly, the firmware drives RB3 with PWM. The average actuator voltage is the supply times the duty cycle; this is how a 3–6 V pump can run safely from a 9–12 V supply, and how the spray can be soft-started.

**5. A stable logic supply from a field battery.** **U2 (LM7805)** produces 5 V from 9–12 V. **C1** (0.33 µF) and **C2** (0.1 µF) are the input/output capacitors required by the regulator datasheet, **C4** (10 µF) holds up the 5 V rail during load steps, **C5** (0.1 µF) decouples the Nano, and **C3** (100 µF) is the bulk reservoir on VIN that absorbs the actuator's current pulses. The Nano is powered on VTG with VOFF tied low, so it runs from the board instead of from USB.

**6. Protection.** **F1** opens on a short circuit or a stalled actuator before the supply, jack or traces are damaged.

**7. Testability.** The design includes, on purpose, everything needed to verify each block separately: **TP1–TP8** on every important net, **JP1** to disconnect the actuator from the PIC, **D2** ("SPRAY ON", lights when Q1 conducts), **D3** (firmware debug LED), and **SW1** with a hardware RC debounce (R7 10 kΩ pull-up, R9 1 kΩ, C6 1 µF) that lets the actuator be forced on without the Master. These were exactly the points used to find and fix the assembly errors described below.

## As-Built Changes

The PDF and image above are the design as ordered. The assembled board differs as follows; none of these need a PCB change:

| Ref | Schematic | Fitted | Reason |
|:--|:--|:--|:--|
| Q1 | IRLZ44N | 30N06LE | Availability; same pinout, also logic-level |
| D1 | 1N5819 | 1N4007 | Availability; PWM kept at ~1 kHz |
| F1 | 1 A T 5×20 mm in clips | 2 A axial fuse soldered across the clip pads | Clips not available; motor inrush |
| R6 | 2.2 kΩ | 2.0 kΩ | Value on hand |
| R8 | 470 Ω | 2 × 1 kΩ in parallel | Value on hand |
| JP1 | jumper header | pins bridged with wire | Header without a shunt is open (found during bring-up) |
| R3 | DNP | DNP | Master confirmed 5 V logic |
| J5 load | 12 V solenoid | 3–6 V DC pump motor, 100 nF across terminals | No solenoid available |

## Verification

The schematic passes KiCad ERC with **0 errors and 0 warnings**, and all 72 critical pin-to-net connections were checked against the netlist with 0 failures.

## Resources

- [Download Final Schematic PDF](Huynh_Thanh_Team101_Schematic.pdf)
- Full KiCad project and manufacturing files: see the [PCB page](../06-PCB/PCB.md).
