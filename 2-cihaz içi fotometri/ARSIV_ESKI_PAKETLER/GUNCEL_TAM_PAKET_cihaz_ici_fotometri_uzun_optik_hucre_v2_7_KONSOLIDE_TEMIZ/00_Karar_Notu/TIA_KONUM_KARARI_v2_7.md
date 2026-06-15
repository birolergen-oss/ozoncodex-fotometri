# TIA/Preamp Konum KararÄ± â€” Rev-B v2.7

## KARAR: ONAYLANDI

**TIA/preamp, optik hÃ¼creye yakÄ±n kÃ¼Ã§Ã¼k preamp kartÄ±nda olacak.**
Ana PCB'de TIA YOK â€” sadece preamp Ã§Ä±kÄ±ÅŸÄ±nÄ± (voltaj seviyesi)
alacak ADC/kontrol devresi olacak.

## GerekÃ§e

Fotodiyot Ã§Ä±kÄ±ÅŸÄ± akÄ±m sinyali (pAâ€“nA seviyesinde), TIA'dan Ã¶nce
son derece hassas ve yÃ¼ksek empedanslÄ±dÄ±r. Bu sinyali kablo Ã¼zerinden
taÅŸÄ±mak:

1. **Bant geniÅŸliÄŸi sÄ±nÄ±rÄ±:** Kablo kapasitansÄ± (~100pF/m) Ã— Rf=10MÎ©
   geri besleme direnci â†’ 300mm kabloda ~530Hz -3dB noktasÄ±.
   Beer-Lambert Ã¶lÃ§Ã¼mÃ¼ iÃ§in yeterli ama marjinal.

2. **GÃ¼rÃ¼ltÃ¼ kazancÄ± artÄ±ÅŸÄ±:** TIA giriÅŸ kapasitansÄ± (kablo dahil)
   yÃ¼kseldikÃ§e opamp gÃ¼rÃ¼ltÃ¼ kazancÄ± artar â€” yÃ¼ksek empedanslÄ±
   dÃ¼ÄŸÃ¼mde her ek pF gÃ¼rÃ¼ltÃ¼ye katkÄ± yapar.

3. **EMI hassasiyeti:** YÃ¼ksek empedanslÄ± akÄ±m hattÄ± boyunca
   elektromanyetik giriÅŸim toplama riski yÃ¼ksektir.

TIA Ã§Ä±ktÄ±ktan sonra sinyal mV seviyesinde voltaja dÃ¶nÃ¼ÅŸÃ¼r â€” bu,
kablo Ã¼zerinden taÅŸÄ±nmaya Ã§ok daha dayanÄ±klÄ±dÄ±r.

## Gate A3 ile TutarlÄ±lÄ±k

0.6mm aktif optik yol kararÄ± bu seÃ§imi gÃ¼Ã§lendiriyor: dÃ¼ÅŸÃ¼k
konsantrasyonlarda (1 Âµg/mL, Aâ‰ˆ0.0086) sinyal seviyesi zaten kÃ¼Ã§Ã¼k.
Bu kÃ¼Ã§Ã¼k sinyali kablo Ã¼zerinden taÅŸÄ±mak yerine kaynaÄŸÄ±nda
(hÃ¼cre yanÄ±nda) yÃ¼kseltmek doÄŸru yaklaÅŸÄ±mdÄ±r.

## Mimari Sonucu

```
â”Œâ”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”   ekranlÄ± kablo    â”Œâ”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”
â”‚  OPTÄ°K HÃœCRE     â”‚   (voltaj sinyali)  â”‚     ANA PCB           â”‚
â”‚  â”Œâ”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”  â”‚                     â”‚  - STM32G431          â”‚
â”‚  â”‚ Preamp Kart â”‚â”€â”€â”¼â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”¼â”€â†’ ADC                â”‚
â”‚  â”‚ - D2,D3     â”‚  â”‚   TIA_REF_OUT       â”‚  - DAC                â”‚
â”‚  â”‚ - U2 (TIA)  â”‚  â”‚   TIA_MEAS_OUT      â”‚  - I2C/UART/SWD       â”‚
â”‚  â”‚ - Rf/Cf     â”‚  â”‚   GNDA (referans)   â”‚  - GÃ¼Ã§ regÃ¼lasyonu     â”‚
â”‚  â””â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”˜  â”‚                     â”‚  - HMI/buton/OLED      â”‚
â””â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”˜                     â””â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”˜
```

## Preamp Kart Ä°Ã§eriÄŸi (taÅŸÄ±nacak bloklar)

Mevcut v2.4 ana PCB'den preamp karta taÅŸÄ±nacak bileÅŸenler:
- D2, D3 (S12742-254 fotodiyot Ã§ifti)
- U2 (OPA2188AIDR dual TIA)
- Rf1, Rf2, Cf1, Cf2 (geri besleme R/C)
- R1, R2 (TIA bias)
- JP1, JP2 (TIA bias jumper â€” v1.5a)
- GNDA yÄ±ldÄ±z noktasÄ± ve guard ring

## Ana PCB'de Kalacak / Eklenecek

- STM32G431CBU6, ADC, DAC, OLED, butonlar, UART/SWD (mevcut)
- C5, C6 (ADC giriÅŸ filtresi â€” preamp Ã§Ä±kÄ±ÅŸÄ±nÄ± alacak)
- **YENÄ°:** Preamp kart konnektÃ¶rÃ¼ (ekranlÄ± kablo arayÃ¼zÃ¼)
  - TIA_REF_OUT, TIA_MEAS_OUT (voltaj sinyalleri)
  - GNDA (preamp ground referansÄ±, ayrÄ± pin)
  - +3V3_A (preamp besleme)
- **YENÄ°:** SÄ±caklÄ±k sensÃ¶rÃ¼ giriÅŸi (hÃ¼cre sÄ±caklÄ±ÄŸÄ±, REV-B-006)
- **YENÄ°:** BasÄ±nÃ§ sensÃ¶rÃ¼ giriÅŸi (zorunlu, REV-B-006)
- **YENÄ°:** Debi/FLOW_OK giriÅŸi (REV-B-006)
- **YENÄ°:** Destructor/leak interlock giriÅŸi (REV-B-008)

## Kablo/KonnektÃ¶r Gereksinimleri

- EkranlÄ±, en az 5 damar: TIA_REF_OUT, TIA_MEAS_OUT, GNDA, +3V3_A, shield/GND
- Kablo uzunluÄŸu: hÃ¼cre-PCB mesafesine gÃ¶re (250-350mm gÃ¶vde sÄ±nÄ±fÄ±
  iÃ§inde, tipik <150mm kablo)
- KonnektÃ¶r: preamp tarafÄ± ve ana PCB tarafÄ± â€” ozon/nem ortamÄ±na
  dayanÄ±klÄ± seÃ§ilmeli (preamp kart hÃ¼creye yakÄ±n, sÄ±zÄ±ntÄ±ya maruz
  kalabilir)

## Durum

REV-B-004: **KAPANDI**
Sonraki: REV-B-005 (PCB yeniden yerleÅŸim â€” iki kartlÄ± mimari)


