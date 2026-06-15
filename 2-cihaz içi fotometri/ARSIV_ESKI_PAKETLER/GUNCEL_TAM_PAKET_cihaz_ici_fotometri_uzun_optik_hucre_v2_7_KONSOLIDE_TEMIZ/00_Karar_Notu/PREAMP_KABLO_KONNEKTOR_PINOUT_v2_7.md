# Preamp â†” Ana PCB Kablo/KonnektÃ¶r Pinout â€” Rev-B v2.7

## Kapsam

TIA_KONUM_KARARI_v2_7.md kararÄ±nÄ±n uygulanmasÄ±: preamp kart hÃ¼creye
bitiÅŸik, ana PCB'ye ekranlÄ± kablo ile baÄŸlanÄ±r. Bu dokÃ¼man kablo
damar sayÄ±sÄ±nÄ±, pinout'u, konnektÃ¶r seÃ§imini ve EMI/sÄ±zÄ±ntÄ±
gereksinimlerini tanÄ±mlar.

## Sinyal Listesi

| # | Sinyal | Tip | Kaynak â†’ Hedef | Not |
|---|---|---|---|---|
| 1 | TIA_REF_OUT | Analog voltaj (0-3.3V) | Preamp â†’ Ana PCB | D2 (referans fotodiyot) TIA Ã§Ä±kÄ±ÅŸÄ± |
| 2 | TIA_MEAS_OUT | Analog voltaj (0-3.3V) | Preamp â†’ Ana PCB | D3 (Ã¶lÃ§Ã¼m fotodiyot) TIA Ã§Ä±kÄ±ÅŸÄ± |
| 3 | GNDA | Analog ground | Ortak | TIA/preamp analog referans â€” ayrÄ± pin, ana PCB GNDA ile birleÅŸir |
| 4 | +3V3_A | GÃ¼Ã§ | Ana PCB â†’ Preamp | OPA2188 ve fotodiyot besleme |
| 5 | SHIELD/GND | Ekran + dijital ground | Ortak | Kablo Ã¶rgÃ¼ ekranÄ±, sadece ana PCB ucunda GND'ye baÄŸlanÄ±r (tek nokta topraklama) |

**Minimum 5 damar, ekranlÄ±.**

## KonnektÃ¶r Tercihi

| Taraf | KonnektÃ¶r | GerekÃ§e |
|---|---|---|
| Preamp kart | JST GH veya Molex PicoBlade, 5 pin, dik aÃ§Ä± | KÃ¼Ã§Ã¼k, hÃ¼cre yanÄ± sÄ±nÄ±rlÄ± alan |
| Ana PCB | AynÄ± seri, 5 pin, dÃ¼z aÃ§Ä± | Kart Ã¼stÃ¼ montaj kolaylÄ±ÄŸÄ± |
| Kablo | AWG28-30, ekranlÄ±, 5 damar (4 sinyal + ekran) | DÃ¼ÅŸÃ¼k kapasitans, esnek |

Alternatif (daha yÃ¼ksek gÃ¼venilirlik / ozon-nem ortamÄ±): IP-rated
push-pull konnektÃ¶r (Ã¶rn. LEMO benzeri) preamp tarafÄ±nda â€” eÄŸer
preamp kart hÃ¼cre gÃ¶vdesi iÃ§inde nem/ozon maruziyetine aÃ§Ä±ksa.
Final seÃ§im mekanik CAD'de hÃ¼cre-preamp mesafesine gÃ¶re netleÅŸecek.

## Tek Nokta Topraklama (Star Grounding)

```
Preamp GNDA â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”
                               â”œâ”€â”€â†’ Ana PCB GNDA (yÄ±ldÄ±z nokta)
Preamp kart gÃ¶vde/shield â”€â”€â”€â”€â”€â”€â”˜    (ayrÄ±, GND'den izole)

Kablo Ã¶rgÃ¼ (shield) â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â†’ SADECE ana PCB ucunda
                                       chassis GND'ye baÄŸlÄ±
                                       (preamp ucunda AÃ‡IK â€”
                                       ground loop Ã¶nleme)
```

Bu, v2.4'teki GNDA/GND izolasyon prensibinin (0Î© direnÃ§/ferrit bead)
kablo Ã¼zerinden devamÄ±dÄ±r.

## Kablo UzunluÄŸu ve Bant GeniÅŸliÄŸi Etkisi

TIA Ã§Ä±kÄ±ÅŸÄ± voltaj sinyali olduÄŸu iÃ§in kablo kapasitansÄ± (~15-30pF
@ 150-300mm) artÄ±k kritik deÄŸil â€” TIA_KONUM_KARARI_v2_7.md'deki
analiz, bu kapasitansÄ±n TIA GÄ°RÄ°ÅžÄ°NDE (akÄ±m tarafÄ±nda) sorun
olduÄŸunu gÃ¶sterdi. Ã‡Ä±kÄ±ÅŸta (voltaj tarafÄ±nda) aynÄ± kapasitans
ihmal edilebilir bir RC gecikmesi yaratÄ±r (R_out~ohm seviyesi
Ã— C_kablo â†’ Âµs altÄ±).

**SonuÃ§: kablo uzunluÄŸu 150-300mm aralÄ±ÄŸÄ±nda Ã¶lÃ§Ã¼m performansÄ±nÄ±
etkilemez.**

## Ana PCB TarafÄ± KonnektÃ¶r Pinleri (Eski v2.4 ile KarÅŸÄ±laÅŸtÄ±rma)

v2.4'te ana PCB Ã¼zerindeki ÅŸu netler artÄ±k KABLO ÃœZERÄ°NDEN gelecek:

| v2.4 net adÄ± | v2.7 karÅŸÄ±lÄ±ÄŸÄ± |
|---|---|
| TIA_A (U2 pin1 Ã§Ä±kÄ±ÅŸÄ±, doÄŸrudan PCB izi) | TIA_REF_OUT (konnektÃ¶r pini) |
| TIA_B (U2 pin7 Ã§Ä±kÄ±ÅŸÄ±, doÄŸrudan PCB izi) | TIA_MEAS_OUT (konnektÃ¶r pini) |
| GNDA (PCB Ã¼zeri yÄ±ldÄ±z nokta) | GNDA (konnektÃ¶r pini, preamp'ten geliyor) |

ADC giriÅŸ filtreleri (C5, C6 â€” v2.4'te R3/R4 sonrasÄ±) ana PCB'de
kalÄ±r, artÄ±k preamp konnektÃ¶rÃ¼nden gelen TIA_REF_OUT/TIA_MEAS_OUT'u
filtreler.

## Durum

REV-B-005'in alt maddesi olarak: pinout ve konnektÃ¶r tipi TANIMLANDI.
Mekanik CAD (REV-B-002/009) bu konnektÃ¶rÃ¼n hÃ¼cre gÃ¶vdesindeki
Ã§Ä±kÄ±ÅŸ noktasÄ±nÄ± ve kablo yÃ¶nlendirmesini belirleyecek.


