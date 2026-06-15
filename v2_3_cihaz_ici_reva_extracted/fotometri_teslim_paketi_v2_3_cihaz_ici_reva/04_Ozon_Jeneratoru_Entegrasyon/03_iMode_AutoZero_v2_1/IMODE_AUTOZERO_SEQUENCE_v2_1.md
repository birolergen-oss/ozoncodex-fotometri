# i-mode Auto-Zero ve Olcum Sirasi v2.1

## Normal acilis

1. Ana kart fotometri modulune +12 V verir.
2. Modul `BOOT_SELF_TEST` ve `WARMUP` durumuna girer.
3. `O3_ENABLE_SAFE = 0`, ozon uretimi kapali kalir.
4. V2 zero ve V3 purge acilir, hucre ozonsuz gazla yikanir.
5. I0 capture yapilir.
6. Zero absorbans limiti gecerse fault; gecmezse READY.

## Tedavi oncesi

1. Ana kart `ZERO_REQ` gonderir.
2. Modul sample hattini kapatir.
3. Zero/purge hatti acilir.
4. I0 tekrar yakalanir.
5. READY ve `O3_ENABLE_SAFE = 1` olunca tedavi baslayabilir.

## Tedavi sirasinda

1. Ana kart `TREATMENT_ACTIVE = 1` yapar.
2. Modul V1 sample hattini acar.
3. ppm, absorbance, ref_mv, meas_mv, flow_lpm ve state telemetrisi 1 Hz yayinlanir.
4. Flow low, UV weak, saturation veya ADC fault olursa `O3_ENABLE_SAFE = 0` ve `FAULT_N = 0`.

## Periodic zero

Tedavi akisini bozmayacak noktada ana kart kisa duraklama olusturur veya tedaviler arasi `ZERO_REQ` gonderir. Zero sirasinda ozon uretimi izinli degildir.

## Servis span

Span kalibrasyonu yalnizca servis menusu, referans cihaz veya bilinen ozon gaziyla yapilir. Bu mod normal tedavi sirasinda kullanilmaz.

