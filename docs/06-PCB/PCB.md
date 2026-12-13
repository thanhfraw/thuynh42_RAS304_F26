---
title: PCB
---

# Spray Actuator Subsystem — PCB Design

![3D render of the Spray Actuator PCB, top view](Huynh_Thanh_Team101_PCB_3D_top.png)
**Figure 1:** Final PCB, 3D top view (KiCad render; the Curiosity Nano itself is not modeled and is shown by its outline U1).

[**Download Final ECAD Project ZIP**](Huynh_Thanh_Team101_ECAD.zip){ .md-button .md-button--primary }
[**Download Manufacturing Gerber ZIP**](Huynh_Thanh_Team101.zip){ .md-button .md-button--primary }

## Final Specifications

| Item | Value |
|:--|:--|
| Project | OpenField |
| Team | 101 |
| Designer | Thanh Huynh (TTH) |
| Subsystem | Spray Actuator |
| Board size | 97 × 78 mm |
| Layers | 2 |
| Controller | PIC18F57Q43 Curiosity Nano |
| Actuator | 12 V solenoid (designed) / 3–6 V DC pump motor (as built) |
| Communication | UART |

## PCB Design Summary

- **Functional placement.** The board is arranged by function: power input along the top-left edge, the solenoid driver in the top-right corner, the regulator, LEDs, button and expansion header in the middle, the Curiosity Nano across the lower half, and the team UART header J2 in the bottom-right corner. Four M3 mounting holes sit near the corners.
- **9–12 V to 5 V power section.** Barrel jack J1 → removable fuse F1 → VIN rail → LM7805 (U2) → +5 V rail for the Nano and logic. Input, output and bulk capacitors sit next to the regulator.
- **Solenoid / MOSFET high-current routing.** The main VIN and solenoid-current paths (J1 → F1 → J5 → Q1) use 1.5 mm traces; short low-current branches (≤ 50 mA) and +5 V / GND use 1.0 mm. The flyback diode D1 sits directly beside terminal J5 and MOSFET Q1 to keep the switching loop small.
- **Ground planes on both layers.** Both copper layers are filled with GND and joined by stitching vias, giving every signal a continuous return path.
- **UART interface.** SPRAY_TX and SPRAY_RX run from the Nano (RC2/RC3) through 1 kΩ series resistors to J2 pins 5 and 7, with pin 8 as GND. They are routed at least 30 mm away from the high-current solenoid traces.
- **USB accessibility.** The Nano's USB connector faces the left board edge (marked "USB"), so it can be programmed and debugged while mounted.
- **Test points / debugging.** Eight labelled test points (VIN, +5V, two GND, SPRAY_EN, solenoid drain, SPRAY_RX, SPRAY_TX), a green debug LED, a red "SPRAY ON" LED, a debounced pushbutton, a SPRAY_EN jumper (JP1) and a 6-pin expansion header (J4).
- **Silkscreen.** Designer and team identification (TTH, TEAM 101, SPRAY SUBSYSTEM), connector labels, pin-1 markers and polarity marks (+/−, K, triangles). All silkscreen lines are at least 0.15 mm wide and at least 0.2 mm from any pad.

![3D render of the Spray Actuator PCB, angled view](Huynh_Thanh_Team101_PCB_3D_iso.png)
**Figure 2:** Final PCB, 3D angled view.

<div class="grid" markdown>

![Top side layout rendered from the manufacturing Gerbers](Huynh_Thanh_Team101_PCB_layout_front.png)

![Bottom side layout rendered from the manufacturing Gerbers, mirrored](Huynh_Thanh_Team101_PCB_layout_back.png)

</div>

**Figure 3:** Top layout (left) and bottom layout, mirrored (right), rendered from the final manufacturing Gerbers: copper, solder-mask openings, silkscreen and drills.

## Verification

| Check | Result |
|:--|:--|
| ERC | **0 errors, 0 warnings** |
| DRC Errors | **0** |
| Unconnected Items | **0** |
| Schematic/PCB Mismatches | **0** |
| 1:1 Physical Fit Check | **PASS** |
| JLCDFM Danger / Manufacturing Errors | **0** |
| Board Size | **97 × 78 mm** |
| Copper Layers | **2** |

