# Donanimci Teslim Manifesti - Cihaz Ici Fotometri Uzun Optik Hucre Rev-B v2.7

## Paket amaci

Bu paket, cihaz ici fotometri modulunu PCB ustu mini hucre yerine BMT/Ozonosan tarzina yakin ayrik uzun optik hucre mimarisiyle ilerletmek icin hazirlanmistir.

## Icerik

- `ONCE_BUNU_OKU_cihaz_ici_fotometri_uzun_optik_hucre_v2_7.md`
  - Ana karar, eski kompakt PCB'nin statusu ve uretim uyarisi.
- `00_Karar_Notu/`
  - Rev-B karar notu, donanimci is emri ve uretim paketi kontrol raporu.
- `01_Mekanik_Optik/`
  - Uzun optik hucre mekanik/optik spesifikasyonu.
- `02_PCB_Elektronik/`
  - Yeni PCB mimarisine etkiler ve onceki PCB tasarimci is emri.
- `03_Firmware_Kalibrasyon/`
  - Firmware/kalibrasyon icin ayrilmis calisma klasoru.
- `04_Test_Uretim/`
  - Uzun optik hucre test plani.
- `05_Referans_Gorseller/`
  - BMT/Ozonosan tipi uzun optik hucre referans gorseli.

## Ana teknik yon

- Uzun optik hucre, elektronik karttan mekanik ve elektriksel olarak ayrilir.
- UV kaynak ve fotodetektor optik hucre uclarinda konumlanir.
- Fotodiyot sinyali dusuk seviyeli oldugu icin TIA/preamp optik hucreye yakin tutulur.
- Ana PCB; UV surucu, ADC, MCU, i-mode arayuzu, sensor girisleri ve guvenlik interlocklarini tasir.

## Rev-B tasarim kapanmadan once gerekli kontroller

- 0.4/0.6/0.8 mm aktif yol dogrulama testi; 1 mm doyum riski kontrolu
- Sifir/span tekrarlanabilirlik testi
- Sicaklik ve basinc kompanzasyon dogrulamasi
- Debi etkisi testi
- Pencere kirlenmesi ve servis senaryosu
- UV/gaz guvenligi ve destructor/tahliye kontrolu
- Yeni PCB ERC/DRC temizligi
- Final Gerber, drill, BOM, pick-place ve montaj cizimleri

## Sonuc

Bu paket, donanimci incelemesi ve yeni Rev-B PCB/mekanik tasarim baslangici icin guncel ana teslimdir.




