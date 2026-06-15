# Cihaz Ici Otomatik Kalibrasyon Test Plani v2.0

## Terminoloji
- Auto zero: Cihaz icinde ozonsuz gazla I0 ve offset kontrolu. Otomatik yapilabilir.
- Auto span: Bilinen ozon konsantrasyonu olmadan gercek span otomatik yapilamaz. Servis modunda referans cihaz/gaz gerekir.
- Self-check: UV kaynak seviyesi, fotodiyot doyum, akis ve drift kontrolu.

## Testler

| Test | Kosul | Kabul kriteri |
|---|---|---|
| Acilis zero | V2 zero acik, V1 kapali | Absorbans mutlak degeri <= zero_abs_max |
| Purge etkinligi | Ozon olcumden sonra zero purge | Absorbans zero limitine geri doner |
| Flow check | V1/V2 mod degisimleri | Flow min-max araliginda |
| Periodic zero | Tedavi arasi veya planli duraklama | Drift limiti asilmamis |
| Fault safe | Flow kes, UV zayif, ADC hata | O3_ENABLE_SAFE kapanir |
| Service span | Referans cihaz/gaz ile | Hata <= belirlenen tolerans |

## Tedavi dongusu oneri
1. Cihaz acilir, warmup.
2. Auto zero ve I0 capture.
3. Tedavi baslamadan once READY.
4. Tedavi sirasinda olcum.
5. Periyodik zero icin ana cihaz tedavi akisini guvenli duraklatabiliyorsa zero kontrol.
6. Tedavi bitiminde post purge.
