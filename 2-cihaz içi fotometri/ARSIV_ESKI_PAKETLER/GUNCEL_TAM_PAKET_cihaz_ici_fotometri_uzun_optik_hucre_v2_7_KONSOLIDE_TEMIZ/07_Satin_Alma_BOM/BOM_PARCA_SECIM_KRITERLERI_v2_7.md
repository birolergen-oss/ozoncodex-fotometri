# BOM ParÃ§a SeÃ§im Kriterleri â€” v2.7 (REV-B-005 destekleyici)

Bu dokÃ¼man SATIN_ALMA_LISTESI_ON_BOM_v2_7.csv'deki "SEÃ‡Ä°LECEK"
kalemler iÃ§in seÃ§im kriterleri ve aday parÃ§a Ã¶nerilerini iÃ§erir.
Nihai MPN kararÄ± donanÄ±mcÄ±/PCB tasarÄ±mcÄ± tarafÄ±ndan verilecektir;
burada amaÃ§ arama alanÄ±nÄ± daraltmak ve fizibilite riskini dÃ¼ÅŸÃ¼rmektir.

---

## 1. UV-C kaynak (254nm)

**Kriterler:**
- Dalga boyu: 254nm merkezli, dar bant (Â±5nm tercih)
- Paket: SMD, quartz pencere (gaz ortamÄ±na dayanÄ±klÄ±)
- Optik gÃ¼Ã§: dÃ¼ÅŸÃ¼k-orta (0.6mm cuvette gap iÃ§in yÃ¼ksek gÃ¼ce gerek yok â€”
  A(100Âµg/mL)=0.864, ADC dinamik aralÄ±ÄŸÄ±nda, doyum riski dÃ¼ÅŸÃ¼k)
- PWM/sabit akÄ±m sÃ¼rÃ¼lebilir (UV_PWM/UV_SET ile uyumlu)

**Aday:**
- **Vishay VLMU35CM** â€” ~254nm civarÄ±, quartz pencere, 3.5Ã—3.5Ã—1.2mm
  SMD, 18mW radiant power, AlGaN teknoloji, mercury lamp yerine
  tasarlanmÄ±ÅŸ. Digikey'de mevcut.
- Alternatif: Crystal IS (Asahi Kasei) Optan serisi â€” spektroskopi/
  absorpsiyon Ã¶lÃ§Ã¼mÃ¼ iÃ§in tasarlanmÄ±ÅŸ UV LED'ler, daha yÃ¼ksek
  fiyat ama optik Ã¶lÃ§Ã¼m uygulamalarÄ±na Ã¶zel.

**Not:** Referans cihazÄ±mÄ±z ENVEA O342e de LED tabanlÄ± UV fotometri
kullanÄ±yor (254nm civarÄ±) â€” LED yaklaÅŸÄ±mÄ± endÃ¼stri standardÄ±na uygun,
geleneksel mercury lambaya gÃ¶re Ã¶mÃ¼r ve gÃ¼Ã§ avantajÄ± var.

**Risk:** DÃ¼ÅŸÃ¼k gÃ¼Ã§lÃ¼ UVC LED'lerin merkez dalga boyu toleransÄ±
(Â±1-5nm) ALPHA_O3 sabitini etkileyebilir â€” gelen partilerde
spektral karakterizasyon (datasheet + numune Ã¶lÃ§Ã¼m) Ã¶nerilir.

---

## 2. Ã–lÃ§Ã¼m + Referans fotodiyot

