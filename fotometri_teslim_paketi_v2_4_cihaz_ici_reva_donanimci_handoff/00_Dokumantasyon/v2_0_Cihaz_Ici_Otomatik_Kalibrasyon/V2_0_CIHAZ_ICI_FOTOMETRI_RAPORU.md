# v2.0 - Ozon Terapi Cihazi Ici Otomatik Kalibrasyonlu Fotometri Modulu

Tarih: 17.05.2026
Kaynak: v1.9 pre-hardware freeze paketi.
Yeni hedef: Harici analizor mimarisinden, ozon terapi cihazi icine gomulu fotometri modulune gecis.

## Mimari karar

v1.9 harici/kutulu analizor mantigina yakindi. v2.0 ile hedef su sekilde degisti:

- Fotometri modulu terapi cihazinin icinde bulunacak.
- Ana cihaz ekrani ve ana kontrol karti kullanilacak; modulu ayri ekranli analizor gibi davranmayacak.
- Ozon cikis hattindan kucuk bypass ile numune alinacak.
- Zero-air / katalitik ozon temizleyici hat uzerinden otomatik sifir kalibrasyonu yapilacak.
- Periyodik purge ve self-check ile lamba/fotodiyot/akış/drift izlenecek.
- Gercek span kalibrasyonu cihaz icinde surekli yapilmayacak; servis modunda referans cihaz veya bilinen gazla yapilacak.

## Yeni sistem bloklari

1. Optik fotometri hucre modulu
2. Fotodiyot + TIA analog karti
3. MCU/ADC ve ana karta haberlesme arayuzu
4. Ozon bypass numune hatti
5. Zero-air / catalytic destroyer hatti
6. Solenoid valfler: V1 sample, V2 zero, V3 purge/vent opsiyonel
7. Akis veya basinç dogrulama sensoru
8. Ana ozon terapi kontrol karti entegrasyonu

## Otomatik calisma dongusu

1. BOOT_SELF_TEST
2. WARMUP
3. AUTO_ZERO_PURGE
4. I0_CAPTURE
5. READY
6. MEASURE_O3
7. PERIODIC_ZERO_CHECK
8. POST_TREATMENT_PURGE
9. SERVICE_SPAN_CAL
10. FAULT_SAFE_SHUTDOWN

## Kritik degisiklikler

- Harici kutu, ekran, kullanici arayuzu ve bagimsiz alarm mimarisi opsiyonel hale getirildi.
- Ana karta tek bir dahili konnektor uzerinden baglanti onerildi.
- Valf suruculeri ve akis/basinc girisleri PCB gereksinimlerine eklendi.
- Firmware otomatik zero/purge/measure state-machine olarak yeniden tanimlandi.
- Kalibrasyon modeli "surekli span" yerine "surekli zero + self-check + referans kanal kompanzasyonu" olarak duzeltildi.

## Hala fiziksel tasarim asamasinda kapanacaklar

- Cihaz icinde gercek montaj noktasi ve hortum guzergahi
- Ozon terapi cihazinin ana kart pinleri
- Valf tipi, debi araligi ve bypass kisici secimi
- Gercek KiCad routing ve DRC/ERC
- Prototip uzerinde zero/purge/measure test loglari
