# REV-B Konsolide Durum DokÃ¼manÄ± â€” v2.7

Bu dokÃ¼man, ozon terapi cihazÄ± iÃ§i 254nm UV fotometri modÃ¼lÃ¼nÃ¼n
Rev-B (ayrÄ±k uzun optik hÃ¼cre mimarisi) sÃ¼recinde alÄ±nan tÃ¼m kararlarÄ±
tek yerde Ã¶zetler. Sonraki tÃ¼m tasarÄ±m adÄ±mlarÄ± (elektronik mimari,
BOM seÃ§imi, PCB/KiCad, mekanik CAD) bu dokÃ¼mana referans vermelidir.

---

## 1. Ana Mimari KararÄ± (REV-B-001 â€” KAPANDI)

PCB Ã¼stÃ¼ kompakt mini hÃ¼cre (eski v2.4/v2.5, L=2mmâ†’0.6mm) **ana Ã¼retim
yolu deÄŸildir**, arÅŸiv/referans niteliÄŸindedir.

**Yeni ana mimari:**
- AyrÄ±k, uzun gÃ¶vdeli optik hÃ¼cre (250-350mm sÄ±nÄ±fÄ±)
- AyrÄ±k kontrol/Ã¶lÃ§Ã¼m PCB
- Optik hÃ¼creye yakÄ±n TIA/preamp kart
- HÃ¼cre â†” PCB arasÄ± kÄ±sa, ekranlÄ± kablo/konnektÃ¶r
- SÄ±caklÄ±k, basÄ±nÃ§, debi ve gÃ¼venlik interlock giriÅŸleri

---

## 2. Aktif Optik Yol (REV-B-003 â€” KAPANDI, Gate A3)

| Parametre | DeÄŸer |
|---|---|
| **Aktif optik yol (cuvette gap)** | **0.6 mm â€” SABÄ°T** |
| DoÄŸrulama aralÄ±ÄŸÄ± | 0.4 / 0.6 / 0.8 mm |
| 1.0 mm | Sadece doyum sÄ±nÄ±rÄ± kontrolÃ¼ iÃ§in |
| 50/100/150mm yaklaÅŸÄ±mÄ± | Ä°PTAL â€” terapÃ¶tik aralÄ±kta (1-100 Âµg/mL) doyuma gider |
| Fiziksel gÃ¶vde boyu | 250-350mm sÄ±nÄ±fÄ± â€” **aktif optik yoldan AYRI parametre** |

**Beer-Lambert doÄŸrulamasÄ± (3 baÄŸÄ±msÄ±z kaynak Ã¶rtÃ¼ÅŸÃ¼yor):**
- A(1 Âµg/mL) @ 0.6mm = 0.0086
- A(100 Âµg/mL) @ 0.6mm = 0.864
- A(120 Âµg/mL) @ 0.6mm = 1.036
- TÃ¼m deÄŸerler ADC dinamik aralÄ±ÄŸÄ±nda (A_min=0.005, A_max=1.5)

ALPHA=308.2 atmâ»Â¹cmâ»Â¹ (IOA 002/87F, BMT TN-1 doÄŸrulamalÄ±), K_SPAN=18.49

---

## 3. TIA/Preamp Konumu (REV-B-004 â€” KAPANDI)

**Karar: TIA/preamp, optik hÃ¼creye yakÄ±n kÃ¼Ã§Ã¼k preamp kartÄ±nda.**

GerekÃ§e:
- Fotodiyot akÄ±mÄ± (pA-nA) kablo ile taÅŸÄ±nÄ±rsa: bant geniÅŸliÄŸi sÄ±nÄ±rÄ±
  (300mm kabloda ~530Hz), gÃ¼rÃ¼ltÃ¼ kazancÄ± artÄ±ÅŸÄ±, EMI riski
- TIA Ã§Ä±kÄ±ÅŸÄ± (mV voltaj) kabloya dayanÄ±klÄ±
- 0.6mm optik yolda dÃ¼ÅŸÃ¼k konsantrasyonlarda (1 Âµg/mL, A=0.0086)
  sinyal kÃ¼Ã§Ã¼k â€” kaynaÄŸÄ±nda yÃ¼kseltilmeli

**Kablo/konnektÃ¶r (5 damar, ekranlÄ±):**
TIA_REF_OUT, TIA_MEAS_OUT, GNDA, +3V3_A, SHIELD
Tek nokta topraklama: shield sadece ana PCB ucunda chassis GND'ye.
KonnektÃ¶r: JST GH / Molex PicoBlade 5pin.

