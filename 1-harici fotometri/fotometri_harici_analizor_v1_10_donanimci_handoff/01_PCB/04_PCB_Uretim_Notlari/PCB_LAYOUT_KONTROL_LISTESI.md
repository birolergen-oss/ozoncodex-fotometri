# PCB Layout Kontrol Listesi

## TIA ve fotodiyot bölgesi

- Fotodiyot ile opamp eksi girişi arasındaki iz 5 mm altında tutulacak.
- Opamp eksi girişi etrafında guard ring uygulanacak.
- Rf ve Cf opamp pinlerine en yakın konumlandırılacak.
- TIA giriş düğümü altında dijital sinyal veya güç hattı geçmeyecek.
- Yüksek değer direnç bölgesi conformal coating için açık bırakılacak.

## Besleme ve toprak

- Analog 3.3 V ve dijital 3.3 V ayrı regülatörden beslenecek.
- AGND ve DGND tek noktada birleşecek.
- Her IC besleme pininde 100 nF bypass kondansatörü olacak.
- Analog LDO çıkışında üretici datasheet'ine uygun kapasitör seçilecek.

## EMC ve ozon jeneratörü entegrasyonu

- HV/koroza sürücü kablolarından analog bölüm en az 30 mm uzakta tutulacak.
- UART, MOD_EN, ALARM_N hatlarında seri direnç ve ESD koruması değerlendirilecek.
- Fotometri modülü metal gövdeye tek noktadan şase bağlantısı ile bağlanacak.

## Üretime çıkış için gerekli dosyalar

- KiCad/Altium kaynak projesi
- PDF şematik
- Gerber X2
- NC drill
- Pick and place
- MPN'li BOM
- Assembly drawing
- Test pad haritası
