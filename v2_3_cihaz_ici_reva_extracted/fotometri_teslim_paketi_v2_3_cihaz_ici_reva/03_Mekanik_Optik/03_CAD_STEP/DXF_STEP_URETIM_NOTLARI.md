# Optik Hücre DXF/STEP Üretim Notları

DXF 2D Kesit Üretimi:
1. OpenSCAD ile STEP ürettikten sonra FreeCAD'da aç
2. Part → Section Cut ile YZ ve XZ düzleminde 2D kesit al
3. Teknik Çizim (TechDraw) modülünde Export → DXF

Alternatif:
  - Mevcut SVG teknik çizimi (Optik_Hucre_Teknik_Cizim_POP16.svg)
    CNC programcısına boyut referansı olarak verilebilir.
  - CNC'ye STEP dosyası verilmesi DXF'ten daha güvenilirdir.
  - CAM yazılımı (Fusion 360, Mastercam) STEP'i doğrudan kullanır.