Preamp kart iÃ§eriÄŸi: D2/D3 fotodiyot Ã§ifti, U2 (OPA2188 dual TIA),
Rf1/Rf2/Cf1/Cf2, R1/R2 bias, GNDA yÄ±ldÄ±z nokta.

---

## 4. Mekanik CAD (REV-B-002/009 â€” taslak hazÄ±r, detaylandÄ±rma aÃ§Ä±k)

Parametrik OpenSCAD modeli (`01_Mekanik_Optik/CAD/uzun_optik_hucre_v2_7.scad`):

| Parametre | DeÄŸer |
|---|---:|
| govde_uzunluk | 300mm (250-350 sÄ±nÄ±fÄ±nda, parametrik) |
| **cuvette_gap** | **0.6mm â€” baÄŸÄ±msÄ±z, sabit parametre** |
| sim_kalinlik | 0.6mm (SS316 precision shim) |
| pencere_cap/kalinlik | 10mm / 3mm (quartz) |
| gaz_port_cap | 6mm |
| uv_yuva / fotodiyot_yuva | 12Ã—15mm / 10Ã—12mm |
| montaj_delik | 4Ã— M4 |

GÃ¶vde uzunluÄŸu deÄŸiÅŸtirildiÄŸinde cuvette_gap SABÄ°T 0.6mm kalÄ±r â€”
REV-B-009 kabul kriteri karÅŸÄ±landÄ±.

**AÃ§Ä±k:** O-ring kanallarÄ±, preamp montaj detayÄ±, UV kaynak elektrik
geÃ§iÅŸi, gaz port fitting standardÄ±.

---

## 5. Firmware â€” T/P/Debi Kompanzasyonu (REV-B-006 â€” KAPANDI, Gate B1)

SÄ±caklÄ±k + basÄ±nÃ§ + debi kompanzasyonu **ZORUNLU** hale getirildi
(opsiyonel deÄŸil). 35/35 test PASS.

**Yeni veri alanlarÄ±:**
- `AdcPkt_t.pressure_kpa`, `AdcPkt_t.flow_ml_min`
- `PhotoResult_t.ug_ml_norm` (T/P normalize Ã§Ä±ktÄ±)

**Yeni durum kodlarÄ±:**
- `PS_NO_PRESSURE` (8) â€” basÄ±nÃ§ sensÃ¶rÃ¼ yok/aralÄ±k dÄ±ÅŸÄ± (50-150kPa)
- `PS_NO_FLOW` (9) â€” debi sensÃ¶rÃ¼ yok/arÄ±zalÄ±
- `PS_FLOW_FAULT` (10) â€” debi FLOW_MIN (50mL/dak) altÄ±nda

**EÅŸikler:** PRESSURE_MIN/MAX=50/150kPa, FLOW_MIN/MAX=50/2000 mL/dak

CAL_MAGIC: "O3M7", CAL_VERSION 0x0007 (Flash silinmeli).

**AÃ§Ä±k:** ADC_Task'Ä±n bu alanlarÄ± gerÃ§ek sensÃ¶r verisiyle doldurmasÄ±;
BMP388 (basÄ±nÃ§) ve debi sensÃ¶rÃ¼/FLOW_OK donanÄ±m entegrasyonu.

---

## 6. PCB I/O Gereksinim Tablosu (REV-B-005 â€” yeni kapsam, OPEN)

YÃ¼klenen v2.7 paketi (`09_PCB_Uzmani_Baslama/PCB_IO_GEREKSINIM_TABLOSU_v2_7.csv`)
REV-B-005'i geniÅŸletti. Yeni elektronik bloklar:

| Grup | Sinyaller | Not |
|---|---|---|
| UV sÃ¼rÃ¼cÃ¼ | UV_EN, UV_PWM/SET, UV_FAULT | LED/lamba seÃ§imine gÃ¶re |
| Fotodiyot | PD_TIA_OUT, PD_REF (opsiyonel dual-beam) | Preamp'ten geliyor |
| Valf (3 adet) | V_SAMPLE, V_ZERO, V_PURGE | MOSFET + flyback/TVS |
| SensÃ¶r | PRESSURE_IN, TEMP_IN, FLOW_OK, FLOW_ANALOG | Gate B1 ile uyumlu |
| GÃ¼venlik | DESTRUCTOR_OK | Hata â†’ ozon Ã¼retimi kilitlenir |
| HaberleÅŸme | UART, RS485 (opsiyonel), CAN (opsiyonel) | i-mode ana karta gÃ¶re |
| Programlama | SWDIO/SWCLK | |

