# v1.6 Uretime Hazirlik Ozeti

Bu paket v1.5a temel alinip uretime gecis icin gereken son kontrol ve cikti listelerini ekler. Amac, mevcut EVT/prototip paketini PCB ureticisi, mekanik imalatci, firmware gelistirici ve uretim test ekibine verilecek is paketlerine ayirmaktir.

## v1.6 ile eklenen ana basliklar

1. PCB release paketi tanimi: Gerber, drill, pick-place, fab notes, assembly notes, DRC/ERC kapanis kriterleri.
2. KiCad cikti alma ve kontrol adimlari.
3. Firmware release paketi: STM32CubeIDE proje agaci, build/release kriterleri, surum bilgisi, factory calibration alanlari.
4. Mekanik/optik release paketi: STEP/DXF, teknik resim, toleranslar, malzeme ve yuzey islem kriterleri.
5. Uretim test fiksturu: elektriksel test jig'i, optik/kalibrasyon fiksturu, test script ciktilari.
6. Release gate matrisi: EVT -> PCB pilot -> DVT -> PVT -> seri uretim gecis kriterleri.

## Net durum

- EVT/prototip dokumantasyon seviyesi: uygun.
- PCB uretim ciktilari: henuz uretilmemis; v1.6 bunlarin nasil uretilip kontrol edilecegini tanimlar.
- Seri uretim: Gerber/DRC, mekanik STEP/DXF, tam STM32CubeIDE build ve bench test tamamlanmadan baslatilmamalidir.

## Kritik kapanis sartlari

- KiCad ERC/DRC: 0 kritik hata.
- Gerber review: tum katmanlar, drill ve board outline dogrulanmis.
- BOM vs PCB referans eslesmesi: %100.
- Firmware release build: temiz derleme, test loglari ve versiyon etiketi ile arsivlenmis.
- Kalibrasyon fiksturu: zero/span proseduru ve kayit formati dogrulanmis.
- Ozon jeneratore entegrasyon: HV acikken ADC gurultu/drift testi gecmis.
