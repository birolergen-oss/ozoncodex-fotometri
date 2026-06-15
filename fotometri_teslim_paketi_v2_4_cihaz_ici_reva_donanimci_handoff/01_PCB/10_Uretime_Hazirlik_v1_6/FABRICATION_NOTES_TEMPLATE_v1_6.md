# PCB Fabrication Notes Template v1.6

## Board

- Project: POP16 Fotometri 254 nm
- Revision: v1.6 candidate
- Board material: FR-4 Tg >= 150 C, unless final DRC requires different material
- Layers: 2 or 4 layer final decision pending. Analog performance icin 4-layer tercih edilir.
- Copper: 1 oz outer layers minimum
- Solder mask: matte black veya green; optik stray light bolgesi icin siyah maske tercih edilebilir ancak kalite onayi gerekir.
- Surface finish: ENIG preferred for low leakage / stable assembly; HASL lead-free acceptable only after leakage review.
- Minimum trace/space: KiCad design rules ile uyumlu.
- Controlled impedance: not required unless final communication interface requires it.

## Special requirements

- TIA input node bolgesinde temizlik ve flux residue kritik.
- No-clean flux kullanilsa bile analog frontend bolgesi IPA/uygun proses ile temizlenmeli.
- High impedance feedback resistor bolgesi nem ve kirlilikten korunmali.
- Guard ring net ve solder mask opening final layout review ile dogrulanmali.
- Mounting holes ve chassis pad mekanik cizimle uyumlu olmali.

## Deliverables expected from PCB fab

- Bare board inspection report
- Netlist electrical test report
- Material stack-up confirmation
- Finished board thickness measurement
