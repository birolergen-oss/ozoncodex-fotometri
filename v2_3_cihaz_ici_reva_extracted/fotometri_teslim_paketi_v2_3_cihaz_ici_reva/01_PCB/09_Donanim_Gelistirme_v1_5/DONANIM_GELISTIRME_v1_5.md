# Donanım Geliştirme Notu — v1.5

**Tarih:** 2026-05-17  
**Kaynak:** v1.4 donanım tasarım dosyası açık kararlar + v1.3c EVT gereksinimleri

---

## v1.4'teki Açık Kararlar ve v1.5 Çözümleri

| Karar ID | v1.4 Durumu | v1.5 Çözümü |
|----------|-------------|-------------|
| HW-01 | TIA bias belirsiz | JP1/JP2 jumper — GND veya 150mV VBIAS_A seçimi |
| HW-04 | U2 MPN belirsiz | OPA2188**AIDR** (SOIC-8 dual) olarak netleştirildi |
| HW-06 | Şase-GND belirsiz | C_CHASSIS 1nF + R_CHASSIS DNP — EMC testinde seçim |
| HW-07 | ESD yok | U6/U7 PRTR5V0U2X + 33Ω seri — UART/IO koruma |

---

## Şematik Değişiklikleri (v1.5)

### 1. ESD Koruma (U6, U7, R_TX, R_RX, R_MOD, R_CAL)

Ozon jeneratörü içi HV/korona sürücü, UART ve dijital IO hatlarını tehdit eder.

```
J1:3 (UART_TX_IN) ─── R_TX 33Ω ─── U6 PRTR5V0U2X ─── PA9 (STM32)
J1:4 (UART_RX_IN) ─── R_RX 33Ω ─── U6 PRTR5V0U2X ─── PA10 (STM32)
J1:6 (MOD_EN)     ─── R_MOD 33Ω ── U7 PRTR5V0U2X ─── PB1 (STM32)
J1:7 (CAL_IN)     ─── R_CAL 33Ω ── U7 PRTR5V0U2X ─── PB3 (STM32)
```

**PRTR5V0U2X:** Rail-to-rail dual ESD diyot, 5V klamp, SOT-363 (SC-70-6).  
İki kanal tek pakette → U6 = UART, U7 = MOD/CAL.

### 2. TIA Bias Jumper (JP1, JP2, R_BIAS_HI, R_BIAS_LO, C_BIAS)

HW-01 kararı — fotodiyot non-inverting giriş bias stratejisi EVT'de doğrulanacak.

```
Seçenek A (JP1/JP2 pin 1-2 kısa):
  U2A/U2B (+) ─── GNDA
  Basit fotovoltaik mod — düşük dark current

Seçenek B (JP1/JP2 pin 2-3 kısa):
  U2A/U2B (+) ─── VBIAS_A (≈150mV)
  Offset bias — ADC sıfır raya yapışmaz
  VBIAS_A = +3V3_A × 1kΩ / (22kΩ + 1kΩ) = 143mV
```

EVT'de her iki seçenek denenecek, ADC değer dağılımı ve gürültü karşılaştırılacak.

### 3. Rf/Cf Opsiyon Footprint'ler (Rf1_1M/10M/100M, Cf1_10p/22p/47p)

Her kanal için paralel 3× 1206 footprint.  
EVT başlangıcı: **Rf=10MΩ, Cf=10pF** monte, diğerleri DNP.

| Rf | Beklenen Iph | ADC hedefi | Ne zaman dene |
|----|-------------|-----------|---------------|
| 1 MΩ | >10 nA | 500–2000 LSB | Lamba çok güçlüyse |
| 10 MΩ | ~1 nA | 500–3500 LSB | EVT başlangıcı |
| 100 MΩ | <0.1 nA | 200–1000 LSB | Zayıf lamba/uzun hücre |

### 4. OPA2188 MPN Netleştirmesi

