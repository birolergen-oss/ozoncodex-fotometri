# Firmware Pre-Hardware Bring-up Plan v1.9

## Masada tamamlananlar
- Hesap algoritmasi host testleri mevcut.
- Firmware artifact klasoru ve versiyon header sablonu mevcut.
- ELF/HEX/BIN dosyalari v1.8 tamamlandi paketinde bulunuyor.

## Kart gelmeden once hazirlanacak test noktasi haritasi
- ADC_REF raw okuma
- ADC_MEAS raw okuma
- TEMP sensor okuma
- UART debug CSV
- Kalibrasyon flash read/write
- Alarm GPIO
- Watchdog reset

## Ilk kart geldiginde uygulanacak sira
1. 3V3_A ve 3V3_D guc testleri.
2. SWD baglanti ve chip ID okuma.
3. Firmware flash.
4. UART boot log kontrolu.
5. ADC dummy input testi.
6. TIA karanlik offset testi.
7. UV acik, ozonsuz absorbans testi.
8. Span gaz ile hesap dogrulamasi.

## Kabul kriteri
- Firmware boot eder.
- UART log basligi dogru gelir.
- ADC raw okumalar saturasyona gitmez.
- Kalibrasyon verisi flash'a yazilip okunur.
- Alarm cikisi test komutu ile degisir.
