---
title: Individual Block Diagram
---

## Overview

The block diagram shows how the Spray Actuator subsystem is split into functional blocks, which voltage each block runs at, and where the board connects to the rest of the team.

* **Power source:** an external 9–12 V DC supply on a barrel jack.
* **Power levels:** the raw input (VIN, 9–12 V) feeds the actuator directly; an LM7805 makes the **5 V** logic rail for the microcontroller.
* **Controller:** PIC18F57Q43 Curiosity Nano.
* **Actuator:** spray actuator switched by a low-side MOSFET. The final board drives a **9–12 V solenoid valve**; during bring-up it was also tested with a small DC motor (see [Component Selection](../02-Component-Selection/Component-Selection.md)).
* **Sensor / user input:** a debounced pushbutton used as a local "force spray" input for testing.
* **Team connection:** UART to the Master board through the 2×4 team header J2 (pin 5 = Spray TX, pin 7 = Spray RX, pin 8 = GND).

## Block Diagram

![Individual block diagram](individual-block-diagram.png)
**Figure 1:** Individual block diagram (image).

The same structure as a live diagram, updated to the final, as-built design:

```mermaid
flowchart LR
    PSU["External supply\n9–12 V DC"] --> J1["J1 barrel jack"]
    J1 --> F1["F1 fuse"]
    F1 --> VIN(("VIN\n9–12 V"))
    VIN --> REG["U2 LM7805\n5 V regulator"]
    REG --> V5(("+5 V"))
    V5 --> MCU["U1 PIC18F57Q43\nCuriosity Nano"]
    SW["SW1 pushbutton\n(RC debounce)"] -->|RD5| MCU
    MCU -->|RD6| LED["D3 debug LED"]
    MCU -->|"RB3 PWM"| JP1["JP1 enable"]
    JP1 --> Q1["Q1 logic-level\nN-MOSFET (low side)"]
    VIN --> ACT["Spray actuator on J5\n+ D1 flyback, D2 'spray on' LED"]
    ACT --> Q1
    MCU <-->|"UART1 RC2 TX / RC3 RX\n9600 8N1"| J2["J2 team header\npin 5 TX, pin 7 RX, pin 8 GND"]
    J2 <--> MASTER["Team Master board"]
```

**Figure 2:** Final block diagram (as built).

## How each block meets the team requirements

| Block | Requirement it serves | How |
|:--|:--|:--|
| Barrel jack + fuse | Run from the team's field battery / bench supply safely | Standard 5.5×2.1 mm input; the fuse opens on a short or a stalled actuator before traces or the supply are damaged |
| LM7805 5 V rail | Stable logic supply independent of actuator load | The actuator runs from VIN, so motor/solenoid current does not pull down the microcontroller rail |
| Curiosity Nano | Programmable controller, same family as the rest of the team | Same PIC18F57Q43 as teammates, programmable over USB on the board |
| MOSFET driver + flyback diode | Turn spraying on and off from a 5 V logic pin | A logic-level MOSFET switches the full actuator current; the diode absorbs the inductive kick at turn-off |
| PWM + soft start (firmware) | Controlled, repeatable spray; protect a lower-voltage actuator | Duty is ramped up and capped so the actuator sees a safe average voltage |
| UART on J2 | Receive "spray on/off" from the Master; report status | Commands `1`, `0`, `?`; human-readable status replies; pin 8 is the shared ground |
| Pushbutton, LEDs, test points, JP1 | Verification and debugging | Local override, visible state, measurable nodes, and a jumper to isolate the actuator from the MCU |