**Sorun:** OPA2188**AIDBVR** = SOT-23-5 **tek** kanal, **SOIC-8 DEĞİL**.

**v1.5 düzeltmesi:**
- U2 için doğru MPN: **OPA2188AIDR** (SOIC-8, dual kanal)
- Footprint: `Package_SO:SOIC-8_3.9x4.9mm_P1.27mm` — AYNI kalıyor
- BOM'da düzeltildi

### 5. Şase-GND Bağlantısı (C_CHASSIS, R_CHASSIS)

```
J1:8 (CHASSIS) ─┬─ C_CHASSIS 1nF ─── DGND   (EVT başlangıcı)
                 └─ R_CHASSIS 1MΩ ─── DGND   (DNP — EMC testinde değerlendir)
```

Üç seçenek bench/EMC testinde karşılaştırılacak:
- **A:** Direkt GND (R_CHASSIS 0Ω, C_CHASSIS DNP)
- **B:** Kapasitif 1nF (C_CHASSIS, R_CHASSIS DNP) — EVT başlangıcı
- **C:** RC paralel (her ikisi monte)

---

## PCB Layout Ek Kuralları (v1.5)

1. U6/U7 PRTR5V0U2X — J1 konektörüne mümkün olduğunca yakın (<5mm), seri dirençler ile birlikte F.Cu üzerinde.
2. JP1/JP2 jumper'lar — TIA bölgesine yakın, izin verilirse solder köprü pad'i olabilir.
3. R_BIAS_HI/LO/C_BIAS — +3V3_A bölgesinde, AGND adası içinde.
4. Rf opsiyonları (3× paralel 1206) — opamp pinlerine <3mm, guard ring içinde.
5. C_CHASSIS — J1:8 pad'ine <3mm, DGND düzlemine via ile.

---

## EVT Bring-Up Test Skripti (yeni)

`evt_bringup_test.py` — UART üzerinden 7 otomatik test:

```
T01: UART haberleşme doğrulama
T02: Güç rayları (dolaylı)
T03: TIA karanlık offset (<50mV)
T04: ADC gürültü σ (<5 LSB)
T05: Sıfır absorbans ozonsuz (<0.005)
T06: 1 ppm span doğruluğu (±10%)
T07: ALARM_N fonksiyon
```

Kullanım: `python3 evt_bringup_test.py --port /dev/ttyUSB0`

---

## BOM Özet Değişikliği

| Değişiklik | Adet | Toplam etki |
|-----------|------|------------|
| U6/U7 PRTR5V0U2X (YENİ) | 2 | +$0.76 |
| R_TX/RX/MOD/CAL 33Ω (YENİ) | 4 | +$0.12 |
| JP1/JP2 jumper (YENİ) | 2 | +$0.30 |
| R_BIAS_HI/LO, C_BIAS (YENİ) | 3 | +$0.09 |
| C_CHASSIS, R_CHASSIS (YENİ) | 2 | +$0.08 |
| Rf/Cf opsiyon DNP (YENİ) | 6 stok | +$3.88 stok |
| U2 MPN düzeltme | — | Fiyat değişmedi |
| **v1.5 EVT monte toplam** | | **~$131.50** |
| **v1.4 ile fark (monte)** | | **+$14** |

---

## Kalan Açık İşler (v1.5 sonrası)

1. KiCad şemasına v1.5 değişikliklerini merge et → ERC çalıştır
2. PCB layout'u güncelle: U6/U7/JP1/JP2/R_BIAS/C_CHASSIS ekle
3. DRC/ERC → Gerber üret
4. EVT kartını yap, `evt_bringup_test.py` çalıştır
5. TIA bias karşılaştırması: JP=GNDA vs JP=VBIAS_A — ADC değerleri kaydet
6. Rf değeri bench testi: 1M/10M/100M — ADC 1000-3500 LSB hedefi
7. HV sürücü açıkken EMI/ADC gürültü testi
8. Şase-GND seçeneği: A/B/C karşılaştırma
EOF
