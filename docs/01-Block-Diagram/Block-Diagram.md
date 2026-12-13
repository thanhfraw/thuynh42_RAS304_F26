---
title: Individual Block Diagram
---

## Overview

The block diagram shows the main parts of my spray board and how they connect. The board gets 9-12 V from a barrel jack. This voltage goes straight to the solenoid, and an LM7805 makes 5 V for the PIC. The PIC controls the solenoid through a MOSFET and talks to the Master board over UART.

## Block Diagram

![Individual block diagram](individual-block-diagram.png)
**Figure 1:** Individual block diagram.

Updated version for the final board:

```mermaid
flowchart LR
    PSU["9-12 V supply"] --> J1["Barrel jack"]
    J1 --> F1["Fuse"]
    F1 --> VIN(("VIN"))
    VIN --> REG["LM7805"]
    REG --> V5(("5 V"))
    V5 --> MCU["PIC18F57Q43\nCuriosity Nano"]
    SW["Pushbutton"] --> MCU
    MCU --> LED["Debug LED"]
    MCU -->|RB3| Q1["MOSFET"]
    VIN --> SOL["Solenoid"]
    SOL --> Q1
    MCU <-->|UART| J2["J2 team header"]
    J2 <--> MASTER["Master board"]
```

**Figure 2:** Final block diagram.

## How the blocks meet the requirements

| Block | Why it is needed |
|:--|:--|
| Barrel jack and fuse | Lets the board run from the team battery or a bench supply. The fuse protects the board if something shorts. |
| LM7805 | Gives the PIC a steady 5 V. The solenoid runs from VIN, so it does not pull down the 5 V rail. |
| Curiosity Nano | Same microcontroller as the rest of the team and it can be programmed over USB. |
| MOSFET and diode | Lets a 5 V pin turn on the solenoid. The diode protects the MOSFET when the solenoid turns off. |
| UART on J2 | The Master sends spray on/off commands and my board sends status back. Pin 8 is ground. |
| Button, LEDs, test points | Used to test the board without the Master. |
