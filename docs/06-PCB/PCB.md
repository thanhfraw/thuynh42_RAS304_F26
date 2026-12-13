---
title: PCB
---

# Spray Subsystem - PCB

![3D render, top view](Huynh_Thanh_Team101_PCB_3D_top.png)
**Figure 1:** 3D view of the PCB from KiCad (the Curiosity Nano is shown as an outline).

[**Download ECAD Project ZIP**](Huynh_Thanh_Team101_ECAD.zip){ .md-button .md-button--primary }
[**Download Gerber ZIP**](Huynh_Thanh_Team101.zip){ .md-button .md-button--primary }

## Specs

| Item | Value |
|:--|:--|
| Project | OpenField |
| Team | 101 |
| Designer | Thanh Huynh (TTH) |
| Subsystem | Spray |
| Board size | 97 x 78 mm |
| Layers | 2 |
| Controller | PIC18F57Q43 Curiosity Nano |
| Actuator | 9-12 V solenoid |
| Communication | UART |

## Layout

* I grouped the parts by function. Power input is at the top right, the solenoid driver is at the bottom right, the regulator, LEDs and button are in the middle, and the Curiosity Nano takes up the left side. J2 is in the corner so the ribbon cable is easy to plug in.
* The power and solenoid traces are 1.5 mm wide since they carry the most current. The other traces are thinner.
* Both layers have a ground pour with vias connecting them.
* The diode D1 is right next to J5 and Q1.
* The UART traces go to J2 and are kept away from the solenoid traces.
* The Nano's USB port faces the edge of the board so I can program it while it is plugged in.
* The silkscreen has my initials, the team number, part labels and polarity marks.

![3D render, angled view](Huynh_Thanh_Team101_PCB_3D_iso.png)
**Figure 2:** 3D angled view.

<div class="grid" markdown>

![Top layout](Huynh_Thanh_Team101_PCB_layout_front.png)

![Bottom layout](Huynh_Thanh_Team101_PCB_layout_back.png)

</div>

**Figure 3:** Top layout (left) and bottom layout (right, mirrored) from the Gerbers.

## Design Checks

| Check | Result |
|:--|:--|
| ERC | 0 errors, 0 warnings |
| DRC errors | 0 |
| Unconnected items | 0 |
| JLCDFM errors | 0 |

KiCad DRC also showed 28 warnings that say "footprint does not match library". This happened because I trimmed some silkscreen lines to fix clearance warnings from JLC. The pads and copper are the same as the library.

![KiCad DRC](Huynh_Thanh_Team101_KiCad_DRC.png)
**Figure 4:** KiCad DRC result.

![JLCDFM](Huynh_Thanh_Team101_JLCDFM.png)
**Figure 5:** JLCDFM check of the Gerber ZIP.

## Final Board

<div class="grid" markdown>

![Bare PCB front](Huynh_Thanh_Team101_PCB_raw_front.jpg)

![Bare PCB back](Huynh_Thanh_Team101_PCB_raw_back.jpg)

</div>

**Figure 6:** Bare PCB before soldering (front and back).

<div class="grid" markdown>

![Finished PCB front](Huynh_Thanh_Team101_PCB_assembled_front.jpg)

![Finished PCB back](Huynh_Thanh_Team101_PCB_assembled_back.jpg)

</div>

**Figure 7:** Finished board after soldering and testing (front and back), with the ribbon cable and the solenoid connected.

### Testing

| Test | Result |
|:--|:--|
| No short between VIN and GND, or 5 V and GND (before power) | Pass |
| TP1 (VIN) with 9 V supply | 9 V |
| TP2 (5 V) | 5 V |
| Program the Nano over USB | Pass |
| Press SW1, solenoid turns on, LEDs on. Press again, it turns off | Pass |
| UART messages at 9600 baud | Pass |
| J2 pin 8 connected to GND | Pass |

### Problems I Fixed

1. I soldered the LM7805 in backwards the first time. I cut it out and put in a new one.
2. The solenoid wouldn't turn on. JP1 only had the header and no jumper on it, so the signal never got to the MOSFET. I connected the two pins with a wire.
3. The gate voltage was only about 1.3 V. I had put a 100 Ω resistor in R5 instead of 100 kΩ, so I replaced it.

## Downloads

- [ECAD Project ZIP](Huynh_Thanh_Team101_ECAD.zip): KiCad project with my custom symbol and footprint libraries.
- [Gerber ZIP](Huynh_Thanh_Team101.zip): Gerber and drill files sent to the manufacturer.
- Schematic: see the [Schematic page](../04-Schematic/schematic.md).
