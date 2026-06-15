# Uretim Test Fiksturu Spek v1.6

## Amac

Her fotometri kartinin montaj sonrasi elektriksel, firmware ve analog olcum acisindan hizli test edilmesi.

## Fikstur donanimi

- Programlama: SWD pogo pin veya kilitli konnektor.
- Guc: ayarlanabilir +12 V giris, akim limitli.
- Haberlesme: UART/USB veya RS485 adaptoru.
- Analog test: fotodiyot yerine hassas akim enjeksiyon girisi opsiyonu.
- Dijital test: alarm/röle cikis okuma girisleri.
- Optik test: UV kaynagi ve referans maskesi opsiyonu.
- Barkod/seri no okuyucu opsiyonu.

## Otomatik test adimlari

1. Board ID / serial number oku veya yaz.
2. +12 V akim tuketimini olc.
3. +3V3_A ve +3V3_D voltajlarini olc.
4. MCU firmware versiyonunu oku.
5. ADC offset karanlik testini calistir.
6. TIA test akimi uygula veya UV test modunda referans sinyal al.
7. UART/RS485 komutlarini test et.
8. Alarm cikislarini test et.
9. Sonucu CSV/JSON olarak kaydet.

## Kabul kriterleri

- +3V3_A: 3.30 V +/- 3%.
- +3V3_D: 3.30 V +/- 5%.
- Dark offset: donanim dosyasindaki limit ile uyumlu.
- ADC noise: EVT limiti ile uyumlu.
- Communication: tum zorunlu komutlar PASS.
- Calibration status: factory default veya kalibre edilmis durum net raporlanir.
