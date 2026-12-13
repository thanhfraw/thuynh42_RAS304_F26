---
title: Thanh Huynh - Spray Subsystem Datasheet
---
<center>
<font size= "6">Thanh Huynh (TTH) Datasheet</font><br>
as part of<br>
<font size= "8">OpenField</font><br>
for<br>
<font size= "5">Team 101 - ASU RAS 304, Fall 2026</font><br>
</center>

## Introduction

This is my individual datasheet for RAS 304. It covers the spray subsystem board that I designed, built and tested for our team project.

### Project Summary

Our team project is OpenField, a small field robot. Each person in the team made their own board with a PIC18F57Q43 Curiosity Nano, and all the boards connect to the Master board with a ribbon cable using UART. You can find the full team report here: [Team 101 report](https://ras4-f26-2028-team-1.github.io/RAS304-F26-team1.github.io/).

### My Contribution

I was in charge of the spray part of the robot. The Master board tells my board when to spray, and my board turns the solenoid on or off and sends a status message back. My board has:

* A 9-12 V power input with a fuse and a 5 V regulator
* A MOSFET circuit that switches the solenoid
* UART communication with the Master board on the J2 header
* A pushbutton, two LEDs and test points for testing

### Pages

* [Block Diagram](01-Block-Diagram/Block-Diagram.md)
* [Component Selection](02-Component-Selection/Component-Selection.md)
* [Bill of Materials](03-BOM/BOM.md)
* [Schematic](04-Schematic/schematic.md)
* [Power Budget](05-Power-Budget/Power-Budget.md)
* [PCB](06-PCB/PCB.md)
* [Microcontroller Code](07-Microcontroller-Code/Microcontroller-Code.md)
* [Hardware V2.0](08-Hardware-V2/Hardware-V2.md)
* [Resources](09-Resources/Resources.md)