**Ã–nerilen 6 PCB bÃ¶lgesi:**
1. Optik/TIA analog bÃ¶lge
2. UV sÃ¼rÃ¼cÃ¼ bÃ¶lgesi
3. MCU/ADC/dijital bÃ¶lge
4. HaberleÅŸme transceiver bÃ¶lgesi
5. Valf/power driver bÃ¶lgesi
6. KonnektÃ¶r/harness bÃ¶lgesi

Analog bÃ¶lge; valf sÃ¼rÃ¼cÃ¼leri, DC/DC, UV driver ve dijital
haberleÅŸme hatlarÄ±ndan uzak tutulacak.

---

## 7. Ã–n BOM (REV-B-005 destekleyici, "SEÃ‡Ä°LECEK" kalemler)

| Kalem | Durum |
|---|---|
| UV-C kaynak (254nm) | SEÃ‡Ä°LECEK |
| Ã–lÃ§Ã¼m + referans fotodiyot | SEÃ‡Ä°LECEK |
| TIA opamp (dÃ¼ÅŸÃ¼k bias akÄ±mlÄ±) | SEÃ‡Ä°LECEK |
| ADC (yÃ¼ksek Ã§Ã¶zÃ¼nÃ¼rlÃ¼k) | SEÃ‡Ä°LECEK |
| MCU/arayÃ¼z (i-mode uyumlu) | SEÃ‡Ä°LECEK |
| SÄ±caklÄ±k/basÄ±nÃ§/debi sensÃ¶rleri | SEÃ‡Ä°LECEK |
| EkranlÄ± kablo + konnektÃ¶r seti | SEÃ‡Ä°LECEK |
| Quartz pencere Ã—2 | SEÃ‡Ä°LECEK |
| Ozon uyumlu conta (FFKM/PTFE) | SEÃ‡Ä°LECEK |
| 0.4/0.6/0.8/1.0mm shim seti | 0.6mm ANA HEDEF, diÄŸerleri TEST |
| GÃ¶vde (siyah anodize Al, 250-350mm) | MEKANÄ°K TASARIM |

---

## 8. Test PlanÄ± (REV-B-007 â€” OPEN)

0.4/0.6/0.8mm karÅŸÄ±laÅŸtÄ±rmalÄ± bench testi (0.6mm ana hedef),
1.0mm doyum sÄ±nÄ±r kontrolÃ¼. AyrÄ±ca: zero/span tekrarlanabilirlik,
T/P kompanzasyon doÄŸrulama, debi etkisi, pencere kirlenme/servis
senaryosu, UV/gaz gÃ¼venliÄŸi, destructor/tahliye kontrolÃ¼.

---

## 9. AÃ§Ä±k Ä°ÅŸ Kalemleri Ã–zeti (Ã¶ncelik sÄ±rasÄ±)

| ID | Konu | Durum |
|---|---|---|
| REV-B-001 | Ana mimari | KAPANDI |
| REV-B-003 | 0.6mm aktif optik yol | KAPANDI (Gate A3) |
| REV-B-004 | TIA/preamp konumu | KAPANDI |
| REV-B-006 | T/P/debi firmware | KAPANDI (Gate B1, 35/35 PASS) |
| REV-B-002/009 | Mekanik CAD detaylandÄ±rma | Taslak hazÄ±r, devam ediyor |
| REV-B-005 | PCB ÅŸematik/layout (6 bÃ¶lge, geniÅŸletilmiÅŸ kapsam) | OPEN â€” sÄ±radaki |
| REV-B-007 | 0.4/0.6/0.8/1.0mm bench test | OPEN |
| BOM seÃ§imi | "SEÃ‡Ä°LECEK" kalemlerin netleÅŸtirilmesi | OPEN |

---

## 10. Sonraki AdÄ±mlar (sÄ±ralÄ±)

1. ~~Konsolide durum dokÃ¼manÄ±~~ (bu dokÃ¼man)
2. Yeni 6 bÃ¶lgeli elektronik mimari / ÅŸematik blok diyagramÄ±
3. BOM'daki "SEÃ‡Ä°LECEK" parÃ§alar iÃ§in seÃ§im kriterleri
4. Mekanik CAD detaylandÄ±rma (O-ring, fitting, preamp montaj)
5. KiCad ÅŸematik/PCB tasarÄ±mÄ± (REV-B-005)
6. Bench doÄŸrulama testi (REV-B-007)


