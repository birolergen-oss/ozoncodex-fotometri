# POP16 Firmware Kod İnceleme Notları

## Birincil kaynak seçimi
Bu v1.2 pakette birincil firmware olarak POP16 içindeki `fotometri.c`, `fotometri.h`, `freertos_tasks.c` seçildi. v1.1 kaynakları arşiv olarak bırakıldı.

## POP16 firmware artıları
- Sistem durum makinesi daha belirgin: BOOT/WARMUP/MEASURE/CAL/MENU/ERROR.
- DAC 0-10V analog çıkış desteği eklenmiş.
- OLED/HMI fonksiyon prototipleri eklenmiş.
- Flash kalibrasyon yapısı CRC ile korunuyor.
- Lamba yaşlanma, span ve alarm eşikleri tek kalibrasyon yapısına alınmış.

## Derleme öncesi kontrol edilmesi gerekenler
- `fotometri.c` içinde `abs()` kullanılıyor; standart C için `<stdlib.h>` eklenmeli.
- `main.h`, `adc.h`, `dac.h`, `usart.h`, `crc.h`, `i2c.h` CubeMX tarafından üretilmeli.
- `ALARM_N_GPIO_Port`, `ALARM_N_Pin`, `hdac1`, `huart`, `hcrc` sembolleri CubeMX pin/config tarafında tanımlı olmalı.
- Flash adresi `0x0801F800` STM32G431CBU6 128 KB varsayımına dayanıyor; seçilen MCU varyantına göre tekrar doğrulanmalı.
- Flash programlama döngüsü `sizeof(PhotoCal_t) / 8` kullanıyor. Yapı boyutu 8 bayt katı değilse son baytlar yazılmayabilir; güvenli hale getirilmeli.
- `photo_cal_default()` içinde CRC, magic/version atanmadan hesaplanıyor gibi görünüyor; load/save akışı gerçek cihazda doğrulanmalı.
- DMA buffer dizilimi CubeMX ADC scan/DMA ayarıyla birebir doğrulanmalı.

## Önerilen kısa düzeltmeler
1. `#include <stdlib.h>` ekle.
2. Flash kayıt boyutunu 8 bayta yuvarlayan yardımcı makro kullan.
3. Kalibrasyon yapısı için `static_assert(sizeof(PhotoCal_t) % 8 == 0)` veya padding ekle.
4. Unit testlerde ADC->ppm hesabı, zero/span kabul aralıkları ve k_lamp eşikleri ayrı ayrı test edilsin.
