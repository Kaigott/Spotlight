# COB driver • Rev J

**Schematic only. Do not order the legacy PCB.** The active project contains the 14–42 V LM3421 driver, analog current trim and ADM1270 protection. The controller and a revised layout are outside this project.

1. Extract the complete archive to a new directory. Keep it separate from the old board directory.
2. Open `COB_LM3421.kicad_pro` with KiCad 10.0.8 and the standard KiCad 10 symbol and footprint libraries. Open the root schematic and double-click the two child sheet boxes to navigate.
3. Review `RevJ_changes.md` and the files in `Review`. The BOM marks proposed additions. Reconcile parts by function and pin mapping before using any prior placement. A new layout or a dedicated migration of the prior board is necessary.

J1 is the five-pin JST control port. J2 goes to the COB. J3 is the fused DC input. The legacy PCB exchanges the roles of J1 and J3. Do not connect a battery to the JST.

## Library attribution

The project library includes derivatives of KiCad's Device D_Schottky symbol and TO-263-2, TO-277A and R_2512_6332Metric footprints. Original work by the KiCad Library team and contributors is under [CC BY-SA 4.0 with the KiCad libraries exception](https://www.kicad.org/libraries/license/). Adaptations use the same license and exception. Changes include stacked anodes, manufacturer-specific lands and package metadata. The project tables use relative paths. Optional KiCad 3D models are separate from these library files.
