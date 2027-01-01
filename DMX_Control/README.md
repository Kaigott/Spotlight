# DMX controller • Rev K
January 1, 2027 • KiCad 10.0.8 • Unrouted engineering review

Open DMX_Control.kicad_pro after extracting the complete folder. Use the standard KiCad 10 symbol and footprint libraries with the included project tables, Fixture.kicad_sym and Panel.pretty. The optional KiCad 10 3D library supplies standard package models. L3 and L4 use the local SRP7050TA body approximation. No production outputs or new firmware are included. Legacy_C031 is historical only.

## Start here

- Controller_schematic.pdf contains the four KiCad sheets. Cooling is page 4.
- Engineering_Review_RevK.pdf gives the circuit checks, source documents, three placement studies, harness pinout, assembly dimensions and prototype test sequence.
- Controller_BOM.csv gives exact order codes, quantity per board, DNP references, lifecycle listings, indexed stock counts, source links and review notes. Check the first four holds before ordering. Indexed units do not account for minimum order multiples, reserved stock, delivery region or live availability.
- Placement.csv and Placement_map.pdf describe the installed study C. Coordinates are mm from the top left looking through the front. Y increases down. Positions are KiCad footprint anchors, which may differ from centroids. Generate assembly positions from KiCad after routing and DFM review.
- MCU_pinmap.csv and Harness.csv list the new connector and MCU assignments.
- checks/ contains the original and final KiCad reports, pin and pad comparison, changes, fan controller checks, study positions and pad distances. The studies are independent placements of the Rev K circuit. The 432 remaining connections are intentionally unrouted. Do not send this PCB to fabrication.
- mechanical/Stack_concept.step is a planning assembly. Read mechanical/README.md for constraints before interpreting it as a fit check.

## Assembly and firmware

- Populate U7 and U8 with AMC6821SDBQR. The tube ordering suffix is obsolete. Use both remote NPN sensors. Implement the 100 kHz bus and initialization on review page 2. Fan loss and stale readings need an explicit software response. A hardwired stall cutoff would require a circuit change.
- U2 is STM32G0B1KEU6, GP pinout, 512 KB. The uploaded KB device has the same connected GP pins. Use a matching device target and the 32 MHz active clock in bypass. Verify option bytes. R15, R38 and R39 are unpopulated. Fit R59.
- J14 is a custom JST SH 5-pin SWD cable. Pin 1 senses target voltage. Power the board separately. Leave BOOT released.
- J3 is XH6 on this board only. Use a wire harness with positions 1 through 5 going to driver J1 and position 6 to the remote status LED anode. Return the LED through pin 2. Keep pin 5 dedicated to TH1. J13 carries the same signal. Use one remote LED only.
- Connect power only to the protected output of driver J4. Prevent insertion into driver J2 and protect the wire at its source. Verify D6 surge performance and fuse interrupt capacity before attaching a battery. Test first on a protected, current-limited supply with light output inhibited.
- The two XLRs now use NC5MAH1 and NC5FAH1 per Neutrik discontinuation notice NAM.2025.02. Check the exact stock codes. The legacy footprint models serve as form-compatible placeholders. See checks/Neutrik_drills.csv and review page 14.
- Keep all copper out of the 5.5 mm isolation rule area, maintain return paths, and check harness clearance with all plugs and the panel fitted. The isolation geometry has no certification.