*Notes:* KiCad DRC also lists 28 reviewed warnings of the type "footprint does not match copy in library". They come only from intentional silkscreen trimming, done to meet JLCDFM's silkscreen-to-pad clearance; pads, drills, copper and solder mask match the library footprints exactly. JLCDFM's non-blocking warnings are visible in the screenshot below.

![KiCad DRC result](Huynh_Thanh_Team101_KiCad_DRC.png)
**Figure 4:** KiCad 10 DRC: 0 errors, 0 unconnected items (28 reviewed library-comparison warnings).

![JLCDFM analysis of the manufacturing ZIP](Huynh_Thanh_Team101_JLCDFM.png)
**Figure 5:** JLCDFM analysis of `Huynh_Thanh_Team101.zip`.

## Fabricated and Assembled Board

<!-- PHOTOS: add the four photos to docs/06-PCB/ with these exact names, then delete the two comment markers around the block below so it is shown. -->
<!--
<div class="grid" markdown>

![Bare PCB as received, front](Huynh_Thanh_Team101_PCB_raw_front.jpg)

![Bare PCB as received, back](Huynh_Thanh_Team101_PCB_raw_back.jpg)

</div>

**Figure 6:** Bare PCB from the manufacturer, before population (front / back).

<div class="grid" markdown>

![Assembled and tested PCB, front](Huynh_Thanh_Team101_PCB_assembled_front.jpg)

![Assembled and tested PCB, back](Huynh_Thanh_Team101_PCB_assembled_back.jpg)

</div>

**Figure 7:** Finished PCB after soldering and testing (front / back).
-->

### Bring-up and test results

| Step | Test | Result |
|:--|:--|:--|
| 1 | Continuity VIN–GND and +5V–GND before power | Open (no short) |
| 2 | 9 V bench supply, current-limited; TP1 (VIN) to TP3 | **9 V** |
| 3 | TP2 (+5 V) to TP3 | **5 V** |
| 4 | Program the Curiosity Nano over USB (MPLAB X + XC8) | **Programming complete** |
| 5 | RB3 test toggle (1 s on / 1 s off), D3 follows | Pass |
| 6 | SW1 press → motor soft-starts, D2 + D3 on; press again → stops | **Pass** |
| 7 | UART status text at 9600 8N1, commands `1` / `0` / `?` | Pass |
| 8 | J2 pin 8 to GND continuity | Pass |

### Rework done during assembly

1. **U2 (LM7805) was soldered backwards.** It was found before it damaged the Nano: the leads were cut, the holes cleared with solder wick, and a new regulator fitted with its metal tab toward the thick silkscreen line.
2. **The actuator never turned on.** Continuity testing along RB3 → JP1 → R4 → gate showed that **JP1 was open**: a bare 2-pin header without a shunt. The two pins were bridged with a wire.
3. **Gate only reached 1.3 V with RB3 at 4.4 V.** R5 had been fitted as **100 Ω instead of 100 kΩ**, forming a divider with R4 (4.4 V × 100 / 320 ≈ 1.4 V), below Q1's threshold. R5 was replaced with the correct value.
4. **F1:** the 5×20 mm fuse clips were not available, so an axial fuse was soldered across one hole of each clip footprint.

These issues and how to prevent them on the next revision are discussed in [Hardware V2.0](../08-Hardware-V2/Hardware-V2.md).

## Downloads

- [Download Final ECAD Project ZIP](Huynh_Thanh_Team101_ECAD.zip): KiCad 10 project, schematic, PCB, library tables and the custom symbol and footprint libraries (`T_Library.kicad_sym`, `TTH.pretty`).
- [Download Manufacturing Gerber ZIP](Huynh_Thanh_Team101.zip): 7 Gerber layers (F/B copper, F/B mask, F/B silkscreen, board outline) plus PTH and NPTH Excellon drill files.
- Schematic: see the [Schematic page](../04-Schematic/schematic.md).
