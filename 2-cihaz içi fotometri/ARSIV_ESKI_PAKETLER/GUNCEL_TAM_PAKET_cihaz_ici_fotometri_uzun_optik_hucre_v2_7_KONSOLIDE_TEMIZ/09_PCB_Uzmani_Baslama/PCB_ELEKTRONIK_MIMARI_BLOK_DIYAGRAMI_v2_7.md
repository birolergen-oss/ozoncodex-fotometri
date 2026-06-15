# PCB Elektronik Mimari â€” 6 BÃ¶lgeli Blok DiyagramÄ± v2.7

## Kapsam

PCB_IO_GEREKSINIM_TABLOSU_v2_7.csv ve FOTOMETRI_ELEKTRONIK_MIMARI_FINAL_NOTU_v2_7.md
temel alÄ±narak, kontrol/Ã¶lÃ§Ã¼m PCB'sinin 6 fonksiyonel bÃ¶lgesi ve
aralarÄ±ndaki sinyal akÄ±ÅŸÄ± tanÄ±mlanmÄ±ÅŸtÄ±r. Bu dokÃ¼man REV-B-005'in
(yeni KiCad ÅŸematik/layout) yerleÅŸim planÄ± girdisidir.

## 6 BÃ¶lge â€” Sinyal EÅŸlemesi

### BÃ¶lge 1 â€” Optik/TIA analog bÃ¶lge

| Sinyal | I/O tablosu referansÄ± |
|---|---|
| PD_TIA_OUT | Fotodiyot/Preamp |
| PD_REF (opsiyonel) | Fotodiyot/Opsiyonel |
| GNDA | Besleme â€” analog referans |
| Preamp konnektÃ¶rÃ¼ | TIA_REF_OUT, TIA_MEAS_OUT, GNDA, +3V3_A, SHIELD (PREAMP_KABLO_KONNEKTOR_PINOUT_v2_7.md) |

ADC giriÅŸ filtreleri (C5/C6 sÄ±nÄ±fÄ±) bu bÃ¶lgede, preamp Ã§Ä±kÄ±ÅŸÄ±nÄ±
ADC'ye aktarmadan Ã¶nce filtreler. Guard ring ve ayrÄ± GNDA pour.

### BÃ¶lge 2 â€” UV sÃ¼rÃ¼cÃ¼ bÃ¶lgesi

| Sinyal | I/O tablosu referansÄ± |
|---|---|
| UV_EN | UV â€” dijital Ã§Ä±kÄ±ÅŸ |
| UV_PWM / UV_SET | UV â€” PWM/analog |
| UV_FAULT | UV â€” dijital giriÅŸ (opsiyonel) |

LED veya lamba sÃ¼rÃ¼cÃ¼sÃ¼ â€” final seÃ§im BOM'daki "UV-C kaynak"
kalemine baÄŸlÄ±. Analog Ã¶lÃ§Ã¼m bÃ¶lgesinden (BÃ¶lge 1) fiziksel olarak
ayrÄ±k; PWM anahtarlama gÃ¼rÃ¼ltÃ¼sÃ¼ TIA'ya sÄ±zmamalÄ±.

### BÃ¶lge 3 â€” MCU/ADC/dijital iÅŸlem bÃ¶lgesi

