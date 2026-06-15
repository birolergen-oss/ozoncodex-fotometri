# STM32CubeIDE Proje Kurulum Kılavuzu
## Fotometri Modülü — STM32G431CBU6

---

## 1. Yeni Proje Oluşturma

```
File → New → STM32 Project
MCU/MPU: STM32G431CBU6   (UFQFPN-48)
Proje adı: Fotometri_Module
Toolchain: STM32CubeIDE
```

---

## 2. CubeMX Pin ve Çevre Birimi Yapılandırması

### 2.1 RCC (Saat)
```
HSE: Crystal/Ceramic Resonator  (X1: 8 MHz)
PLL: M=2, N=85, R=2  →  fCPU = 170 MHz
APB1: 170 MHz  |  APB2: 170 MHz
```

### 2.2 ADC1 — 4 Kanal, DMA, Timer Tetikli
```
Mode: Independent mode
Resolution: 12 Bits
Data Alignment: Right alignment
Scan Conversion Mode: Enabled
Continuous Conversion Mode: DISABLED  (Timer tetikli)
Discontinuous Conversion Mode: Disabled
DMA Continuous Requests: Enabled
EOC Selection: End of sequence conversion

Sıralama (Rank):
  Rank 1: Channel 1 (PA0) — ADC_REF     — Sampling: 47.5 Cycles
  Rank 2: Channel 2 (PA1) — ADC_MEAS    — Sampling: 47.5 Cycles
  Rank 3: Channel 3 (PA2) — ADC_TEMP    — Sampling: 47.5 Cycles (opsiyonel)

External Trigger: Timer 2 Trigger Out event
External Trigger Edge: Rising Edge

DMA Settings:
  DMA2 Channel 3
  Direction: Peripheral to Memory
  Mode: Circular
  Data Width: Half Word → Half Word
  Memory Increment: Enabled
  Peripheral Increment: Disabled
```

### 2.3 TIM2 — ADC Tetikleme (10 Hz)
```
Prescaler: 16999        (170 MHz / 17000 = 10 kHz)
Counter Period: 999     (10 kHz / 1000 = 10 Hz = 100 ms)
Counter Mode: Up
Auto-Reload Preload: Enable

TRGO:
  Master/Slave Mode: Master Mode
  Trigger Event Selection: Update Event

ÖNEMLI: TIM2 kanalları devre dışı — sadece TRGO kullanılıyor
```

### 2.4 USART1 — Ana Log / Komut
```
Mode: Asynchronous
Baud Rate: 115200
Word Length: 8 Bits
Parity: None
Stop Bits: 1
Hardware Flow Control: None
TX Pin: PA9
RX Pin: PA10

DMA Settings (TX):
  DMA1 Channel 4
  Direction: Memory to Peripheral
  Mode: Normal
  Priority: Low
```

### 2.5 CRC — Kalibrasyon Bütünlük Kontrolü
```
Peripheral: CRC
Default Polynomial: Enabled
Default Init Value: Enabled
Input Data Inversion: None
Output Data Inversion: None
Input Data Format: Words
```

### 2.6 GPIO Pinleri
```
PA0:  ADC1_IN1   — ADC_REF input (analog)
PA1:  ADC1_IN2   — ADC_MEAS input (analog)
PA2:  ADC1_IN3   — ADC_TEMP input (analog, opsiyonel)
PA9:  USART1_TX  — Log / komut TX
PA10: USART1_RX  — Komut RX
PA13: SWDIO      — Debug
PA14: SWCLK      — Debug

PB0:  GPIO_Output — ALARM_N (aktif düşük)
  User Label: ALARM_N
  GPIO Output Level: High (reset durumu = alarm yok)
  GPIO mode: Output Push Pull
  Pull: No pull-up/pull-down
  Speed: Low

PB1:  GPIO_Output — STATUS_LED
  User Label: STATUS_LED
  GPIO Output Level: Low

PB2:  GPIO_Input  — MOD_ENABLE
  User Label: MOD_ENABLE
  Pull: Pull-up

PF0:  RCC_OSC_IN   — Kristal
PF1:  RCC_OSC_OUT  — Kristal
```

### 2.7 FreeRTOS
```
Interface: CMSIS-V2
Memory Management: Dynamic
Heap Size: 4096 bytes (4 KB)

Task Priorities (FreeRTOS değil CubeMX öncelik ölçeği):
  Kullanılmıyor — görevler fotometri_init() içinde oluşturuluyor
```

---

## 3. Proje Ayarları

### 3.1 Project Manager → Advanced Settings
```
Register Callback: HAL_ADC_CONV_CPLT_CB  → ENABLE
  (HAL_ADC_ConvCpltCallback ISR'si kullanılabilir hale gelir)
```

### 3.2 Linker Script (.ld)
Son Flash sayfasını kalibrasyon için ayır:
```ld
/* STM32G431CB: 128KB Flash = 0x08000000 - 0x0801FFFF */
/* Son 2KB sayfa kalibrasyon için ayrıldı             */
MEMORY
{
  RAM    (xrw) : ORIGIN = 0x20000000, LENGTH = 32K
  FLASH  (rx)  : ORIGIN = 0x08000000, LENGTH = 126K
  CALIB  (r)   : ORIGIN = 0x0801F800, LENGTH = 2K
}
```

---

## 4. Kaynak Dosyaları Ekleme

CubeMX proje üretildikten sonra:

```
Core/Src/ klasörüne ekle:
  fotometri.c
  freertos_tasks.c

Core/Inc/ klasörüne ekle:
  fotometri.h
```

