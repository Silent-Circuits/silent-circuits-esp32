# 3D printing — Retro Wi-Fi Clock

The five STL models use millimetres. They fit the **Bambu Lab A1 Mini's 180 mm build volume**. Print the colours as separate parts; AMS is not required.

| Model | Quantity | Suggested colour | STL bounding box, mm |
| --- | --- | --- | --- |
| [body.stl](body.stl) | 1 | Beige | 110 × 58 × 48 |
| [front.stl](front.stl) | 1 | Brown | 100 × 48 × 8.6 |
| [rear.stl](rear.stl) | 1 | Beige or brown | 110 × 58 × 5 |
| [esp_holder.stl](esp_holder.stl) | 1 | Either | 37.4 × 24.6 × 8.8 |
| [foot.stl](foot.stl) | 4 | Brown | 14 × 10 × 5 |

Dimensions are individual mesh bounds, not the assembled clock's overall depth. Keep the import scale at **100%**.

## Starting settings

PLA, a 0.4 mm nozzle, 0.2 mm layers, 3–4 walls, and 15–20% infill are reasonable starting settings, not a supplied or validated slicer preset. Choose temperatures for your filament. Inspect the sliced preview for bridges, unsupported ledges, slot clearance, and the recessed screw-head pockets; add local supports where needed. Keep supports away from the ESP board slots where possible.

Models are supplied with their lowest Z at zero. Check the contact face in your slicer before printing; rotate if needed for your preferred surface finish and supports. The fine slots in the ESP holder may benefit from a finer layer height.

## Fit checks

- **ESP holder:** print this part first. Check PCB width, thickness, solder-joint clearance, component heights, and full USB-C plug insertion with the rear cover. The intended PCB footprint is 23.5 × 18.5 mm; clone boards can differ.
- **One foot:** test the M3 screw passage and recessed head pocket before printing the other three. The requested head-pocket clearance is 7 mm for a measured 5.2 mm screw head; verify the actual head height as well.
- **Front panel:** check the TM1637 indicator's position against the opening before final assembly. The display module's offset is asymmetric.

These are production-part fit checks. Separate test coupons are not part of this publication folder. All joints use M3 screws; their lengths must match the actual engagement depth so they do not bottom out or break through a wall.

The original STL files are preserved byte for byte. [mesh-validation.json](mesh-validation.json) records triangle counts, mesh bounds, connectivity, edge checks, and SHA-256 hashes. [../SHA256SUMS.txt](../SHA256SUMS.txt) also includes the firmware checksum.
