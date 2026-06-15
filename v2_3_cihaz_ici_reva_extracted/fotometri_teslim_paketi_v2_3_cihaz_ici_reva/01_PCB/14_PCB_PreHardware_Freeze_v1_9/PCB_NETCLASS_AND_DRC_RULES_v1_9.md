# PCB Net Class ve DRC Kurallari v1.9

## Onerilen net class yapisi

| Net class | Ornek netler | Min width | Clearance | Not |
|---|---:|---:|---:|---|
| ANALOG_TIA | PD_IN, TIA_FB | 0.20 mm | 0.25 mm | Kisa, guard ring, leakage hassas |
| ANALOG_ADC | ADC_REF, ADC_MEAS | 0.20 mm | 0.20 mm | RC filtre sonrasi MCU ADC |
| POWER_12V | +12V | 0.50 mm | 0.30 mm | Giris akimina gore genislet |
| POWER_3V3 | 3V3_A, 3V3_D | 0.30 mm | 0.25 mm | LDO cikislari |
| DIGITAL | UART, SWD, GPIO | 0.20 mm | 0.20 mm | Analog bolgeden uzak |
| CHASSIS | CHASSIS, SHIELD | 0.50 mm | 0.50 mm | Tek nokta/RC baglanti |

## DRC kabul kriterleri
- KiCad DRC: 0 error
- Unconnected items: 0
- Clearance violation: 0
- Missing courtyard: onayli ise waiver yazilmali
- Footprint/pin mismatch: 0
- Edge cut kapali kontur: evet

## ERC kabul kriterleri
- Power input/output conflict: 0 veya belgelendirilmis waiver
- Unconnected critical pins: 0
- No-driver power net: 0 veya PWR_FLAG ile cozulmus
