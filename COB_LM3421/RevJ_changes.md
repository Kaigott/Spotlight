# COB driver • Rev J schematic changes

**29 December 2026 · KiCad 10.0.8 · 14–42 V DC · BXRE-40G6500-C-83**

Open `COB_LM3421/COB_LM3421.kicad_pro` and then the root schematic. The three pages are a single hierarchical design. The source was the uploaded `COB_LM3421.zip`, including the current ADM1270 and analog trim sheets.

**Hold PCB fabrication.** The uploaded board has 70 footprints, lacks the ADM1270 stage and uses J1 for battery power and J3 for control. The uploaded and revised schematics both use **J1 for control and J3 for battery power**. Never apply battery voltage to the five-pin JST. The comparison against Rev J reports 129 pad-net conflicts and 26 missing footprints. References have also been reassigned between the old board and schematic. The count includes name and reference changes. The old board, plots and manufacturing files are in a separate reference ZIP. No copper, placement or Gerber changes were made.

## What changed electrically

| Item | Result |
|---|---|
| Protected rail | Replaced the disconnected half-grid stub and competing BATT_PROT / VIN labels with VCC_PROT. Q7 drain now feeds C1–C4, L1, R4 and U1 pins 1 and 2. |
| Analog interface | Added three matched parent pins and child hierarchical labels. ADIM runs from J1.3 to Q3 drain. VCC runs from U1.12 to the U2 supply and the analog bias network. CSH runs from R27 to R18 and U1.4. |
| Reset | Connected SW1.1 and C24.2 to GND. SW1.2 and C24.1 share EN with R41 and U3.5. Pressing SW1 pulls EN low. R41 and C24 give a 15 ms RC time constant on release. |
| Protection ports | Repositioned EN, VCC_PROT, PWRGD and FAULT on the grid. EN is an input. The other three are outputs. PWRGD and FAULT remain intentionally unused on the parent. They have local pull-ups to VCAP. No external status connector or automatic retry was added. |
| D3 | Replaced the two-pin generic symbol with a project-local FSV8100V. Anodes 1 and 2 both go to VBOOST. Tab 3 goes to R10.1. The old cathode pin 1 would have landed on an anode, leaving the physical cathode unmapped. The new symbol stacks its two anode pins. |
| PWM and UVLO | Kept the diode clamp and the fitted R8 link. UV_DIV and TP2 are on the divider side. The nDIM label is on U1.8 after R8. High commands light and low or open commands off. Confirm the open-input voltage under worst-case leakage and cable conditions. |
| Input sensing | Added VIN_RAW at TP4, VIN_RP after Q6 and VSN between R28 and Q7. Added two schematic power flags on the actual supplied rails after Q6 and Q7. Flags document the passive power path for ERC and have no physical footprint. |

All 92 physical references, component UUIDs, fitted electrical values, connector pin assignments and population choices are preserved relative to the uploaded schematic. R1, C15, R19 and R40 remain DNP. U1.14 (RPD) remains intentionally open because the divider returns use GND. TH1 returns on J1.5, separately from J1.2. Only the indicated rail merges, reset returns and D3 mapping changed electrical membership. Other changes to names are documented in the pin comparison.

## Drawing, library and BOM changes

