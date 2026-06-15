# Fotometri PCB Konektör ve Pinout Önerisi

## J1 - Ana Ozon Jeneratörü Bağlantısı, 8 pin

| Pin | Sinyal | Yön | Seviye | Açıklama |
|---:|---|---|---|---|
| 1 | +12V_IN | Giriş | 10.8-13.2 VDC | Fotometri modülü besleme girişi |
| 2 | GND_PWR | - | 0 V | Güç toprağı |
| 3 | UART_TX | Çıkış | 3.3 V TTL | Fotometri modülünden ana karta veri |
| 4 | UART_RX | Giriş | 3.3 V TTL | Ana karttan komut |
| 5 | ALARM_N | Çıkış | Open-drain/aktif düşük | Yüksek ozon, lamba, kalibrasyon alarmı |
| 6 | MOD_EN | Giriş | 3.3 V TTL | Ana kart modülü etkinleştirir |
| 7 | CAL_IN | Giriş | 3.3 V TTL | Servis/kalibrasyon tetik girişi |
| 8 | CHASSIS | - | Şase | EMI ekranlama ve kablo kalkanı |

## ADC kanal eşleme

| Fonksiyon | STM32 pini | ADC kanalı | Not |
|---|---|---|---|
| Referans fotodiyot | PA0 | ADC1_IN1 | I0 kanalı |
| Ölçüm fotodiyot | PA1 | ADC1_IN2 | Gaz hücresi çıkışı |
| Sıcaklık | PA2 | ADC1_IN3 | NTC/analog sıcaklık |
| UV-C doz opsiyonel | PA3 | ADC1_IN4 | Harici UV-C dedektör |

## Üretim notu

UART pinleri doğrudan dış kabloya çıkacaksa ESD koruması eklenmelidir. Ozon jeneratörü içindeki HV trafosu/korona sürücüsü nedeniyle analog ve dijital kablo demetleri fiziksel olarak ayrılmalıdır.
