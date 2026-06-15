# Pnomatik Akis ve Otomatik Zero Sistemi v2.0

## Hatlar
- SAMPLE BYPASS: Ozon terapi cihazinin ozon cikisindan düşük debili numune alir.
- ZERO AIR: Katalitik ozon destroyer veya aktif karbon/ozon giderici hattan gelen ozonsuz gaz ile hücreyi sıfırlar.
- PURGE/VENT: Hücreyi tedavi sonunda ozonsuz gazla temizler, egzozu katalitik destroyer üzerinden atar.

## Valf matrisi

| Mod | V1 Sample | V2 Zero | V3 Purge/Vent | Ozon uretim izni | Aciklama |
|---|---|---|---|---|---|
| Warmup | Kapali | Kapali | Kapali | Hayir | UV/elektronik isinma |
| Auto Zero | Kapali | Acik | Acik | Hayir | Hucre ozonsuz gazla yikanir |
| Measure | Acik | Kapali | Kapali | Evet | Ozon bypass olculur |
| Periodic Zero | Kapali | Acik | Acik | Gecici durdur | Kisa zero kontrolu |
| Post Purge | Kapali | Acik | Acik | Hayir | Tedavi sonrasi temizleme |
| Fault | Kapali | Kapali veya Acik* | Acik* | Hayir | Fail-safe, tasarima gore zero/purge acik kalabilir |

## Akis degeri
Baslangic icin fotometri bypass debisi 0.1-0.5 L/dk araliginda hedeflenir. Kesin deger optik hucre hacmi, T90 tepki suresi ve terapi cihazinin ana akisina etkisine gore prototipte dogrulanir.

## Ozon destroyer
Fotometri egzozu oda ortamina dogrudan verilmemeli; katalitik destroyer veya cihaz egzoz hattina emniyetli sekilde baglanmalidir.
