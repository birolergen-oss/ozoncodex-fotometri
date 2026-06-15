/**
 * freertos_tasks.c — FreeRTOS Görev Implementasyonları
 * ADC_Task | Calc_Task | Cal_Task | HMI_Task
 * STM32G431CBU6 | FreeRTOS v10
 * AR-GE Birimi | v1.0 | 2026-05-11
 *
 * CubeMX'te oluşturulan freertos.c içine yapıştırılabilir
 * veya ayrı kaynak dosyası olarak projeye eklenir.
 */

#include "fotometri.h"
#include "main.h"
#include "adc.h"
#include "usart.h"
#include "FreeRTOS.h"
#include "task.h"
#include "queue.h"
#include "timers.h"
#include "string.h"
#include "stdio.h"

/* ═══════════════════════════════════════════════════════════
   FREERTOS KAYNAKLARI
═══════════════════════════════════════════════════════════ */

/* Queue handle'ları */
static QueueHandle_t xAdcQueue;     /* ADC_Task → Calc_Task (5 öğe) */
static QueueHandle_t xResultQueue;  /* Calc_Task → HMI_Task (3 öğe) */

/* DMA tampon — DIKKAT: __attribute__((aligned(4))) zorunlu */
static uint16_t adc_dma_buf[ADC_BUF_SIZE] __attribute__((aligned(4)));

/* Sistem durumu */
static volatile SystemState_t g_state = STATE_BOOT;
static volatile uint32_t      g_warmup_start = 0;

/* Global kalibrasyon verisi */
static PhotoCalib_t g_calib;

/* ═══════════════════════════════════════════════════════════
   ADC GÖREV — DMA Tamamlanma Kesmesi Handler
═══════════════════════════════════════════════════════════ */

/**
 * HAL_ADC_ConvCpltCallback — DMA tamamlandı, ISR içinde çalışır
 * 64 örneği ortalamasını alıp Queue'ya gönderir.
 * CPU engellemez — xQueueSendFromISR kullanır.
 *
 * DMA tampon düzeni (Scan mode, interleaved):
 *   [0]  = REF  örnek 0
 *   [1]  = MEAS örnek 0
 *   [2]  = REF  örnek 1
 *   [3]  = MEAS örnek 1
 *   ...
 *   [126]= REF  örnek 63
 *   [127]= MEAS örnek 63
 */
void HAL_ADC_ConvCpltCallback(ADC_HandleTypeDef *hadc)
{
    if (hadc->Instance != ADC1) return;

    uint32_t sum_ref = 0, sum_meas = 0;
    for (int i = 0; i < ADC_SAMPLE_COUNT; i++) {
        sum_ref  += adc_dma_buf[i * 2 + 0];
        sum_meas += adc_dma_buf[i * 2 + 1];
    }

    AdcSample_t s;
    s.adc_ref  = (uint16_t)(sum_ref  / ADC_SAMPLE_COUNT);
    s.adc_meas = (uint16_t)(sum_meas / ADC_SAMPLE_COUNT);
    s.temp_c   = 22.0f;   /* TODO: NTC okuma fonksiyonu buraya ekle */
    s.tick     = HAL_GetTick();

    BaseType_t woken = pdFALSE;
    xQueueSendFromISR(xAdcQueue, &s, &woken);
    portYIELD_FROM_ISR(woken);
}

/* ═══════════════════════════════════════════════════════════
   GÖREV 1: ADC_Task — Öncelik 4 (En Yüksek)
═══════════════════════════════════════════════════════════ */

/**
 * ADC_Task — DMA'yı başlatır ve Queue dolana kadar bekler.
 * Asıl iş HAL callback içinde yapılır.
 * Bu görev ADC/DMA başlatma ve yeniden-başlatma işlemlerini yönetir.
 */
void ADC_Task(void *arg)
{
    (void)arg;

    /* ADC DMA'yı başlat — TIM2 TRGO tetikler, 10 Hz */
    HAL_ADC_Start_DMA(&hadc1, (uint32_t*)adc_dma_buf, ADC_BUF_SIZE);

    /* Bu görev ADC watchdog: DMA durumu izle */
    while (1) {
        /* DMA hata kontrolü — her 1 saniyede */
        vTaskDelay(pdMS_TO_TICKS(1000));

        if (hadc1.DMA_Handle->ErrorCode != HAL_DMA_ERROR_NONE) {
            /* DMA hata — yeniden başlat */
            HAL_ADC_Stop_DMA(&hadc1);
            vTaskDelay(pdMS_TO_TICKS(10));
            HAL_ADC_Start_DMA(&hadc1, (uint32_t*)adc_dma_buf, ADC_BUF_SIZE);
        }
    }
}

