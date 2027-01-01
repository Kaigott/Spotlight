# Fixture concept • planning dimensions in mm

Stack_concept.step combines the existing driver STEP geometry with a simplified controller based on the final Rev K placement, two illustrative 80 × 80 × 25 fans, a finned 80 × 80 × 40 heat sink, an optical reference, a partition and spacer envelopes. The controller board model uses two sides and leaves out the three DNP components. See review page 9 for a section drawing.

The origin is the center of the sink's COB mounting face. X points right, Y points up in the component view, and positive Z runs toward the rear fan. Controller_envelopes.csv uses these centered coordinates. Convert from Placement.csv with X = Xleft − 40 and Y = 40 − Ytop.

| Feature | Z limits |
|---|---|
| COB reference | −1.75 to 0 |
| Sink and duct gap | 0 to 40 and 40 to 48 |
| Fan A, flow toward the sink | 48 to 73 |
| Side intake, partition, driver clearance | 73 to 90, 90 to 91, 91 to 95 |
| Driver laminate | 95 to 96.6 |
| 36 mm inter-board spacers | 96.6 to 132.6 |
| Controller laminate | 132.6 to 134.2 |
| Mating and service allowance | 134.2 to 174.2 |
| Fan B, rearward exhaust | 174.2 to 199.2 |

Both PCBs face +Z. The hole pitch is 71.5 × 71.5. Add enclosure width for airflow channels, ports and cable access. Use separate supports so the boards do not take fan or heat sink loads. The fan-side spacer sleeves only indicate spacing. Design a carrier, attachment, guard and shroud around the final hardware.

This is a volume study. The camera views use footprint rectangles with estimated heights for the controller. Controller connectors are unplugged envelopes. Housings, wires, solder tails, latch access, plug travel, fasteners and panel clearances still require a physical fit check. The fan rotors, sink, COB and stand-offs are illustrative. Verify all vendor geometry, heat transfer, fan pressure and wiring before committing the enclosure. No thermal or airflow simulation was performed.

SRP7050TA.step is a separate nominal 7.3 × 6.6 × 5 mm inductor body for the KiCad 3D viewer. The installed project uses standard library model links for the other populated sites. Some generic package models approximate the part body and lead frame.
