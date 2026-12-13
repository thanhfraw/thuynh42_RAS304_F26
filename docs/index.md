---
title: Thanh Huynh — Spray Actuator Datasheet
---
<center>
<font size= "6">Thanh Huynh (TTH) Datasheet</font><br>
as part of<br>
<font size= "8">OpenField</font><br>
for<br>
<font size= "5">Team 101 — ASU RAS 304, Fall 2026</font><br>
</center>

## Introduction

This datasheet documents my individual subsystem for the team project: the **Spray Actuator** board.
It collects everything needed to understand, build, test and improve the board: the block diagram, the component choices, the bill of materials, the schematic, the power budget, the PCB, the microcontroller code and a "Version 2.0" review based on what I learned while assembling and testing it.

### Project Summary

**OpenField** is Team 101's small field-robot platform. Each team member builds one subsystem board around a PIC18F57Q43 Curiosity Nano, and the boards talk to the team's **Master** board over UART through a shared 8-pin ribbon header.
My board is the **actuator end of the system**: when the Master decides that spraying is needed (from the sensor data collected by my teammates), it sends a command over UART and my board switches the spray actuator on, with a soft start and a power limit, and reports its status back.
The team report is here: [Team 101 report website](https://ras4-f26-2028-team-1.github.io/RAS304-F26-team1.github.io/).

### My Contribution

| Area | What I designed and built |
|:--|:--|
| Power | 9–12 V barrel-jack input, fuse, LM7805 5 V regulator for the microcontroller |
| Actuator driver | Low-side logic-level MOSFET switch with flyback diode, PWM-controlled from the PIC |
| Communication | UART link to the Master board on the team header J2 (pins 5, 7, 8) |
| Debug | Test points, two status LEDs, a debounced pushbutton, an enable jumper and a 6-pin expansion header |
| Firmware | PIC18F57Q43 code: soft-start PWM, power cap, button control, UART command/status protocol |

### Navigating this datasheet

| Page | Content |
|:--|:--|
| [Block Diagram](01-Block-Diagram/Block-Diagram.md) | How the subsystem is organized and how each block meets the requirements |
| [Component Selection](02-Component-Selection/Component-Selection.md) | Decisions for each major part, final summary table, PIC pin / peripheral configuration |
| [Bill of Materials](03-BOM/BOM.md) | Full BOM, as designed and as built |
| [Schematic](04-Schematic/schematic.md) | Final schematic (image + PDF) and how it works |
| [Power Budget](05-Power-Budget/Power-Budget.md) | Current and power estimates per rail, conclusions |
| [PCB](06-PCB/PCB.md) | Board layout, renders, Gerbers, ECAD project, assembled board |
| [Microcontroller Code](07-Microcontroller-Code/Microcontroller-Code.md) | Firmware, UART protocol, how to build and program it |
| [Hardware V2.0](08-Hardware-V2/Hardware-V2.md) | What I would change in the next revision and why |
| [Resources](09-Resources/Resources.md) | All downloads in one place |
