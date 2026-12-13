---
title: Individual Block Diagram
---

## Overview

The block diagram shows the main parts of my spray board and how they connect. There are two power levels on the board. The 9-12 V input (top dashed box) powers the solenoid and goes into the LM7805, and the LM7805 makes 5 V (bottom dashed box) for the PIC, the button and the LED. The PIC controls the solenoid through a MOSFET and talks to the Master board over UART on the team connector.

## Block Diagram

![Individual block diagram](Huynh_Thanh_Team101_Block_Diagram.png)
**Figure 1:** Individual block diagram for the spray subsystem (click to zoom in).

[Download block diagram source files (ZIP)](Huynh_Thanh_Team101_Block_Diagram_Source.zip)

## How Each Block Meets the Requirements

| Block | Why it is needed |
|:--|:--|
| Power (+9-12 V) and barrel jack | Lets the board run from the team battery or a bench supply. |
| Fuse (1 A slow-blow) | Protects the board and the supply if something shorts. Slow-blow so the solenoid turning on doesn't blow it. |
| LM7805 (5 V) | Gives the PIC a steady 5 V. The solenoid runs from VIN, so it doesn't pull down the 5 V rail. |
| PIC18F57Q43 Curiosity Nano | Same microcontroller as the rest of the team, and it can be programmed over USB. |
| PWM (RB3) | Turns the solenoid on and off through the MOSFET. |
| Low-side MOSFET + flyback diode | Lets a 5 V pin switch the 12 V solenoid. The diode protects the MOSFET when the solenoid turns off. |
| Solenoid | The actuator that opens the spray valve to mark the floor. |
| UART1 (RC2 TX, RC3 RX) | The Master sends spray on/off commands and my board sends status back. |
| Connector J2 | Same 8-pin ribbon connector as the other boards. Pin 5 is TX, pin 7 is RX, and pin 8 is ground. |
| Pushbutton (DI, RD5) | Turns spraying on and off for testing without the Master. |
| Debug LED (DO, RD6) | Shows when the board is spraying. |
