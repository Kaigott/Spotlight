# COB LM3421 • Rev J • model-linked copy

Open COB_LM3421.kicad_pro in KiCad 10. Keep models, graphics.pretty, lm3429.pretty, COB.kicad_sym and the project tables with the board. The three schematic files match the upload byte for byte. Only model records changed in the PCB data. The footprint table now resolves the existing artwork locally and locates the standard MountingHole and Symbol libraries. See checks/Identity.txt.

## 3D and STEP

All 88 component locations, including four DNP options, have local colored STEP bodies. These are custom package approximations made for visualization. They do not establish fit, latch engagement, connector mating, lead tolerances, insulation, or cooling clearance. Test pads, bare holes and artwork need no added parts. Driver_render.png is a KiCad render. Driver_assembly.step excludes DNP components. For another export, use KiCad's STEP export with DNP parts excluded. A matching command from the project directory is

    kicad-cli pcb export step --no-dnp --include-pads -o Assembly.step COB_LM3421.kicad_pcb

The board uses Red Hat Display. KiCad substituted OpenAI Sans Bold here. Proof the actual artwork with the intended font. The two graphics footprints were copied from the board so the project has no dependency on the original Windows path.

## Engineering status

Read Stack_review.pdf before energizing. No electrical, artwork, protection, placement or routing recommendation was applied to the driver. The fresh electrical and board checks are in checks. Exploratory_020mm.txt applies a separate, stricter screen to a scratch copy with saved fills. The matching rule is included as text only. This screen is outside the project rules.

Use Population_and_models.csv for the current schematic values and its separate prior-BOM column for reconciliation. Q1 and Q2 are SiR5110DP in the upload. The earlier SiR606DP analysis is historical. J4 and D3 still need purchasing field confirmation. This package omits stale release files. The source archive remains unchanged.

Use fused power on J3, pin 1 positive. J4 carries protected pack voltage. J2 is the COB output with switched cathode. Both use the same Micro-Fit pattern. Mechanically prevent interchange. Never hot-plug J2. With power removed confirm TP1 has discharged before handling. R1 is DNP and PWM low does not isolate the output capacitors.
