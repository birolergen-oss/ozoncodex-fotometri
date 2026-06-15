# STEP/DXF Export Talimati v1.7

## OpenSCAD kaynak
Kaynak dosya: `03_Mekanik_Optik/03_CAD_STEP/optik_hucre_254nm.scad`

Komut ornegi:
```bash
openscad -o MECHANICAL_RELEASE/optik_hucre_254nm.step ../03_CAD_STEP/optik_hucre_254nm.scad
openscad -o MECHANICAL_RELEASE/optik_hucre_254nm.stl ../03_CAD_STEP/optik_hucre_254nm.scad
```

## FreeCAD kaynak
Kaynak makro: `03_Mekanik_Optik/03_CAD_STEP/optik_hucre_freecad_macro.py`

Komut ornegi:
```bash
freecadcmd ../03_CAD_STEP/optik_hucre_freecad_macro.py
```

## Release klasorune konacak dosyalar
- `optik_hucre_254nm.step`
- `optik_hucre_254nm.dxf`
- `optik_hucre_254nm_technical_drawing.pdf`
- `optik_hucre_254nm_exploded_view.pdf`

## Kritik kontrol
Quartz pencere yuvası, O-ring kanali ve fitting portlari gercek tedarikci datasheet olculeri ile dogrulanmadan CNC siparisine gecilmemelidir.