- Used the existing root and child file names and sheet paths. Moved the sheet boxes, ports, wiring, reset parts and protection drawing to a 50 mil (1.27 mm) grid. Moved C20 beside U2 and spaced the C18/R18 and C16 returns away from nearby wires.
- Set the root to ANSI B (17 × 11 in) and both children to ANSI A (11 × 8.5 in). Unified section headings, title blocks, reference notes, revision and date. Updated the design range to 14–42 V.
- Corrected stale callouts for J1/J3, TP1/TP2, C5–C12, R9, R11/R14, R12, R15/C15, Q3, R18, R27 and U1/U2. Added nominal operating points and reset instructions. Used compact values and retained voltage, power and tolerance details in fields or descriptions.
- Replaced the machine-specific Windows footprint path with a project-relative library. The project tables also reference the installed standard libraries through KiCad 10 path variables, so even a new profile without global tables can resolve them. Packaged the SRP1510CA-100M and STPS16H100CG lands, WSL2512 and WSLP2512 shunts, and two adapted power package footprints. Keep the library tables, `COB.kicad_sym` and `lm3429.pretty` together.
- Assigned the 20 missing footprints. SW1 uses a normally open C&K KMR2 without a shield terminal. C21 is 0805 C0G, C22 is 0603 X7R and C23 is 0805 X7R. R28 is a 5 mΩ, 3 W WSLP2512. R29–R43 use 0603. R33 now explicitly calls for 0.1% like the other threshold resistors.
- Reassigned R12 to the 150 mΩ WSL2512 pattern. Q6 and Q7 use a D²PAK gate and source pair with 1.30 mm wide lands and drain tab 2. D3 uses 1.50 mm wide anode lands on 2.10 mm pitch. These are footprint selections for the next layout. Confirm stencil and assembly requirements with the fabricator.
- Added 24 proposed MPN fields, including package-specific parts and optional links. The BOM identifies each proposal separately from the original selections. No existing MPN was replaced. Confirm sourcing, voltage derating, switch access and tolerance before purchase.
- Updated the project revision and designator cache. Omitted editor state and automatic backups from the active project. The original uploaded archive remains unchanged.

## What to check before power-up

| Check | Nominal result and action |
|---|---|
| UV and OV | U3 monitors VIN_RP. UV turns on at 1.06 × (1 + 59/5.11) = **13.30 V** and turns off at **12.55 V**. OV trips at 1 × (1 + 44.2/1) = **45.20 V** and resets at **43.84 V**. Check the voltage after cable and Q6 losses at the 14 V minimum. These are typical set points. |
| Power good and foldback | R36/R38 set PG high near **12.82 V** and low near **12.44 V** on VCC_PROT. R30/R34 bring the foldback input to 1 V near **10.08 V** on that same rail. The separate dividers serve different purposes. |
| Current | R39 ties ISET to VCAP. With full foldback recovery, 50 mV / 5 mΩ = **10 A** nominal. The timer starts around 9.8 A. The regulated short-circuit level is about 2 A. The 100 mV severe threshold corresponds to 20 A, not a guaranteed ceiling on a transient. At 14 V and 90% assumed efficiency, 50.7 V × 1.33 A needs about 5.35 A for the driver alone. |
| Fault timing | C21 × 2 V / 20 µA = **1.80 ms** nominal, about 1.52–2.14 ms using 5% C21 and the IC threshold/current limits from a discharged timer. C22 gives roughly 100 ms power-on delay and 2 s post-fault holdoff. FAULT stays separate from EN. Clear the fault, allow holdoff to expire, then press and release SW1. |
| Q7 linear operation | At 42 V, the nominal 141.1 µF across the input and boost banks can both charge through Q7 and the boost diode. An idealized unloaded foldback ramp gives about 0.82 ms, excluding gate slew and switching dynamics. At 10.08 V out, Q7 can briefly see about 32 V × 10 A. Capture VDS and current during startup and faults. Check the hot, time-dependent safe operating area, including partial shorts and successive starts. A low on-resistance does not establish this rating. |
| D4 transient limit | The 5.0SMDJ43CA is specified at **69.4 V at 72.1 A** on its rated pulse. U3 VCC is rated for operation up to 60 V with **66 V absolute maximum**. The input TVS alone cannot guarantee compliance. Establish actual surge current and wiring inductance, measure U3.15 locally, and revise protection if needed. OV shutdown disconnects the load but leaves U3 exposed. |
| Bias bypass | C17 = 3.3 µF and C20 = 0.1 µF give **3.4 µF nominal** on U1 VCC. TI recommends 2.2–3.3 µF. Retained the source values pending a DC-bias and temperature check. Select C17 so total effective bypass stays in range. Recheck VCC startup and gate-drive loading. |
| LED current | 1.24 V / 12.4 kΩ = 100 µA. Multiplying by 2 kΩ / 0.150 Ω gives **1.33 A** with zero trim. Full 3.3 V trim ideally injects about 74 µA and leaves about 0.35 A. Use PWM low for blackout. Check hot COB voltage at 42 V input for sufficient boost headroom. |
| Switch and OVP | R9 sets a separate nominal cycle limit of 245 mV / 18 mΩ = **13.6 A**. Output OVP is approximately **60.3 V plus D3 forward drop** at trip. Measure at TP1. Check loop stability, ringing, capacitor ripple, thermals and optical PWM response on hardware. |
| Service and wiring | Keep PWM low through startup. Connect the cooled COB before applying power. LED− is switched. Do not ground it. L1 and D1 can charge the output while PWM is low. Disconnect J3 and verify TP1 has discharged before service. There is no dedicated protected controller-power connector in this schematic. |

