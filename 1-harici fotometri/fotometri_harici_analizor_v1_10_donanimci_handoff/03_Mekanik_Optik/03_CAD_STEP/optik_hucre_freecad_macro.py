
import FreeCAD
import Part
import math

doc = FreeCAD.newDocument("OptikHucre")

# Ana gövde
body = Part.makeBox(150, 40, 40)
body.Placement.Base = FreeCAD.Vector(0, 0, 0)

# Gaz kanalı (optik yol) — Ø8 mm, merkez eksen boyunca
channel = Part.makeCylinder(4, 150, FreeCAD.Vector(0, 20, 20),
                             FreeCAD.Vector(1, 0, 0))

# Quartz pencere yuvaları (her iki uç) — Ø24.1 mm, d=3 mm
qw_L = Part.makeCylinder(12.05, 3, FreeCAD.Vector(0, 20, 20),
                          FreeCAD.Vector(1, 0, 0))
qw_R = Part.makeCylinder(12.05, 3, FreeCAD.Vector(147, 20, 20),
                          FreeCAD.Vector(1, 0, 0))

# O-ring kanalları (AS568-015) — her quartz yuvasında 2 adet
oring_groove_depth = 1.5
oring_groove_width = 1.8
# Sol pencere: 2 adet O-ring kanalı
or_L1 = Part.makeCylinder(13.5, oring_groove_width,
                           FreeCAD.Vector(3, 20, 20),
                           FreeCAD.Vector(1, 0, 0))
or_L1_inner = Part.makeCylinder(12.05, oring_groove_width,
                                 FreeCAD.Vector(3, 20, 20),
                                 FreeCAD.Vector(1, 0, 0))
or_L1 = or_L1.cut(or_L1_inner)

or_L2 = Part.makeCylinder(13.5, oring_groove_width,
                           FreeCAD.Vector(6, 20, 20),
                           FreeCAD.Vector(1, 0, 0))
or_L2 = or_L2.cut(or_L1_inner)

# Sağ pencere O-ring kanalları
or_R1 = Part.makeCylinder(13.5, oring_groove_width,
                           FreeCAD.Vector(141, 20, 20),
                           FreeCAD.Vector(1, 0, 0))
or_R1 = or_R1.cut(or_L1_inner)

or_R2 = Part.makeCylinder(13.5, oring_groove_width,
                           FreeCAD.Vector(144, 20, 20),
                           FreeCAD.Vector(1, 0, 0))
or_R2 = or_R2.cut(or_L1_inner)

# Gaz giriş portu (üstten, Ø3.5mm NPT hazırlık)
gas_in = Part.makeCylinder(1.75, 20, FreeCAD.Vector(40, 20, 40),
                            FreeCAD.Vector(0, 0, -1))
# Gaz çıkış portu
gas_out = Part.makeCylinder(1.75, 20, FreeCAD.Vector(110, 20, 40),
                             FreeCAD.Vector(0, 0, -1))

# 1/8" NPT kılavuz delikleri (M6×1 NPT adaptör için ön delik)
npt_in  = Part.makeCylinder(3.5, 8, FreeCAD.Vector(40, 20, 40),
                             FreeCAD.Vector(0, 0, -1))
npt_out = Part.makeCylinder(3.5, 8, FreeCAD.Vector(110, 20, 40),
                             FreeCAD.Vector(0, 0, -1))

# M3 montaj delikleri (4 köşe, tam derinlik)
m3_drill = 1.5
m3_1 = Part.makeCylinder(m3_drill, 40, FreeCAD.Vector(5, 5, 0),
                          FreeCAD.Vector(0, 0, 1))
m3_2 = Part.makeCylinder(m3_drill, 40, FreeCAD.Vector(5, 35, 0),
                          FreeCAD.Vector(0, 0, 1))
m3_3 = Part.makeCylinder(m3_drill, 40, FreeCAD.Vector(145, 5, 0),
                          FreeCAD.Vector(0, 0, 1))
m3_4 = Part.makeCylinder(m3_drill, 40, FreeCAD.Vector(145, 35, 0),
                          FreeCAD.Vector(0, 0, 1))

# Kesme işlemi
result = body
result = result.cut(channel)
result = result.cut(qw_L)
result = result.cut(qw_R)
result = result.cut(or_L1)
result = result.cut(or_L2)
result = result.cut(or_R1)
result = result.cut(or_R2)
result = result.cut(gas_in)
result = result.cut(gas_out)
result = result.cut(npt_in)
result = result.cut(npt_out)
result = result.cut(m3_1)
result = result.cut(m3_2)
result = result.cut(m3_3)
result = result.cut(m3_4)

# STEP olarak kaydet
Part.export([result], "/tmp/Optik_Hucre_254nm.step")
doc.recompute()
print("STEP dosyası kaydedildi: /tmp/Optik_Hucre_254nm.step")