### 4.1 main.c Değişiklikleri

`MX_FREERTOS_Init()` fonksiyonuna (CubeMX üretir) ekle:

```c
/* USER CODE BEGIN RTOS_THREADS */
fotometri_init();   // Bu satırı ekle
/* USER CODE END RTOS_THREADS */
```

### 4.2 freertos.c Değişiklikleri

```c
/* USER CODE BEGIN Includes */
#include "fotometri.h"
/* USER CODE END Includes */
```

---

## 5. Derleme ve Flash

```bash
# STM32CubeIDE Build
Project → Build Project  (Ctrl+B)
# Hata olmamalı

# Flash
Run → Debug (F11)
# veya
Run → Run (Ctrl+F11)
```

---

## 6. İlk Açılış Testi

### 6.1 UART Bağlantısı
```
Port: STM32 UART TX → USB-TTL dönüştürücü → PC
Baud: 115200, 8N1, akış kontrolü yok
Terminal: Tera Term, PuTTY veya Arduino Serial Monitor
```

### 6.2 Beklenen Çıktı (İlk 30 dakika — ısınma)
```
tick_ms,adc_ref,adc_meas,v0_mV,v_mV,absorbans,ppm,mg_m3,temp_C,k_lamp,span_f,status
100,3821,3821,3082.3,3082.3,0.0000,0.000,0.000,22.4,1.000,1.000,ISINMA
200,3820,3820,3081.5,3081.5,0.0000,0.000,0.000,22.4,1.000,1.000,ISINMA
...
```

### 6.3 Normal Ölçüm (30 dakika sonra, temiz hava)
```
1800100,3821,3800,3082.3,3065.4,0.0024,0.058,0.115,22.4,1.000,1.000,LOW_SIG
```
A = 0.0024 < 0.005 → LOW_SIGNAL bekleniyor (temiz hava, ozon yok)

### 6.4 Zero Kalibrasyonu (ilk açılışta zorunlu)
UART'a gönder:
```
$ZERO_START*
```

---

## 7. Bench Test Prosedürü

### Test 1 — TIA DC Offset
```
UV lamba KAPALI, dedektör karanlıkta
Beklenen: V_out < 5 mV
UART'ta: v0_mV < 5 ve v_mV < 5
KABUL KRİTERİ: < 5 mV
```

### Test 2 — Isınma Sonrası Zero
```
UV AÇIK, hücreye temiz hava
30 dakika bekle
UART'ta: absorbans < 0.005
```

### Test 3 — Rf Seçimi (KRİTİK)
```
UV AÇIK, hücreye temiz hava
UART'ta adc_ref değerini gözlemle:
  adc_ref > 3800 (>%93 skala) → Rf çok büyük → 10MΩ → 1MΩ yap
  adc_ref < 500  (<%12 skala) → Rf çok küçük → 10MΩ → 100MΩ yap
  1000 < adc_ref < 3500 → Rf uygun ✓
```

### Test 4 — 1 ppm Referans Gaz
```
1 ppm O3 sertifikalı karışım → hücreye ver
3 dakika bekle (hücre yıkama)
60 saniye ortalama UART'tan al
Kabul: 0.90 < ppm < 1.10
```

### Test 5 — 8 Saat Süreklililik
```
Sabit gaz konsantrasyonu (1 ppm)
8 saat boyunca ppm logla
Isınma sonrası drift < %3
```

---

## 8. Jeneratör Ana Kart Entegrasyonu

### 8.1 J1 Kablo Demeti
```
Pin 1: +12V_IN  ← Jeneratör güç kartı
Pin 2: GND_PWR  ← Güç toprağı
Pin 3: UART_TX  → Ana kart RX (5V toleranslı giriş veya level shifter)
Pin 4: UART_RX  ← Ana kart TX
Pin 5: ALARM_N  → Ana kart dijital giriş (pull-up, aktif düşük)
Pin 6: MOD_EN   ← Ana kart GPIO (HIGH = aktif)
```

### 8.2 Ana Kart Yazılım Değişiklikleri
```c
/* Ana kartın periyodik döngüsüne eklenecek (her 200 ms) */

// Fotometri verisini oku
uart_send("$READ*\r\n");
char* resp = uart_recv_timeout(200);  // ms

// Cevabı parse et: $DATA,ppm,mg_m3,absorbans,temp,status*
float ppm = parse_float(resp, 1);
int status = parse_int(resp, 5);

// Alarm kontrolü
if (status == PHOTO_FAULT || ppm > PPM_LIMIT) {
    ozon_stop();      // Ozon üretimini kes
    alarm_trigger();  // Kullanıcı uyarısı
}

// HMI güncelle
lcd_set_ppm(ppm);
```

### 8.3 Kablo Yönlendirme Kuralları
```
⚠ HV trafo ve ozon sürücü hatlarından ≥30 mm uzak
⚠ Ekranlı kablo kullan (RG-58 veya 4-damarlı ekranlı)
⚠ Kablo ekranını tek noktadan (jeneratör şasisine) toprakla
⚠ UART hatlarına seri 100Ω direnç (ESD koruması)
```

---

## 9. Versiyon Geçmişi

| Versiyon | Tarih      | Değişiklik              |
|----------|------------|-------------------------|
| v1.0     | 2026-05-11 | İlk EVT sürümü          |
| v1.1     | TBD        | Rf/Cf bench test sonucu |
| v2.0     | TBD        | DVT — jeneratör içi test|