**Mevcut seÃ§im (v2.4'ten korunuyor â€” preamp kartÄ±na taÅŸÄ±nacak):**

| Ref | MPN | Ãœretici | Not |
|---|---|---|---|
| D2 (REF) | S12742-254 | Hamamatsu | TO-5, 254nm UV fotodetektÃ¶r |
| D3 (MEAS) | S12742-254 | Hamamatsu | TO-5, 254nm UV fotodetektÃ¶r |

**DeÄŸerlendirme:** Bu seÃ§im ayrÄ±k preamp kart mimarisinde de
GEÃ‡ERLÄ° â€” sadece konum deÄŸiÅŸti (ana PCB â†’ preamp kart), parÃ§a
deÄŸiÅŸmedi. v2.4 BOM notunda "stok sÄ±nÄ±rlÄ±, Hamamatsu yetkili
satÄ±cÄ±sÄ±na baÅŸvurun" uyarÄ±sÄ± var â€” REV-B-005 baÅŸlamadan stok
durumu teyit edilmeli.

**Alternatif (stok sorunuysa):** Hamamatsu S1226-5BQ veya S1336
serisi â€” UV-enhanced silikon fotodiyot, 254nm'de duyarlÄ±lÄ±ÄŸÄ±
kontrol edilmeli (S12742-254 254nm'e Ã¶zel optimize, alternatifler
daha geniÅŸ bant).

---

## 3. TIA opamp

**Mevcut seÃ§im (v2.4'ten korunuyor â€” preamp kartÄ±na taÅŸÄ±nacak):**

| Ref | MPN | Ãœretici | Not |
|---|---|---|---|
| U2 | OPA2188AIDR | Texas Instruments | Dual zero-drift, SOIC-8, guard ring zorunlu |

**DeÄŸerlendirme:** OPA2188 dÃ¼ÅŸÃ¼k bias akÄ±mÄ± (pA seviyesi) ve
zero-drift karakteristiÄŸi ile fotodiyot TIA uygulamalarÄ± iÃ§in
uygun â€” bu seÃ§im korunuyor. Preamp kartÄ±nda REF ve MEAS kanallarÄ±
iÃ§in tek dual-opamp paketi (2 kanal) yeterli.

---

## 4. ADC

**Kriterler:**
- STM32G431CBU6 dahili 12-bit ADC mevcut (v2.4'te kullanÄ±ldÄ±,
  ADC_REF/ADC_MEAS kanallarÄ±)
- 0.6mm optik yolda A(1Âµg/mL)=0.0086 â€” dÃ¼ÅŸÃ¼k konsantrasyonda
  sinyal farkÄ± kÃ¼Ã§Ã¼k, 12-bit (4096 seviye) sÄ±nÄ±rda kalabilir

**DeÄŸerlendirme â€” iki seÃ§enek:**

**(a) Dahili ADC ile devam (dÃ¼ÅŸÃ¼k maliyet, mevcut firmware uyumlu):**
12-bit, ADC_FULLSCALE=4095 zaten firmware'de tanÄ±mlÄ±. 1 Âµg/mL'de
ln_ratio=0.0086 â†’ V0/V oranÄ± Ã§ok kÃ¼Ã§Ã¼k fark; 12-bit'te ~1-2 LSB
fark anlamÄ±na gelebilir, oversampling (ADC_SAMPLES=64, mevcut)
ile gÃ¼rÃ¼ltÃ¼ azaltÄ±labilir.

**(b) Harici yÃ¼ksek Ã§Ã¶zÃ¼nÃ¼rlÃ¼klÃ¼ ADC (Ã¶rn. ADS1115, 16-bit I2C):**
DÃ¼ÅŸÃ¼k konsantrasyonlarda hassasiyeti artÄ±rÄ±r. ADS1115: 16-bit,
4 kanal, I2C, PGA dahili. Preamp kartÄ±nda veya ana PCB'de
TIA Ã§Ä±kÄ±ÅŸlarÄ±nÄ± okumak iÃ§in eklenebilir.

**Ã–neri:** Ã–nce (a) ile bench testte (REV-B-007, 0.4/0.6/0.8mm)
1 Âµg/mL civarÄ± SNR Ã¶lÃ§Ã¼lmeli. Yetersizse (b) eklenir â€” bu durumda
PCB I/O tablosundaki "PD_TIA_OUT" sinyali ADS1115'e yÃ¶nlendirilir,
STM32 I2C Ã¼zerinden okur.

---

## 5. MCU/arayÃ¼z

**Mevcut seÃ§im (v2.4'ten korunuyor):** STM32G431CBU6 â€” FreeRTOS,
4-task mimari (ADC/Calc/Cal/HMI), dahili 12-bit ADC, DAC, I2C/UART.

**DeÄŸerlendirme:** i-mode ana kart entegrasyonu UART/RS485/CAN
opsiyonlarÄ±ndan birini gerektirebilir. STM32G431 her Ã¼Ã§Ã¼nÃ¼ de
destekler (USART + bxCAN). Final transceiver seÃ§imi BÃ¶lge 4
(haberleÅŸme) footprint kararÄ±na baÄŸlÄ± â€” MCU deÄŸiÅŸmez.

---

## 6. SÄ±caklÄ±k sensÃ¶rÃ¼

**Kriterler:** I2C veya analog, gaz/hÃ¼cre sÄ±caklÄ±ÄŸÄ± (-10..60Â°C
yeterli aralÄ±k), Â±0.5Â°C civarÄ± doÄŸruluk T-kompanzasyonu iÃ§in kÃ¢fi.

**Aday:** BMP390 (aÅŸaÄŸÄ±da) zaten sÄ±caklÄ±k Ã¶lÃ§er â€” basÄ±nÃ§ sensÃ¶rÃ¼yle
birleÅŸik kullanÄ±labilir, ayrÄ± bir sÄ±caklÄ±k IC gerekmeyebilir.
AyrÄ± gerekirse: TMP117 (I2C, Â±0.1Â°C, yÃ¼ksek hassasiyet) veya
basit NTC termistÃ¶r (analog, dÃ¼ÅŸÃ¼k maliyet).

**Ã–neri:** BMP390'Ä±n dahili sÄ±caklÄ±k Ã¶lÃ§Ã¼mÃ¼ `AdcPkt_t.temp_c`
iÃ§in yeterli olabilir â€” ayrÄ± sensÃ¶r eklemeden Ã¶nce bu deÄŸerlendirilsin.

---

## 7. BasÄ±nÃ§ sensÃ¶rÃ¼

**KRÄ°TÄ°K GÃœNCELLEME:** Ã–nceki notlarda referans verilen **BMP388
artÄ±k obsolete (Ã¼retimden kalktÄ±)**. DoÄŸrudan yerine geÃ§en parÃ§a:

**Aday: Bosch BMP390**
- I2C/SPI, 24-bit, Â±3Pa relative accuracy
- 300-1250 hPa aralÄ±k (PRESSURE_MIN/MAX_KPA=50-150 firmware
  eÅŸikleriyle uyumlu â€” 50-150kPa = 500-1500hPa, BMP390 aralÄ±ÄŸÄ±nda)
- DÃ¼ÅŸÃ¼k gÃ¼Ã§ (3.4ÂµA @ 1Hz)
- Dahili sÄ±caklÄ±k Ã¶lÃ§Ã¼mÃ¼ de var (madde 6 ile sinerji)

Bu, REV-B-006 (Gate B1) firmware'inde `pressure_kpa` alanÄ±nÄ±
dolduracak ana sensÃ¶r adayÄ±dÄ±r.

---

## 8. Debi sensÃ¶rÃ¼ / FLOW_OK

**Kriterler:** Firmware eÅŸikleri FLOW_MIN=50, FLOW_MAX=2000 mL/dak
(Gate B1). PCB I/O tablosunda iki seÃ§enek var: FLOW_OK (dijital
var/yok) veya FLOW_ANALOG (analog Ã§Ä±kÄ±ÅŸ debi sensÃ¶rÃ¼).

**SeÃ§enekler:**
- **Basit/dÃ¼ÅŸÃ¼k maliyet:** Mekanik flow switch â†’ FLOW_OK dijital
  giriÅŸ. `flow_ml_min` alanÄ± bu durumda kalibre edilmiÅŸ sabit bir
  deÄŸer veya basit eÅŸik mantÄ±ÄŸÄ±yla doldurulur.
- **Hassas:** Analog debi sensÃ¶rÃ¼ (Ã¶rn. termal kÃ¼tle debi sensÃ¶rÃ¼,
  Sensirion SFM3000 serisi gaz debi sensÃ¶rleri) â†’ FLOW_ANALOG,
  ADC Ã¼zerinden `flow_ml_min` gerÃ§ek deÄŸeri okunur.

**Ã–neri:** Auto-zero (V_ZERO) ve numune (V_SAMPLE) hatlarÄ±nda debi
farkÄ± kritikse analog sensÃ¶r; sadece "akÄ±ÅŸ var/yok" yeterliyse
flow switch + FLOW_OK. Mekanik/pnÃ¶matik ekiple netleÅŸtirilecek
(I/O tablosu notu ile uyumlu).

---

## 9. EkranlÄ± kablo + KonnektÃ¶r seti

PREAMP_KABLO_KONNEKTOR_PINOUT_v2_7.md'de tanÄ±mlandÄ±:
- 5 damar, AWG28-30, ekranlÄ±, 150-300mm
- JST GH / Molex PicoBlade 5pin (preamp dik aÃ§Ä±, ana PCB dÃ¼z aÃ§Ä±)
- Alternatif: IP-rated push-pull konnektÃ¶r (ozon/nem ortamÄ± iÃ§in,
  mekanik CAD'de preamp-hÃ¼cre mesafesine gÃ¶re netleÅŸecek)

Valf kablo demeti ve i-mode ana kart konnektÃ¶rÃ¼ iÃ§in final seÃ§im
PCB_ELEKTRONIK_MIMARI_BLOK_DIYAGRAMI_v2_7.md BÃ¶lge 5/6 ile birlikte
netleÅŸtirilecek.

---

## 10. Quartz pencere

**Kriterler:** UV-grade fused silica, >90% geÃ§irgenlik @ 254nm,
Ã˜10mm, 3mm kalÄ±nlÄ±k (UZUN_OPTIK_HUCRE_CAD_TASLAGI_v2_7.md ile uyumlu).

**Not:** Standart kalite kontrol â€” gelen partilerde 254nm
geÃ§irgenlik test sertifikasÄ± istenmeli (UV-grade ile UV-fused
silica arasÄ±nda geÃ§irgenlik farkÄ± belirgin olabilir).

---

## 11. Ozon uyumlu conta

**Kriterler:** FFKM (Kalrez) tercih, PTFE alternatif. Silikon/Viton
KULLANILMAYACAK (UZUN_OPTIK_HUCRE_MEKANIK_OPTIK_SPEK_v2_7.md ile
uyumlu â€” ozon direnci).

**Boyut:** AS568 O-ring standardÄ±, quartz pencere Ã˜10mm'ye uygun
kesit â€” mekanik CAD detaylandÄ±rmasÄ±nda (O-ring kanalÄ±, aÃ§Ä±k madde)
netleÅŸecek.

---

## Ã–zet â€” Aksiyon Gerektiren Kritik Noktalar

| Kalem | Durum | Aksiyon |
|---|---|---|
| BasÄ±nÃ§ sensÃ¶rÃ¼ | **BMP388 obsolete** | BMP390'a geÃ§iÅŸ â€” firmware eÅŸikleri uyumlu |
| Fotodiyot D2/D3 | v2.4 seÃ§imi korunuyor | Stok durumu teyit edilmeli (Hamamatsu) |
| TIA U2 | v2.4 seÃ§imi korunuyor | DeÄŸiÅŸiklik yok |
| ADC | Dahili 12-bit ile baÅŸla | Bench testte 1Âµg/mL SNR'a gÃ¶re ADS1115 eklenebilir |
| UV kaynak | Vishay VLMU35CM aday | Spektral karakterizasyon Ã¶nerilir |
| Debi sensÃ¶rÃ¼ | FLOW_OK vs FLOW_ANALOG | Mekanik/pnÃ¶matik ekiple netleÅŸecek |


