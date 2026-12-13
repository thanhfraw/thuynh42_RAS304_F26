---
title: Hardware V2.0
---

## Overview

My board works, but while building and testing it I found some things I would change if I made a second version. Most of them come from mistakes I made while soldering or from parts I didn't have.

![Schematic](../04-Schematic/Huynh_Thanh_Team101_Schematic.png)
**Figure 1:** Current schematic, for reference.

## Changes I Would Make

**1. Reverse polarity protection.** Right now there is nothing that stops the power from being plugged in backwards. If that happened it could damage C3, the LM7805 and the Curiosity Nano. I would add a P-channel MOSFET or a diode after the fuse.

**2. Replace JP1 with a solder jumper.** JP1 was supposed to have a jumper cap on it. I forgot to put one on, and the solenoid wouldn't turn on, which took me a long time to figure out. A solder jumper that is closed by default would avoid this, and I could still cut it if I need to test without the solenoid.

**3. Use a resettable fuse.** The 5x20 mm fuse and clips take up a lot of space, and if the fuse blows you need a spare one. A PTC resettable fuse is smaller and resets by itself.

**4. Better silkscreen.** I put the LM7805 in backwards because the marking for the TO-220 parts was easy to read wrong. I would label the pins (IN, GND, OUT and G, D, S) and also print the resistor values on the board. That would have helped me catch the wrong resistor in R5.

**5. Hardware PWM and a faster diode.** I used software PWM at 1 kHz because the 1N4007 is slow. It takes up the CPU and you can hear it. Next time I would use the PIC's PWM module at a higher frequency and use a Schottky diode like the 1N5819.

**6. Option for an H-bridge.** The MOSFET can only switch one direction. That works for a solenoid, but if the team wanted to use a pump motor instead, it couldn't be reversed. I would add space for a small H-bridge like the DRV8871.

**7. Level shifter for UART.** We didn't know if the Master would be 3.3 V or 5 V when I made the board, so I added R3 as an option. A real level shifter would work with both without changing parts.

**8. Current sensing.** Right now the Master doesn't know if the solenoid actually turned on. I could add a small resistor under the MOSFET and read it with the ADC, so the board can tell if the solenoid is disconnected or stuck.

**Other small things:**

* Label "pin 1" and "8 = GND" next to J2.
* Use test point loops instead of pads so probe clips stay on.
* Add a power LED for the 5 V rail.

## Summary

| # | Change | Problem it fixes |
|:--:|:--|:--|
| 1 | Reverse polarity protection | Board could break if power is backwards |
| 2 | Solder jumper for JP1 | Solenoid didn't work without the jumper cap |
| 3 | Resettable fuse | Fuse and clips are big, need spares |
| 4 | Better silkscreen | LM7805 backwards, wrong R5 value |
| 5 | Hardware PWM + Schottky diode | Noise, uses the CPU |
| 6 | H-bridge option | Can't reverse a motor |
| 7 | Level shifter | Had to pick R3 by hand |
| 8 | Current sensing | No way to know if the solenoid is working |
