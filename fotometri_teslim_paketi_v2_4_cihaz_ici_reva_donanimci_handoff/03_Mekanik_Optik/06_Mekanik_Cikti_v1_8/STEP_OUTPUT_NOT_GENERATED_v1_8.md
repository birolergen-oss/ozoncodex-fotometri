# STEP üretim durumu v1.8

Bu ortamda `freecadcmd` / `openscad` bulunmadığı için gerçek STEP dosyası üretilmedi.

Üretilen gerçek dosyalar:
- `optik_hucre_254nm_top_view_v1_8.dxf`
- `optik_hucre_254nm_section_v1_8.dxf`
- `optik_hucre_254nm_teknik_eskiz_v1_8.svg`

STEP için mevcut kaynaklar:
- `03_Mekanik_Optik/03_CAD_STEP/optik_hucre_254nm.scad`
- `03_Mekanik_Optik/03_CAD_STEP/optik_hucre_freecad_macro.py`

Önerilen komutlar:
```bash
openscad -o optik_hucre_254nm.step optik_hucre_254nm.scad
freecadcmd optik_hucre_freecad_macro.py
```