| Sinyal | I/O tablosu referansÄ± |
|---|---|
| ADC giriÅŸleri | PD_TIA_OUT (BÃ¶lge 1'den), TEMP_IN, PRESSURE_IN, FLOW_ANALOG |
| FLOW_OK | SensÃ¶r â€” dijital giriÅŸ |
| SWDIO/SWCLK | Programlama |
| OLED, butonlar | v2.4 HMI_Task'tan devam |

STM32G431CBU6 (mevcut MCU seÃ§imi) â€” firmware v2.7 (Gate B1)
`AdcPkt_t.pressure_kpa` ve `flow_ml_min` alanlarÄ±nÄ± bu bÃ¶lgedeki
ADC/dijital giriÅŸlerden besler.

### BÃ¶lge 4 â€” HaberleÅŸme transceiver bÃ¶lgesi

| Sinyal | I/O tablosu referansÄ± | Durum |
|---|---|---|
| UART_TX_RX | HaberleÅŸme â€” temel | Her zaman mevcut |
| RS485_A_B | HaberleÅŸme â€” diferansiyel | Opsiyonel footprint |
| CAN_H_L | HaberleÅŸme â€” diferansiyel | Opsiyonel footprint |

i-mode ana kart entegrasyon kararÄ±na gÃ¶re nihai transceiver
seÃ§ilecek; kullanÄ±lmayan footprint BOM'dan dÃ¼ÅŸÃ¼rÃ¼lÃ¼r.

### BÃ¶lge 5 â€” Valf/power driver bÃ¶lgesi

| Sinyal | I/O tablosu referansÄ± |
|---|---|
| V_SAMPLE | Valf â€” numune hattÄ± |
| V_ZERO | Valf â€” O2 flush/zero (auto-zero iÃ§in kritik) |
| V_PURGE | Valf â€” bypass/tahliye |
| +12V_IN | Besleme â€” valf/UV akÄ±mÄ± dikkate alÄ±narak |
| DESTRUCTOR_OK | GÃ¼venlik â€” dijital giriÅŸ |

Her valf sÃ¼rÃ¼cÃ¼sÃ¼: MOSFET (low-side veya uygun high-side) +
flyback diyot/TVS. DESTRUCTOR_OK hatasÄ± â†’ firmware'de ozon Ã¼retimi
kilidi (UV_EN devre dÄ±ÅŸÄ± + V_SAMPLE kapalÄ±).

### BÃ¶lge 6 â€” KonnektÃ¶r/harness bÃ¶lgesi

| KonnektÃ¶r | Ä°Ã§erik |
|---|---|
| Preamp kablo konnektÃ¶rÃ¼ | TIA_REF_OUT, TIA_MEAS_OUT, GNDA, +3V3_A, SHIELD (5 pin) |
| Valf kablo demeti | V_SAMPLE, V_ZERO, V_PURGE + valf besleme |
| i-mode ana kart konnektÃ¶rÃ¼ | +12V_IN, GND, +3V3, haberleÅŸme (BÃ¶lge 4) |
| SensÃ¶r konnektÃ¶rleri | PRESSURE_IN, TEMP_IN, FLOW_OK/FLOW_ANALOG |

## BÃ¶lgelendirme KuralÄ±

BÃ¶lge 1 (analog/TIA), ÅŸu bÃ¶lgelerden fiziksel olarak ayrÄ±k tutulur:
- BÃ¶lge 2 (UV sÃ¼rÃ¼cÃ¼ â€” PWM anahtarlama gÃ¼rÃ¼ltÃ¼sÃ¼)
- BÃ¶lge 5 (valf/gÃ¼Ã§ â€” anahtarlama gÃ¼rÃ¼ltÃ¼sÃ¼, yÃ¼ksek akÄ±m)
- BÃ¶lge 4 (dijital haberleÅŸme â€” hÄ±zlÄ± kenar geÃ§iÅŸleri)

GNDA (BÃ¶lge 1) ve GND (BÃ¶lge 2-6) ayrÄ±mÄ±, v2.4'teki star-grounding
prensibiyle korunur; preamp kablosu Ã¼zerinden gelen GNDA, ana PCB'de
tek noktada GND'ye baÄŸlanÄ±r (PREAMP_KABLO_KONNEKTOR_PINOUT_v2_7.md).

## Sinyal AkÄ±ÅŸ Ã–zeti

```
Preamp kart â”€â”€(BÃ¶lge 6)â”€â”€â†’ BÃ¶lge 1 (TIA filtre) â”€â”€â†’ BÃ¶lge 3 (ADC/MCU)
                                                          â”‚
BÃ¶lge 2 (UV sÃ¼rÃ¼cÃ¼) â†â”€â”€â”€â”€â”€â”€â”€ UV_EN/PWM â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”¤
                                                          â”‚
SensÃ¶rler (P/T/Flow) â”€â”€(BÃ¶lge 6)â”€â”€â†’ BÃ¶lge 3 â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”¤
                                                          â”‚
BÃ¶lge 5 (valf sÃ¼rÃ¼cÃ¼) â†â”€â”€â”€ V_SAMPLE/ZERO/PURGE â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”¤
                                                          â”‚
BÃ¶lge 4 (haberleÅŸme) â†â”€â”€â”€â”€ UART/RS485/CAN â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”˜
                                                          â”‚
i-mode ana kart â†â”€â”€(BÃ¶lge 6)â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”˜
```

## Durum

REV-B-005 iÃ§in yerleÅŸim planÄ± TANIMLANDI. Sonraki adÄ±m: net parÃ§a
seÃ§imi (BOM "SEÃ‡Ä°LECEK" kalemleri) ve KiCad ÅŸematik giriÅŸi.


