# v1.9 Donanima Baslamadan Once Tamamlama Paketi

Bu paket, fiziksel donanima gecmeden once masada tamamlanabilecek butun hazirliklari kapatmak icin olusturuldu. Amac sahte Gerber, sahte STEP veya sahte test sonucu uretmek degil; gercek donanim isine baslandiginda ekiplerin kullanacagi net giris kriterlerini, kabul kriterlerini, kontrol formlarini ve komutlari tamamlamaktir.

## Paket karari
- Dokumantasyon ve pre-hardware hazirlik: TAMAM
- PCB fab release: BLOKE, cunku KiCad routing gercek EDA ortaminda yapilmali
- Donanima baslama izni: KOSULLU, sadece PCB tasarim/routing calismasina baslamak icin
- Kart uretim izni: HAYIR

## Donanima basmadan once kapanan konular
1. PCB routing handoff speki
2. Net sinifi ve DRC/ERC kabul kriterleri
3. BOM satinalma freeze matrisi
4. Firmware bring-up hazirlik dosyalari
5. Mekanik/optik pre-freeze kontrolu
6. Kalibrasyon gaz duzeni hazirligi
7. Jenerator entegrasyon pre-check
8. Risk/EMC/UV-C/ozon guvenlik pre-review
9. Final gate matrix

## Donanim basladiktan sonra fiziksel olarak yapilacaklar
- KiCad routing ve DRC/ERC
- Routing sonrasi Gerber/drill/PnP
- Ilk PCB uretimi
- Kart bring-up ve gercek ADC/UV/ozon testleri
- Mekanik leak test ve optik hizalama
