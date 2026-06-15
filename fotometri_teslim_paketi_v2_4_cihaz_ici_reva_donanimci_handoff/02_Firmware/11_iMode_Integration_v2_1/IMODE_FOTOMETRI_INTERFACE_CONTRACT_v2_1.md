# i-mode Fotometri Interface Contract v2.1

## Amac

Fotometri modulunun i-mode ana kartina hangi sinyallerle baglanacagini ve firmware tarafinda hangi davranisin beklendigini sabitlemek.

## Varsayilan fiziksel arayuz

| Pin | Sinyal | Yon | Seviye | Zorunlu | Aciklama |
|---:|---|---|---|---|---|
| 1 | +12V_IN | Ana kart -> modul | 10.8-13.2 V | Evet | Modul ve valf besleme kaynagi |
| 2 | GND_PWR | - | 0 V | Evet | Guc donusu |
| 3 | 3V3_LOGIC_REF | Ana kart -> modul | 3.3 V | Evet | Lojik seviye referansi |
| 4 | UART_TX_MOD | Modul -> ana kart | 3.3 V TTL | Evet | Telemetri |
| 5 | UART_RX_MOD | Ana kart -> modul | 3.3 V TTL | Evet | Komut |
| 6 | FAULT_N | Modul -> ana kart | open-drain/3.3 V | Evet | Aktif dusuk hata |
| 7 | READY | Modul -> ana kart | 3.3 V | Evet | Olcume hazir |
| 8 | TREATMENT_ACTIVE | Ana kart -> modul | 3.3 V | Evet | Tedavi dongusu aktif |
| 9 | ZERO_REQ | Ana kart -> modul | 3.3 V | Evet | Ana kart zero ister |
| 10 | O3_ENABLE_SAFE | Modul -> ana kart | 3.3 V | Evet | Ozon uretimine izin |
| 11 | CHASSIS | Sase | - | Evet | Ekran/sase baglantisi |
| 12 | SERVICE_SPAN_REQ | Ana kart -> modul | 3.3 V | Opsiyonel | Servis span modu |

## Haberlesme

Varsayilan protokol UART 115200 8N1 ASCII/CSV veya mevcut i-mode seri protokolune uyarlanmis komut setidir. RS485 veya CAN secilirse pin 4/5 farkli fiziksel katmana cevrilir; register map ayni tutulur.

## Guvenlik davranisi

- `O3_ENABLE_SAFE = 0` iken ana kart ozon uretimini baslatmamalidir.
- `FAULT_N = 0` iken tedavi durdurulmalidir.
- Flow low, ADC fault, zero failed, UV weak, ref/meas saturation ve valve fault durumlari fail-safe shutdown uretir.
- Auto-zero veya periodic-zero sirasinda `O3_ENABLE_SAFE = 0` olmalidir.

## Zamanlama

| Olay | Beklenen sure |
|---|---:|
| Boot self-test | <= 2 s |
| Warmup | EVT'de 60-180 s arasi belirlenecek |
| Zero purge | EVT'de hucre hacmine gore belirlenecek |
| Measurement update | 1 Hz minimum |
| Heartbeat telemetry | 1 Hz |

