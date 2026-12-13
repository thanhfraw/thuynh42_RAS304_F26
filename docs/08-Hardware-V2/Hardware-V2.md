---
title: Hardware V2.0
---

## Overview

Building, debugging and testing revision A of the Spray Actuator board showed what works well and what should change. The core architecture — 9–12 V input, LM7805 logic rail, logic-level low-side MOSFET, UART to the Master — worked as designed. Most problems were in **robustness, part availability and assembly-friendliness**. This page lists the changes I would make for a Version 2.0, in order of importance, with reference to the [schematic](../04-Schematic/schematic.md).

![Revision A schematic](../04-Schematic/Huynh_Thanh_Team101_Schematic.png)
**Figure 1:** Revision A schematic, referenced by designator below.

## Proposed changes

### 1. Reverse-polarity protection on the input (J1 → F1)

Rev A goes straight from the barrel jack through the fuse to VIN. A wall adapter with the opposite centre polarity, or swapped clip leads on a bench supply, would put −9 V across C3 (electrolytic), the LM7805 and, through the regulator, the Curiosity Nano. **V2.0:** add a **P-channel MOSFET ideal-diode** (or at minimum a series Schottky such as SS34) between F1 and VIN. The P-FET adds only a few millivolts of drop at 1 A, compared with ~0.4 V for a diode.

### 2. Make the enable jumper JP1 fail-safe

JP1 was meant to be "shunt fitted = normal". On the built board only the header was soldered, so the actuator could never turn on, and this took the longest to find. **V2.0:** replace JP1 with a **normally-closed solder jumper** (a cuttable trace with two pads) or a 0 Ω resistor. It is closed by default, and it can still be cut to isolate the actuator for debugging.

### 3. Fuse holder that can be sourced, or a resettable fuse

The 5×20 mm fuse in clips works, but it is large, it needs a matching fuse and two clips, and a blown fuse stops the robot until someone carries a spare. **V2.0:** use a **PTC resettable fuse** (e.g. a 1.1 A hold radial polyfuse), which resets by itself after a fault and takes far less board space.

### 4. Clearer TO-220 orientation and value marking

The LM7805 was soldered backwards on the first try. A thick line on the tab side is easy to misread on a vertical TO-220 footprint. **V2.0:** print **"TAB →"** and the pin names (**IN G OUT**, **G D S**) next to U2 and Q1, and add the resistor values (not only designators) on the silkscreen. The R5 = 100 Ω instead of 100 kΩ mistake would then have been visible at a glance.

### 5. Hardware PWM with a Schottky flyback diode

The firmware uses software PWM at ~1 kHz because the fitted 1N4007 recovers too slowly for higher frequencies. A DC motor driven this way whines audibly, a solenoid buzzes, and software PWM ties up the CPU. **V2.0:** route the gate to a pin used by the PIC's **PWM / CCP peripheral**, run at **20 kHz** (above hearing), and specify a **Schottky** flyback diode (1N5819 or SS34) with no substitute allowed in the BOM notes.

### 6. Bidirectional actuator option (H-bridge)

Q1 can switch the actuator only one way. That is fine for a solenoid valve, but a pump motor (an alternative spray actuator) could not be reversed to purge the line, and the board cannot meet the course's "bidirectional motor" verification. **V2.0:** footprint for a small H-bridge (e.g. **DRV8871**, 3.6 A, two logic inputs that also accept PWM) as an assembly option alongside the single MOSFET.

### 7. Level-safe UART interface

The UART lines rely on R1/R2 and an optional divider (R3) chosen by hand once the Master's logic level is known. This was still unresolved when the board was ordered, and with R3 fitted the 5 V Master only receives a 3.3 V high. **V2.0:** a bidirectional level shifter (BSS138 pair) or a 74LVC1T45 per line, so the board works with 3.3 V or 5 V Masters without rework.

### 8. Current sensing and status feedback

The Master currently only knows that a spray command was sent, not that the actuator actually runs. **V2.0:** add a **low-side shunt resistor** (e.g. 0.1 Ω) under Q1's source into a PIC ADC pin, to detect an open or stalled actuator and to report the actual current over UART. The input voltage should also be monitored through a divider (detects a low battery).

### 9. Smaller items

* Keyed **box header** footprint for J2 retained, but add "pin 1" and "8 = GND" text on the silkscreen next to it.
* Put **test-point loops** (Keystone 5000-series) instead of bare pads, so probe clips hold.
* Add a **5 V power LED**, so that a dead regulator is obvious without a multimeter.

## Summary

| # | Change | Problem it fixes |
|:--:|:--|:--|
| 1 | P-FET reverse-polarity protection | Board destroyed by a reversed supply |
| 2 | Normally-closed solder jumper for JP1 | Actuator silently disabled by a missing shunt |
| 3 | PTC resettable fuse | Large fuse + clips, needs spares |
| 4 | Pin names and values on silkscreen | Reversed LM7805, wrong R5 value |
| 5 | Hardware PWM at 20 kHz + Schottky | Audible whine, CPU tied up |
| 6 | Optional H-bridge | Cannot reverse a motor actuator |
| 7 | Level shifter on UART | Master logic level had to be resolved by hand |
| 8 | Actuator current and VIN sensing | No feedback that spraying really happens |
