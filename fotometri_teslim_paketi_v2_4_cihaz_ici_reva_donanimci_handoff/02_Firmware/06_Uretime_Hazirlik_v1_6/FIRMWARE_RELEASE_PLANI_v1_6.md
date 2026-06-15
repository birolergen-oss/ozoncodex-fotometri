# Firmware Release Plani v1.6

## Hedef

Fotometri firmware paketini laboratuvar testinden cihaza yuklenebilir release haline getirmek.

## Release icerigi

- STM32CubeIDE proje klasoru
- `.ioc` dosyasi
- `Core/Inc`, `Core/Src`, `Drivers`, `Middlewares`
- Linker script
- Build konfigleri: Debug, Release, FactoryTest
- Versiyon dosyasi: `fw_version.h`
- Flash/EEPROM emulasyon modulu
- Watchdog ve hata log modulu
- UART/RS485 komut protokolu
- Kalibrasyon menusu ve servis komutlari
- Unit test ve host test loglari

## Minimum release kriterleri

- [ ] Clean build: 0 error.
- [ ] Compiler warnings reviewed; kritik warning yok.
- [ ] Unit tests pass.
- [ ] ADC DMA callback ve buffer sirasi gercek donanimda dogrulandi.
- [ ] `ppm`, `mg/m3`, absorbans hesaplari referans dataset ile dogrulandi.
- [ ] Zero/span kalibrasyon degerleri flash'a yazilip reboot sonrasi okunuyor.
- [ ] Watchdog aktif ve kilitlenme senaryosunda cihaz toparliyor.
- [ ] UART log formati dokuman ile uyumlu.
- [ ] Alarm cikislari ozon jeneratore guvenli durum bildiriyor.

## Firmware surumlendirme

Onerilen format:

```c
#define FW_PRODUCT      "POP16-FOTO"
#define FW_VERSION_MAJOR 1
#define FW_VERSION_MINOR 6
#define FW_VERSION_PATCH 0
#define FW_BUILD_TYPE   "EVT"
```

## Factory calibration flash alanlari

- magic/version
- serial_number
- adc_ref_zero
- adc_meas_zero
- temp_zero_c
- span_factor
- alpha_cm2_per_molecule
- path_len_cm
- lamp_ref_t0_mV
- calibration_timestamp
- crc32

## Release arsiv adi

`POP16_FOTO_FW_v1_6_0_EVT_YYYYMMDD.zip`
