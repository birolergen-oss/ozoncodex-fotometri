# Fotometri Teslim Paketi v1.5 — Donanım Geliştirme

**Tarih:** 2026-05-17  
**Önceki:** v1.4 (donanım genişletilmiş)

## v1.5'te ne değişti?

### Şematik güncellemeleri (yeni bileşenler)
| Bileşen | Adet | Açıklama |
|---------|------|----------|
| U6/U7 PRTR5V0U2X | 2 | UART + IO ESD koruma (jeneratör transient ortamı) |
| R_TX/RX/MOD/CAL 33Ω | 4 | Seri ESD/EMC dirençleri |
| JP1/JP2 TIA bias jumper | 2 | GNDA veya VBIAS_A seçimi — HW-01 EVT kararı |
| R_BIAS_HI/LO, C_BIAS | 3 | VBIAS_A ≈150mV üretici devresi |
| Rf/Cf paralel opsiyonlar | 6 DNP | 1M/10M/100M Rf + 10/22/47pF Cf bench seçimi |
| C_CHASSIS, R_CHASSIS | 2 | Şase-GND seçenekli bağlantı |

### BOM
- U2 MPN netleştirildi: OPA2188**AIDR** (SOIC-8 dual) — önceki AIDBVR hatalıydı
- Tüm yeni bileşenler Mouser PN ile eklendi
- EVT monte toplam ~$131.50

### Test
- `evt_bringup_test.py`: 7 adım UART üzerinden otomatik EVT testi

## Kalan zorunlu işler
1. KiCad'da v1.5 şemasını ana şemaya merge → ERC
2. PCB layout güncelle → DRC → Gerber
3. EVT kartı yap → `evt_bringup_test.py` çalıştır
4. Bias seçimi (JP) ve Rf değeri bench testinde netleştir
5. HV açıkken EMI/ADC gürültü testi


## v1.5a kontrol notu
Bu kopyada U2 MPN aktif dosyalarda OPA2188AIDR olarak düzeltildi, EVT script pyserial importu ve span limit hesabı düzeltildi, MANIFEST yeniden üretildi.


## v1.6 Uretime Hazirlik Eki

Bu pakete v1.6 kapsaminda uretime gecis icin ek kontrol dosyalari eklenmistir:

- `00_Dokumantasyon/v1_6_Uretime_Hazirlik/`
- `01_PCB/10_Uretime_Hazirlik_v1_6/`
- `02_Firmware/06_Uretime_Hazirlik_v1_6/`
- `03_Mekanik_Optik/04_Uretime_Hazirlik_v1_6/`
- `05_Test_Kalibrasyon/05_Uretim_Test_Fiksturu_v1_6/`
- `06_Uretim_QA/01_Release_Gate_v1_6/`

Durum: v1.6, seri uretim icin gerekli dosyalari tanimlayan ve kapatma kriterlerini belirleyen uretime hazirlik paketidir. Gerber, drill, pick-place, STEP/DXF ve tam STM32CubeIDE build ciktilari henuz gercek uretim cikti dosyasi olarak eklenmemistir; ilgili checklistler bu amacla eklenmistir.
