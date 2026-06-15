# UART Komut ve Log Protokolü

## Fiziksel katman

- 115200 baud, 8N1
- 3.3 V TTL
- Varsayılan periyot: 100 ms ölçüm logu

## CSV log formatı

```text
timestamp_ms,adc_ref,adc_meas,v0_mV,v_mV,ln_ratio,ppm,mg_m3,temp_C,k_lamp,span_f,status
```

## Komutlar

| Komut | Cevap | Açıklama |
|---|---|---|
| `GET,MEAS` | `MEAS,...` | Son ölçümü döndürür |
| `GET,CAL` | `CAL,...` | Kalibrasyon parametrelerini döndürür |
| `CAL,ZERO` | `OK` / `ERR` | Zero kalibrasyonu başlatır |
| `CAL,SPAN,1.000` | `OK` / `ERR` | 1.000 ppm span kalibrasyonu yapar |
| `SET,ALARM,5.0` | `OK` | ppm alarm eşiği |
| `GET,STAT` | `STAT,...` | Sistem durumu |
| `RESET` | `OK` | Yazılım reset isteği |

## Durum kodları

| Kod | Anlam |
|---|---|
| OK | Ölçüm geçerli |
| LOW_SIGNAL | Absorbans alt limitte |
| SATURATED | Absorbans üst limitte |
| FAULT | ADC/kanal/kalibrasyon hatası |
| LAMP_WARN | Lamba zayıflama uyarısı |
| LAMP_REPLACE | Lamba değişim uyarısı |
