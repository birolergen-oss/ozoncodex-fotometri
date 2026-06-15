# 254nm Ozon Fotometri Modülü — KiCad Proje Dosyaları

## Dosyalar

| Dosya | Açıklama |
|-------|----------|
| `fotometri_254nm.kicad_pro` | KiCad proje dosyası |
| `fotometri_254nm.kicad_sch` | KiCad 7 şematik dosyası |
| `fotometri_254nm.net` | Netlist (KiCad formatı) |

---

## KiCad'a Import — Adım Adım

### Yöntem A: Şematik Dosyasını Doğrudan Açma (Önerilen)

```
1. KiCad 7.x veya 8.x başlat
2. File → Open Project → fotometri_254nm.kicad_pro seç
3. Schematic Editor (eeschema) açılacak
4. Bileşenler otomatik yüklenecek — library linking gerekebilir
5. Tools → Update Schematic from PCB (henüz PCB yok, atlayın)
```

### Yöntem B: Netlist ile PCB Layout'a Geçiş

```
1. Şematik açıldıktan sonra: Tools → Generate Netlist
2. PCB Editor açın: File → New PCB
3. PCB Editor → Tools → Update PCB from Schematic
4. Bileşenleri yerleştirin (layout)
5. Routing yapın
6. File → Fabrication Outputs → Gerber Files
```

---

## Kütüphane Bağımlılıkları

KiCad standart kütüphanelerinden bileşenler kullanıldı.
Eksik kütüphane uyarısı gelirse:

```
Preferences → Manage Symbol Libraries → Add Library
```

Kullanılan kütüphaneler:
- `Device` — R, C, Crystal, Photodiode, Ferrite_Bead, D_TVS, Polyfuse, SW_Push
- `Connector_Generic` — Conn_01x02, Conn_01x08, Conn_02x05_Odd_Even
- `Amplifier_Operational` — OPA2188, TL071
- `Regulator_Linear` — LT3042, AP2112K-3.3
- `MCU_ST_STM32G4` — STM32G431CBUx
- `Display_OLED` — SSD1306_128x64 *(eklenmesi gerekebilir)*

### SSD1306 kütüphanesi yoksa:
```
KiCad Library → kicad-footprints GitHub reposundan indir
veya bileşeni Connector_Generic:Conn_01x04 ile temsil et
```

---

## Footprint Eşleştirme (CVpcb)

Şematikte footprint tanımları dahil. KiCad otomatik eşleştirecek.
Manuel kontrol gerektiren bileşenler:

| Ref | Footprint | Not |
|-----|-----------|-----|
| D2, D3 | TO-5-2_Window | TO-5 soket PCB'ye lehimle, dedektör sokete tak |
| U2 | SOIC-8 | Guard ring gerekli — layout dikkat |
| Rf1, Rf2 | R_1206 | 10MΩ yüksek değer — conformal coating gerekli |
| DSP1 | 4-pin OLED modül header | 0.96" modülün pin çıkışına göre ayarla |

---

## PCB Layout Kritik Notları

### Guard Ring (ZORUNLU)
```
U2 OPA2188 — kanal A ve B negatif giriş pinleri etrafına
guard ring çizgisi oluştur. Aynı potansiyele bağlı (U2 +giriş).
KiCad'da: Add Zone → "Guard" net → doldurmadan bırak.
```

### Analog GND Adası
```
AGND ve DGND ayrı copper pour bölgeleri.
Tek birleşme noktası: U3 LT3042 GND pini altında.
```

### Rf1/Rf2 Yerleşimi
```
Geri besleme direnci opamp IC gövdesine <3mm.
Parazit kapasitans kritik — uzun hat osilasyona yol açar.
```

### Katman Önerisi
```
Top (F.Cu)   : Sinyal
Inner1 (In1.Cu) : GND düzlemi
Inner2 (In2.Cu) : PWR düzlemi
Bottom (B.Cu) : Sinyal
```

---

## Gerber Export (Layout tamamlandıktan sonra)

```
KiCad PCB Editor:
File → Fabrication Outputs → Gerber Files

Gerber katmanlar:
  F.Cu     → .GTL (Front copper)
  B.Cu     → .GBL (Back copper)
  In1.Cu   → .G2  (Inner 1)
  In2.Cu   → .G3  (Inner 2)
  F.SilkS  → .GTO (Front silkscreen)
  B.SilkS  → .GBO (Back silkscreen)
  F.Mask   → .GTS (Front soldermask)
  B.Mask   → .GBS (Back soldermask)
  Edge.Cuts → .GKO (Board outline)

Drill files:
File → Fabrication Outputs → Drill Files
  → Excellon format, Metric
```

---

## Fabrika Seçimi (Gerber sonrası)

| Fabrika | Teslim | Not |
|---------|--------|-----|
| JLCPCB | 5-7 gün | 4 katmanlı destekler |
| PCBWay | 5-10 gün | SMD montaj hizmeti var |
| Türkiye | 3-5 gün | Yerli fabrika: Teknokas, Elit PCB |

**Öneri PCB boyutu:** 80×60 mm, 4 katman, 1.6mm FR4
**Gerekli kopya sayısı:** Prototip için 5 adet minimum

---

## Revizyon Geçmişi

| Versiyon | Tarih | Değişiklik |
|----------|-------|------------|
| EVT-0 | 2026-05-15 | İlk KiCad şematik — layout yapılmadı |
| EVT-1 | TBD | Bench test sonrası Rf/Cf güncelleme |
| DVT-0 | TBD | Layout + gerber + ilk üretim |