/* ═══════════════════════════════════════════════════════════
   GÖREV 2: Calc_Task — Öncelik 3 (Orta-Yüksek)
═══════════════════════════════════════════════════════════ */

/**
 * Calc_Task — ADC Queue'dan okur, Beer-Lambert hesaplar, sonucu yollar.
 * Isınma süresi boyunca hesap yapmaz.
 */
void Calc_Task(void *arg)
{
    (void)arg;

    AdcSample_t   sample;
    PhotoResult_t result;

    /* Isınma zamanını kaydet */
    g_warmup_start = HAL_GetTick();
    g_state = STATE_WARMUP;

    /* Log başlığını gönder */
    photo_log_header();

    while (1) {
        /* Queue'dan ADC verisi bekle — sonsuz bekleme */
        if (xQueueReceive(xAdcQueue, &sample, portMAX_DELAY) == pdTRUE) {

            /* Isınma kontrolü */
            if (g_state == STATE_WARMUP) {
                uint32_t elapsed = HAL_GetTick() - g_warmup_start;
                if (elapsed < (WARMUP_SECONDS * 1000UL)) {
                    result.status = PHOTO_WARMUP;
                    result.tick   = sample.tick;
                    result.ppm    = 0.0f;
                    xQueueSend(xResultQueue, &result, 0);
                    continue;
                }
                g_state = STATE_MEASURE;
            }

            /* Sadece MEASURE durumunda hesap yap */
            if (g_state == STATE_MEASURE) {
                result = photo_calc(&sample, &g_calib);
                xQueueSend(xResultQueue, &result, 0);
            }
        }
    }
}

/* ═══════════════════════════════════════════════════════════
   GÖREV 3: Cal_Task — Öncelik 2 (Düşük)
═══════════════════════════════════════════════════════════ */

/* Kalibrasyon isteği bayrakları — HMI veya UART komutuyla set edilir */
static volatile bool g_do_zero_cal = false;
static volatile bool g_do_span_cal = false;
static volatile float g_span_ref_ppm = 1.0f;

/**
 * Cal_Task — Kalibrasyon ve lamba yaşlanma güncelleme
 * Periyodik: 100 saatte bir k güncelle
 * Tetikli: zero/span kalibrasyon komutlarında
 */
void Cal_Task(void *arg)
{
    (void)arg;

    uint32_t last_k_update = HAL_GetTick();
    const uint32_t K_UPDATE_INTERVAL = 100UL * 3600UL * 1000UL; /* 100 saat */

    while (1) {
        vTaskDelay(pdMS_TO_TICKS(500));

        /* ── Zero kalibrasyonu ──────────────────────────── */
        if (g_do_zero_cal) {
            g_do_zero_cal = false;
            g_state = STATE_CAL_ZERO;

            /* 100 saniyelik ortalama topla (1000 örnek × 100ms) */
            uint32_t sum_ref = 0, sum_meas = 0;
            uint16_t count = 0;
            AdcSample_t s;

            for (int i = 0; i < 1000; i++) {
                if (xQueueReceive(xAdcQueue, &s, pdMS_TO_TICKS(200)) == pdTRUE) {
                    sum_ref  += s.adc_ref;
                    sum_meas += s.adc_meas;
                    count++;
                }
            }

            if (count > 100) {
                bool ok = photo_cal_zero(&g_calib,
                                         (uint16_t)(sum_ref  / count),
                                         (uint16_t)(sum_meas / count),
                                         22.0f);
                /* TODO: HMI'a sonucu bildir */
                (void)ok;
            }
            g_state = STATE_MEASURE;
        }

        /* ── Span kalibrasyonu ──────────────────────────── */
        if (g_do_span_cal) {
            g_do_span_cal = false;
            g_state = STATE_CAL_SPAN;

            /* 60 saniyelik ortalama (600 örnek) */
            float ppm_sum = 0.0f;
            uint16_t count = 0;
            AdcSample_t s;
            PhotoResult_t r;

            for (int i = 0; i < 600; i++) {
                if (xQueueReceive(xAdcQueue, &s, pdMS_TO_TICKS(200)) == pdTRUE) {
                    r = photo_calc(&s, &g_calib);
                    if (r.status == PHOTO_OK) {
                        ppm_sum += r.ppm;
                        count++;
                    }
                }
            }

            if (count > 100) {
                float avg_ppm = ppm_sum / (float)count;
                bool ok = photo_cal_span(&g_calib, g_span_ref_ppm, avg_ppm);
                (void)ok;
            }
            g_state = STATE_MEASURE;
        }

        /* ── Periyodik k güncelleme ─────────────────────── */
        if ((HAL_GetTick() - last_k_update) >= K_UPDATE_INTERVAL) {
            last_k_update = HAL_GetTick();

            /* Anlık referans gerilimi al */
            AdcSample_t s;
            if (xQueueReceive(xAdcQueue, &s, pdMS_TO_TICKS(200)) == pdTRUE) {
                float v0 = ((float)s.adc_ref / ADC_FULLSCALE) * VREF_MV;
                photo_update_k(&g_calib, v0);
            }
        }
    }
}

