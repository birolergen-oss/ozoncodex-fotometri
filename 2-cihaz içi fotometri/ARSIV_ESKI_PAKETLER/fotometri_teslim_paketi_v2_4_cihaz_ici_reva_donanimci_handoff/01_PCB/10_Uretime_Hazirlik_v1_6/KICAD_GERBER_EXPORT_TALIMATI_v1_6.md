# KiCad Gerber Export Talimati v1.6

Bu dosya KiCad kaynaklarindan uretim paketi cikarmak icin kullanilir.

## On kontrol

1. `fotometri_254nm.kicad_pro` acilir.
2. Schematic Editor -> Inspect -> Electrical Rules Checker calistirilir.
3. PCB Editor -> Tools -> Update PCB from Schematic calistirilir.
4. Footprint atamalari ve eksik referanslar temizlenir.
5. PCB Editor -> Inspect -> Design Rules Checker calistirilir.

## Gerber ayarlari

PCB Editor -> File -> Plot:

- Format: Gerber
- Layers: F.Cu, B.Cu, F.Paste, B.Paste, F.Silkscreen, B.Silkscreen, F.Mask, B.Mask, Edge.Cuts
- Use Protel filename extensions: istege bagli, uretici tercihine gore
- Plot footprint values: kapali onerilir
- Plot reference designators: acik
- Exclude PCB edge layer from other layers: acik
- Use extended X2 format: acik
- Subtract soldermask from silkscreen: acik

## Drill ayarlari

Generate Drill Files:

- Format: Excellon
- Units: mm
- Zeros: decimal format
- PTH and NPTH in separate files: acik
- Generate map file: PDF veya Gerber

## Pick-place

File -> Fabrication Outputs -> Component Placement:

- Units: mm
- Format: CSV
- Include only SMD components: uretim modeline gore
- Verify rotation convention with assembler.

## Ureticiye gidecek klasor

`01_PCB/11_Uretim_Ciktilari_v1_6/` altinda su yapi hedeflenir:

```text
Gerber/
Drill/
PickPlace/
Assembly_Drawing/
Fabrication_Drawing/
BOM/
Gerber_Review_Screenshots/
README_FOR_FAB.md
```

Bu v1.6 paketinde bu klasorler hedef olarak tanimlanmistir; gercek dosyalar KiCad layout tamamlandiktan sonra uretilmelidir.
