# Fotometri Teslim Paketi v2.1 - i-mode Uretime Baslama

Tarih: 2026-05-17
Kaynak: v2.0 cihaz ici autocal paketi.

## Durum

Bu paket, i-mode icine entegre edilecek fotometri modulunun EVT/prototip uretimine baslamak icin gerekli karar dosyalarini ekler.

## Uretime baslama karari

- EVT/prototip uretim baslangici: KOSULLU OK
- Seri uretim: BLOKE
- Fab release: KOSULLU, yalnizca gercek KiCad routing + DRC/ERC + yeni Gerber ciktilari eklendikten sonra OK

## v2.1'de eklenen dosyalar

- `00_Dokumantasyon/v2_1_Uretime_Baslama/V2_1_URETIME_BASLAMA_RAPORU.md`
- `00_Dokumantasyon/v2_1_Uretime_Baslama/URETIME_BASLAMA_KARAR_FORMU_v2_1.md`
- `01_PCB/16_EVT_Fab_Baslangic_v2_1/EVT_PCB_FAB_HANDOFF_v2_1.md`
- `01_PCB/16_EVT_Fab_Baslangic_v2_1/EVT_BOM_PURCHASE_FREEZE_v2_1.csv`
- `02_Firmware/11_iMode_Integration_v2_1/IMODE_FOTOMETRI_INTERFACE_CONTRACT_v2_1.md`
- `02_Firmware/11_iMode_Integration_v2_1/IMODE_FOTOMETRI_REGISTER_MAP_v2_1.csv`
- `03_Mekanik_Optik/09_iMode_Montaj_v2_1/IMODE_MEKANIK_PNOMATIK_HANDOFF_v2_1.md`
- `04_Ozon_Jeneratoru_Entegrasyon/03_iMode_AutoZero_v2_1/IMODE_AUTOZERO_SEQUENCE_v2_1.md`
- `05_Test_Kalibrasyon/09_EVT_Uretim_Baslangic_v2_1/EVT_ACCEPTANCE_TEST_MATRIX_v2_1.csv`
- `06_Uretim_QA/05_EVT_Start_Gate_v2_1/EVT_START_GATE_MATRIX_v2_1.csv`
- `06_Uretim_QA/05_EVT_Start_Gate_v2_1/evt_start_gate_validator_v2_1.py`

## Hala fiziksel olarak kapanacaklar

1. KiCad uzerinde gercek routing, copper zone, via ve DRC/ERC temiz raporu.
2. i-mode ana kartindan kesin konnektor pinleri, besleme limiti ve haberlesme secimi.
3. Cihaz ici mekanik montaj olculeri, hortum guzergahi ve egzoz/destroyer baglantisi.
4. EVT kart uzerinde ADC noise, zero purge, flow, fault-safe ve referans cihazla span dogrulamasi.