/* ═══════════════════════════════════════════════════════════
   GÖREV 4: HMI_Task — Öncelik 1 (En Düşük)
═══════════════════════════════════════════════════════════ */

/**
 * HMI_Task — Ekran güncelleme, UART log, alarm kontrol
 * Her 500ms çalışır. Sonuç Queue'dan okur.
 */
void HMI_Task(void *arg)
{
    (void)arg;

    PhotoResult_t result;
    static PhotoResult_t last_valid;
    memset(&last_valid, 0, sizeof(last_valid));

    /* UART komut tamponu */
    char cmd_buf[64];
    uint8_t cmd_len = 0;

    while (1) {
        /* Result Queue'dan son ölçümü al (beklemeden) */
        if (xQueueReceive(xResultQueue, &result, pdMS_TO_TICKS(500)) == pdTRUE) {
            /* Log */
            photo_log_csv(&result, &g_calib);

            /* Alarm kontrolü */
            bool alarm = false;
            if (result.status == PHOTO_FAULT    ||
                result.status == PHOTO_SATURATED ||
                result.status == PHOTO_LAMP_REPLACE) {
                alarm = true;
            }
            if (result.ppm > g_calib.ppm_alarm_high && result.status == PHOTO_OK) {
                alarm = true;
            }
            photo_alarm_set(alarm);

            /* TODO: LCD/TFT ekran güncelle — kullanılan ekrana göre implement edilecek */
            /* Örnek: LCD_Printf(0, 0, "O3: %.2f ppm", result.ppm); */

            memcpy(&last_valid, &result, sizeof(result));
        }

        /* ── UART Komut İşleyici (polling) ──────────────── */
        /* TODO: UART RX DMA ile interrupt tabanlı komut alma implement edilecek */
        /* Komut formatı: $KOMUT[,parametre]*CHECKSUM\r\n   */
        /*
         * $READ*      → anlık veri gönder
         * $ZERO_START* → zero kalibrasyonu başlat
         * $SPAN_START,1.000* → span kalibrasyonu başlat
         * $STREAM_ON*  → 100ms CSV akışı aç
         * $STREAM_OFF* → akışı kapat
         */
    }
}

/* ═══════════════════════════════════════════════════════════
   BAŞLATMA — MX_FREERTOS_Init() içinden çağrılır
═══════════════════════════════════════════════════════════ */

/**
 * fotometri_init — Tüm FreeRTOS kaynaklarını oluşturur
 * CubeMX'in oluşturduğu MX_FREERTOS_Init() içine eklenir.
 */
void fotometri_init(void)
{
    /* Queue'ları oluştur */
    xAdcQueue    = xQueueCreate(5, sizeof(AdcSample_t));
    xResultQueue = xQueueCreate(3, sizeof(PhotoResult_t));

    configASSERT(xAdcQueue    != NULL);
    configASSERT(xResultQueue != NULL);

    /* Kalibrasyonu Flash'tan yükle, yoksa varsayılanı kullan */
    if (!photo_cal_load(&g_calib)) {
        photo_cal_default(&g_calib);
    }

    /* Görevleri oluştur */
    xTaskCreate(ADC_Task,  "ADC",  512,  NULL, 4, NULL);
    xTaskCreate(Calc_Task, "CALC", 1024, NULL, 3, NULL);
    xTaskCreate(Cal_Task,  "CAL",  512,  NULL, 2, NULL);
    xTaskCreate(HMI_Task,  "HMI",  1024, NULL, 1, NULL);
}
