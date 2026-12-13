---
title: Component Selection
---

## Overview

For my board I needed parts that could run from 9-12 V, give the PIC 5 V, switch a solenoid from a 5 V pin, and be easy to hand solder. I used only through-hole parts. Some parts were changed during assembly because I used what I already had in my parts stock.

## Final Major Components

| Function | Designed part | Part on the final board |
|:--|:--|:--|
| Microcontroller | PIC18F57Q43 Curiosity Nano | Same |
| 5 V regulator | LM7805 (TO-220) | Same |
| Solenoid switch | IRLZ44N MOSFET | 30N06LE MOSFET |
| Flyback diode | 1N5819 | 1N4007 |
| Fuse | 1 A slow-blow 5x20 mm in clips | 5x20 mm glass fuse in clips |
| Power jack | Wurth 694106301002 | Same |
| Team connector | 2x4 box header | Same |
| Actuator | 12 V solenoid | 9-12 V solenoid |

All parts below are for my **Spray subsystem** (individual subsystem). Prices are approximate unit prices from DigiKey/Adafruit when I looked them up. The pictures are simple drawings of each part.

## Actuator (Solenoid) - **Spray subsystem**

| Option | Pros | Cons |
|:--|:--|:--|
| ![Option 1: 12 V push-pull solenoid](img/ada412.png){ width="160" }<br>**Option 1: 12 V push-pull solenoid**<br>Adafruit 412<br>~$7.50 each<br>[Adafruit small push-pull solenoid page](https://www.adafruit.com/product/412) | * Runs on 9-12 V, same as my VIN rail<br>* Small, easy to mount and easy to see working in a demo<br>* Has listed specs for current and stroke | * Pulls a lot of current for a short time<br>* Not a real water valve, it only shows the on/off action |
| ![Option 2: 12 V water solenoid valve](img/ada997.png){ width="160" }<br>**Option 2: 12 V water solenoid valve**<br>Adafruit 997<br>~$7.00 each<br>[Adafruit plastic water solenoid valve page](https://www.adafruit.com/product/997) | * Actually controls water, closest to a real sprayer<br>* 12 V coil works with my circuit | * Needs about 3 psi water pressure to seal<br>* Needs tubing and water for every test |
| ![Option 3: 12 V lock-style solenoid](img/ada1512.png){ width="160" }<br>**Option 3: 12 V lock-style solenoid**<br>Adafruit 1512<br>~$15.00 each<br>[Adafruit lock-style solenoid page](https://www.adafruit.com/product/1512) | * Strong pull force<br>* Metal frame with mounting holes | * About twice the price<br>* Draws more current and gets hot if left on |

**Choice:** Option 1, a 9-12 V push-pull solenoid (on the final board I used one from my parts stock).

**Rationale:** It runs straight from VIN, so I only need one MOSFET to switch it, and it is easy to show the spray turning on and off without water on the table. A real valve (Option 2) would be the next step for a field version.

## Solenoid Switch - **Spray subsystem**

| Option | Pros | Cons |
|:--|:--|:--|
| ![Option 1: logic-level N-MOSFET](img/irlz44n.png){ width="160" }<br>**Option 1: logic-level N-MOSFET**<br>IRLZ44NPBF<br>~$1.70 each<br>[IRLZ44NPBF on DigiKey](https://www.digikey.com/en/products/result?keywords=IRLZ44NPBF) | * Turns fully on with 5 V from the PIC<br>* Very low on-resistance, barely gets warm at 0.65 A<br>* Can do PWM | * Gate needs a pull-down so it stays off at reset<br>* Only switches one direction |
| ![Option 2: Darlington transistor](img/tip120.png){ width="160" }<br>**Option 2: Darlington transistor**<br>TIP120<br>~$0.70 each<br>[TIP120 on DigiKey](https://www.digikey.com/en/products/result?keywords=TIP120) | * Inexpensive and very common<br>* Easy to drive with a base resistor | * About 2 V drop, so the solenoid gets less voltage<br>* Gets hot and wastes power |
| ![Option 3: 5 V relay](img/g5le.png){ width="160" }<br>**Option 3: 5 V relay**<br>Omron G5LE-1-DC5<br>~$2.00 each<br>[Omron G5LE relay on DigiKey](https://www.digikey.com/en/products/result?keywords=G5LE-1-DC5) | * Load is isolated from the PIC<br>* Can switch higher voltage loads | * Coil needs about 80 mA, too much for a PIC pin<br>* Slow and clicks, cannot do PWM<br>* Contacts wear out |

**Choice:** Option 1, logic-level MOSFET (IRLZ44N in the design, 30N06LE on the final board).

**Rationale:** The solenoid only needs on/off and maybe some PWM, so a MOSFET is the simplest. The PIC can drive it directly with a 220 Ω gate resistor, and a 100 kΩ pull-down keeps it off while the PIC is resetting. The 30N06LE is also logic-level with the same pinout, so I could swap it in.

## Flyback Diode - **Spray subsystem**

| Option | Pros | Cons |
|:--|:--|:--|
| ![Option 1: Schottky diode](img/1n5819.png){ width="160" }<br>**Option 1: Schottky diode**<br>1N5819<br>~$0.40 each<br>[1N5819 on DigiKey](https://www.digikey.com/en/products/result?keywords=1N5819) | * Very fast, good for PWM<br>* Low forward voltage | * Only 40 V rating<br>* A little more expensive than a 1N4007 |
| ![Option 2: standard rectifier](img/1n4007.png){ width="160" }<br>**Option 2: standard rectifier**<br>1N4007<br>~$0.15 each<br>[1N4007 on DigiKey](https://www.digikey.com/en/products/result?keywords=1N4007) | * Very inexpensive and everyone has it<br>* 1000 V rating | * Slow recovery, not good for fast PWM |
| ![Option 3: ultra-fast rectifier](img/uf4007.png){ width="160" }<br>**Option 3: ultra-fast rectifier**<br>UF4007<br>~$0.25 each<br>[UF4007 on DigiKey](https://www.digikey.com/en/products/result?keywords=UF4007) | * Fast recovery and high voltage<br>* Same DO-41 package | * Higher forward voltage than a Schottky<br>* Less common in the lab |

**Choice:** Option 1 (1N5819) in the design, Option 2 (1N4007) on the final board.

**Rationale:** The diode catches the voltage spike when the solenoid turns off so the MOSFET doesn't get damaged. The 1N5819 is best for PWM, but I only had a 1N4007, so I kept the PWM at about 1 kHz where it still works fine.

## 5 V Regulator - **Spray subsystem**

| Option | Pros | Cons |
|:--|:--|:--|
| ![Option 1: linear regulator](img/lm7805.png){ width="160" }<br>**Option 1: linear regulator**<br>LM7805CT<br>~$0.70 each<br>[LM7805CT on DigiKey](https://www.digikey.com/en/products/result?keywords=LM7805CT) | * Very simple, only needs two capacitors<br>* 1 A max, way more than my ~100 mA<br>* Low noise | * Wastes the extra voltage as heat<br>* Needs about 7 V input |
| ![Option 2: low-dropout regulator](img/lm2940.png){ width="160" }<br>**Option 2: low-dropout regulator**<br>LM2940CT-5.0<br>~$2.00 each<br>[LM2940CT-5.0 on DigiKey](https://www.digikey.com/en/products/result?keywords=LM2940CT-5.0) | * Works even with low input voltage<br>* Has reverse-battery protection | * More expensive<br>* Needs a bigger output capacitor to stay stable |
| ![Option 3: switching regulator](img/r78e.png){ width="160" }<br>**Option 3: switching regulator**<br>RECOM R-78E5.0-0.5<br>~$4.00 each<br>[RECOM R-78E5.0-0.5 on DigiKey](https://www.digikey.com/en/products/result?keywords=R-78E5.0-0.5) | * Very efficient, stays cool<br>* Drop-in 3-pin package | * Most expensive<br>* Switching noise<br>* Class requires a linear regulator |

**Choice:** Option 1, LM7805.

**Rationale:** My 5 V rail needs less than 100 mA, so the heat is small (under 0.7 W at 12 V) and no heatsink is needed. It is inexpensive, I already had it, and the class asks for a linear regulator.

## Power Source - **Spray subsystem**

| Option | Pros | Cons |
|:--|:--|:--|
| ![Option 1: 12 V 1 A wall adapter](img/ada798.png){ width="160" }<br>**Option 1: 12 V 1 A wall adapter**<br>Adafruit 798<br>~$9.00 each<br>[Adafruit 12 V 1 A power supply page](https://www.adafruit.com/product/798) | * Plugs straight into my barrel jack<br>* 1 A covers my ~510 mA with margin<br>* Never runs out | * Needs a wall outlet<br>* Cable limits where the robot can go |
| ![Option 2: 9 V battery](img/battery9v.png){ width="160" }<br>**Option 2: 9 V battery**<br>9 V alkaline + barrel clip<br>~$3.00 each<br>[9 V battery clip on DigiKey](https://www.digikey.com/en/products/result?keywords=9V%20battery%20clip%20barrel) | * Portable<br>* Easy to find | * Only about 500 mAh, about 1 hour at full load<br>* Voltage drops as it runs down |
| ![Option 3: lab bench supply](img/bench.png){ width="160" }<br>**Option 3: lab bench supply**<br>Lab equipment<br>~$0 (in lab) each<br>[Bench power supplies on DigiKey](https://www.digikey.com/en/products/result?keywords=bench%20power%20supply) | * Adjustable voltage and current limit<br>* Great for first power-up | * Only in the lab<br>* Not part of the final product |

**Choice:** Option 1, 12 V 1 A wall adapter for the system, and the bench supply for testing.

**Rationale:** The adapter gives enough current for the solenoid and the 5 V rail at the same time and plugs right into J1. I used the bench supply with a current limit for the first power-up so a mistake would not burn anything.

## MCC / Pin Configuration

I set the registers directly in my code instead of using MCC, but these are the settings:

| Setting | Value |
|:--|:--|
| Clock | Internal 64 MHz |
| UART1 | 9600 baud, 8N1 |
| UART1 TX | RC2 (to J2 pin 5) and RF0 (USB serial) |
| UART1 RX | RC3 (from J2 pin 7), weak pull-up on |
| PWM | Software PWM on RB3, about 1 kHz |

| Pin | Nano pin | Use |
|:--|:--:|:--|
| RB3 | 47 | Solenoid control (MOSFET gate) |
| RC2 | 7 | UART TX to Master |
| RC3 | 8 | UART RX from Master |
| RD5 | 39 | Pushbutton SW1 |
| RD6 | 40 | Green debug LED |
| RA0, RA1, RA2, RA5 | 43, 44, 45, 48 | Extra pins on J4 (not used) |
| VTG | 51 | 5 V from the board |
| VOFF | 55 | Tied to GND |