## Verification record

KiCad 10.0.8 ERC went from **6 errors and 11 warnings to 0 errors and 0 warnings**. ERC configuration and exclusions are identical. The three pages contain 332 orthogonal wires. The grid audit found no off-grid pin, sheet, label, junction or wire endpoints. All seven hierarchical pins match their child labels by name and direction.

The netlist comparison covered **231 pin entries on 55 nets**, including the deliberate RPD no-connect. There were 230 pin entries on 61 nets before the repair. Every footprint loaded through KiCad and every numbered pad set matched the corresponding symbol. A separate unrouted fixture checked the six local footprint definitions for basic geometry errors. This does not verify board routing, thermal performance, electrical operating limits or assembly fit.

| Project file | What it records |
|---|---|
| `COB_LM3421_BOM.csv` | 83 installed items, four DNP items and five test pads |
| `Review/Field_changes.csv` | Old and new component fields, library IDs and symbol coordinates |
| `Review/Pin_compare.csv` | Every original and revised net by reference and pin |
| `Review/Footprint_check.csv` | Footprints, pin numbers and pad counts, including duplicate pads |
| `Review/ERC_before.txt`, `Review/ERC_after.txt` | Unedited KiCad reports |
| `Review/Legacy_PCB_vs_RevJ.txt` | Compatibility check against the supplied board only |
| `Review/Local_land_test.txt` | DRC on the separate footprint test fixture only |

## Primary references

- [Analog Devices ADM1270](https://www.analog.com/media/en/technical-documentation/data-sheets/ADM1270.pdf) · Tables 1–3, foldback, timer and latch-off behavior
- [TI LM3421 / LM3423](https://www.ti.com/lit/ds/symlink/lm3421.pdf) · pin functions, bypass recommendations, current sensing and dimming
- [Vishay SUM90P10-19L](https://www.vishay.com/docs/73474/sum90p10.pdf) · single-pulse SOA on page 4 and suggested lands on page 8
- [Littelfuse 5.0SMDJ](https://www.littelfuse.com/assetdocs/littelfuse_tvs_diode_5_0smdj_datasheet.pdf?assetguid=2b2f4a8c-2e81-4894-8d41-3d748bb79e68) · 43CA rated pulse
- [onsemi FSV8100V](https://www.onsemi.com/pdf/datasheet/fsv8100v-d.pdf) · pinout and case 340BQ
- [ST STPS16H100C](https://www.st.com/resource/en/datasheet/stps16h100c.pdf) · dual Schottky package
- [Bourns SRP1510CA](https://www.bourns.com/docs/product-datasheets/srp1510ca.pdf) · inductor lands
- [Vishay WSL](https://www.vishay.com/docs/30100/wsl.pdf) and [WSLP](https://www.vishay.com/docs/30122/wslp.pdf) · shunt packages
- [TI OPA197](https://www.ti.com/lit/ds/symlink/opa197.pdf), [Nexperia BCM857BS](https://assets.nexperia.com/documents/data-sheet/BCM857BS.pdf) and [PMV20XNE](https://assets.nexperia.com/documents/data-sheet/PMV20XNE.pdf) · analog trim devices
