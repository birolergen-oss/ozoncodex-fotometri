/**
 ******************************************************************************
 * freertos_tasks.c
 * FreeRTOS görev implementasyonları — 254 nm Fotometri Modülü
 *
 * Görevler:
 *   ADC_Task  (öncelik 4) — DMA watchdog + örnekleme
 *   Calc_Task (öncelik 3) — Beer-Lambert + DAC + alarm
 *   Cal_Task  (öncelik 2) — Kalibrasyon yönetimi
 *   HMI_Task  (öncelik 1) — OLED + UART log + buton
 *
 * AR-GE Birimi | v1.0 | 2026-05-15
 ******************************************************************************
 * KULLANIM:
 *   1. Bu dosyayı Core/Src/ altına ekle
 *   2. freertos_tasks.h'ı Core/Inc/ altına ekle
 *   3. CubeMX'in freertos.c içindeki MX_FREERTOS_Init()'e ekle:
 *      fotometri_init();
 ******************************************************************************
 */
#include "fotometri.h"
#include "main.h"
#include "adc.h"
#include "dac.h"
#include "usart.h"
#include "i2c.h"
#include "FreeRTOS.h"
#include "task.h"
#include "queue.h"
#include <string.h>
#include <stdio.h>

/* ════════════════════════════════════════════════════════
   FREERTOS PAYLAŞILAN KAYNAKLAR
════════════════════════════════════════════════════════ */
static QueueHandle_t xAdcQ;     /* ADC_Task → Calc_Task   (cap: 5) */
static QueueHandle_t xResQ;     /* Calc_Task → HMI_Task   (cap: 3) */

/* DMA tamponu: [0]=REF₀ [1]=MEAS₀ [2]=REF₁ [3]=MEAS₁ ... */
static uint16_t adc_buf[ADC_BUF_LEN] __attribute__((aligned(4)));

/* Sistem durumu ve kalibrasyon */
static volatile SysState_t g_state  = ST_BOOT;
static volatile uint32_t   g_warmup_start;
static          PhotoCal_t g_cal;

/* Kalibrasyon komut bayrakları (Cal_Task tarafından okunur) */
static volatile bool        g_do_zero   = false;
static volatile bool        g_do_span   = false;
static volatile float       g_span_ref  = 1.0f; /* ppm — kullanıcı girer */
static volatile bool        g_do_menu   = false;

/* K güncelleme zamanı */
static volatile uint32_t    g_last_k_ms = 0;

/* ════════════════════════════════════════════════════════
   DMA CALLBACK — HAL çağırır, ISR içinde çalışır
════════════════════════════════════════════════════════ */

/**
 * ADC DMA tamamlandı. 64 örneği ortalamasını al, Queue'ya gönder.
 * Tampon düzeni: interleaved scan (REF, MEAS, REF, MEAS, ...)
 */
void HAL_ADC_ConvCpltCallback(ADC_HandleTypeDef *hadc)
{
    if (hadc->Instance != ADC1) return;

    uint32_t s_ref = 0, s_meas = 0;
    for (int i = 0; i < ADC_SAMPLES; i++) {
        s_ref  += adc_buf[i * 2];
        s_meas += adc_buf[i * 2 + 1];
    }

    AdcPkt_t pkt = {
        .adc_ref  = (uint16_t)(s_ref  / ADC_SAMPLES),
        .adc_meas = (uint16_t)(s_meas / ADC_SAMPLES),
        .temp_c   = 22.0f,   /* TODO: NTC ADC_IN3 okuması buraya */
        .tick_ms  = HAL_GetTick(),
    };

    BaseType_t woken = pdFALSE;
    xQueueSendFromISR(xAdcQ, &pkt, &woken);
    portYIELD_FROM_ISR(woken);
}

/* ════════════════════════════════════════════════════════
   GÖREV 1 — ADC_Task (Öncelik 4)
════════════════════════════════════════════════════════ */

static void ADC_Task(void *arg)
{
    (void)arg;

    /* DAC başlat */
    HAL_DAC_Start(&hdac1, DAC_CHANNEL_1);
    photo_dac_set(0.0f);

    /* ADC DMA başlat — TIM2 TRGO tetikler, 10 Hz */
    HAL_ADC_Start_DMA(&hadc1, (uint32_t *)adc_buf, ADC_BUF_LEN);

    for (;;) {
        vTaskDelay(pdMS_TO_TICKS(1000));

        /* DMA hata watchdog */
        if (hadc1.DMA_Handle->ErrorCode != HAL_DMA_ERROR_NONE) {
            HAL_ADC_Stop_DMA(&hadc1);
            vTaskDelay(pdMS_TO_TICKS(10));
            HAL_ADC_Start_DMA(&hadc1, (uint32_t *)adc_buf, ADC_BUF_LEN);
        }

        /* Saatlik çalışma sayacı */
        if ((HAL_GetTick() - g_last_k_ms) >= K_UPDATE_MS) {
            g_last_k_ms = HAL_GetTick();
            g_cal.total_hours++;
            /* k güncelleme CalTask'a bırakılıyor */
        }
    }
}

/* ════════════════════════════════════════════════════════
   GÖREV 2 — Calc_Task (Öncelik 3)
════════════════════════════════════════════════════════ */

static void Calc_Task(void *arg)
{
    (void)arg;

    g_warmup_start = HAL_GetTick();
    g_state = ST_WARMUP;
    photo_log_header();

    AdcPkt_t    pkt;
    PhotoResult_t res;

    for (;;) {
        if (xQueueReceive(xAdcQ, &pkt, portMAX_DELAY) != pdTRUE) continue;

        /* Isınma kontrolü */
        if (g_state == ST_WARMUP) {
            uint32_t elapsed = HAL_GetTick() - g_warmup_start;
            if (elapsed < WARMUP_MS) {
                res = (PhotoResult_t){0};
                res.status   = PS_WARMUP;
                res.tick_ms  = pkt.tick_ms;
                xQueueSend(xResQ, &res, 0);
                photo_dac_set(0.0f);
                continue;
            }
            g_state = ST_MEASURE;
        }

        /* Yalnızca ölçüm durumunda hesapla */
        if (g_state != ST_MEASURE) continue;

        res = photo_calc(&pkt, &g_cal);

        /* DAC güncelle */
        photo_dac_set(res.ppm);

        /* Alarm kontrol */
        bool alarm = (res.status == PS_FAULT ||
                      res.status == PS_SATURATED ||
                      res.status == PS_LAMP_REPL ||
                      (res.status == PS_OK && res.ppm > g_cal.ppm_alarm));
        photo_alarm_set(alarm);

        /* Sonucu HMI_Task'a gönder */
        xQueueSend(xResQ, &res, 0);
    }
}

/* ════════════════════════════════════════════════════════
   GÖREV 3 — Cal_Task (Öncelik 2)
════════════════════════════════════════════════════════ */

static void Cal_Task(void *arg)
{
    (void)arg;

    AdcPkt_t     pkt;
    PhotoResult_t res;

    for (;;) {
        vTaskDelay(pdMS_TO_TICKS(500));

        /* ── Zero kalibrasyonu ──────────────────────── */
        if (g_do_zero) {
            g_do_zero = false;
            g_state = ST_CAL_Z;

            uint32_t sr = 0, sm = 0;
            uint16_t cnt = 0;
            float    temp_sum = 0.0f;

            /* 100 saniye × 10 Hz = 1000 örnek */
            for (int i = 0; i < 1000 && g_state == ST_CAL_Z; i++) {
                if (xQueueReceive(xAdcQ, &pkt, pdMS_TO_TICKS(200)) == pdTRUE) {
                    sr += pkt.adc_ref;
                    sm += pkt.adc_meas;
                    temp_sum += pkt.temp_c;
                    cnt++;
                    /* OLED ilerleme göstergesi */
                    oled_show_zero_progress((uint8_t)((cnt * 100) / 1000));
                }
            }

            if (cnt > 100) {
                bool ok = photo_zero(&g_cal,
                    (uint16_t)(sr / cnt),
                    (uint16_t)(sm / cnt),
                    temp_sum / cnt);
                oled_show_alarm(ok ? "ZERO OK" : "ZERO FAIL");
                vTaskDelay(pdMS_TO_TICKS(1500));
            }
            g_state = ST_MEASURE;
        }

        /* ── Span kalibrasyonu ──────────────────────── */
        if (g_do_span) {
            g_do_span = false;
            g_state = ST_CAL_S;

            float ppm_sum = 0.0f;
            uint16_t cnt = 0;

            /* 60 saniye ortalama */
            for (int i = 0; i < 600 && g_state == ST_CAL_S; i++) {
                if (xQueueReceive(xAdcQ, &pkt, pdMS_TO_TICKS(200)) == pdTRUE) {
                    res = photo_calc(&pkt, &g_cal);
                    if (res.status == PS_OK || res.status == PS_LOW_SIG) {
                        ppm_sum += res.ppm;
                        cnt++;
                    }
                }
            }

            if (cnt > 100) {
                float avg = ppm_sum / (float)cnt;
                bool ok = photo_span(&g_cal, g_span_ref, avg);
                char msg[24];
                snprintf(msg, sizeof(msg), ok ? "SPAN OK sf=%.2f"
                                              : "SPAN FAIL", g_cal.span_factor);
                oled_show_alarm(msg);
                vTaskDelay(pdMS_TO_TICKS(2000));
            }
            g_state = ST_MEASURE;
        }

        /* ── Periyodik k güncelleme ─────────────────── */
        if ((HAL_GetTick() - g_cal.zero_tick) >= K_UPDATE_MS) {
            if (xQueueReceive(xAdcQ, &pkt, pdMS_TO_TICKS(300)) == pdTRUE) {
                float v0 = ((float)pkt.adc_ref / ADC_FULLSCALE) * VREF_MV;
                photo_update_k(&g_cal, v0);
            }
        }
    }
}

/* ════════════════════════════════════════════════════════
   GÖREV 4 — HMI_Task (Öncelik 1)
   Ekran | UART log | Buton okuma
════════════════════════════════════════════════════════ */

/* Buton okuma — debounce (10ms) + basılı tutma (2sn menü) */
typedef struct {
    GPIO_TypeDef *port;
    uint16_t      pin;
    uint32_t      press_tick;
    bool          pressed;
    bool          long_pressed;
} Btn_t;

static Btn_t btns[3] = {
    {GPIOC, GPIO_PIN_0, 0, false, false},  /* SW1 ZERO  */
    {GPIOC, GPIO_PIN_1, 0, false, false},  /* SW2 SPAN  */
    {GPIOC, GPIO_PIN_2, 0, false, false},  /* SW3 PARAM */
};

static void btn_update(void)
{
    for (int i = 0; i < 3; i++) {
        bool cur = (HAL_GPIO_ReadPin(btns[i].port, btns[i].pin) == GPIO_PIN_RESET);
        if (cur && !btns[i].pressed) {
            btns[i].pressed    = true;
            btns[i].long_pressed = false;
            btns[i].press_tick = HAL_GetTick();
        } else if (!cur && btns[i].pressed) {
            btns[i].pressed = false;
        } else if (cur && btns[i].pressed && !btns[i].long_pressed) {
            if ((HAL_GetTick() - btns[i].press_tick) > 2000) {
                btns[i].long_pressed = true;
            }
        }
    }
}

static bool btn_click(uint8_t i)  /* Kısa basış — bir kez */
{
    if (!btns[i].pressed && btns[i].press_tick > 0 && !btns[i].long_pressed) {
        btns[i].press_tick = 0;
        return true;
    }
    return false;
}

static bool btn_long(uint8_t i)
{
    if (btns[i].long_pressed) {
        btns[i].long_pressed = false;
        return true;
    }
    return false;
}

static void HMI_Task(void *arg)
{
    (void)arg;

    PhotoResult_t res = {0};
    static uint32_t last_log_ms = 0;
    static uint32_t last_disp_ms = 0;

    for (;;) {
        vTaskDelay(pdMS_TO_TICKS(50));  /* 20 Hz buton tarama */

        /* Buton okuma */
        btn_update();

        /* SW3 uzun basış → menü */
        if (btn_long(2)) {
            g_state = ST_MENU;
            uint8_t menu_item = 0;
            oled_show_cal_menu(menu_item);

            while (g_state == ST_MENU) {
                vTaskDelay(pdMS_TO_TICKS(100));
                btn_update();

                /* SW1 → yukarı */
                if (btn_click(0)) {
                    if (menu_item > 0) menu_item--;
                    oled_show_cal_menu(menu_item);
                }
                /* SW2 → aşağı */
                if (btn_click(1)) {
                    if (menu_item < 2) menu_item++;
                    oled_show_cal_menu(menu_item);
                }
                /* SW3 → seç */
                if (btn_click(2)) {
                    if (menu_item == 0) {
                        g_do_zero = true;
                        g_state = ST_MEASURE;
                    } else if (menu_item == 1) {
                        g_span_ref = 1.0f;  /* Varsayılan — arttır/azalt eklenebilir */
                        g_do_span  = true;
                        g_state = ST_MEASURE;
                    } else {
                        g_state = ST_MEASURE;
                    }
                }
            }
        }

        /* Sonucu al */
        xQueueReceive(xResQ, &res, 0);

        /* OLED güncelle — 500ms'de bir */
        uint32_t now = HAL_GetTick();
        if ((now - last_disp_ms) >= 500) {
            last_disp_ms = now;
            if (g_state == ST_WARMUP) {
                uint32_t rem = (WARMUP_MS - (now - g_warmup_start)) / 1000;
                oled_show_warmup(rem);
            } else if (g_state == ST_MEASURE || g_state == ST_MENU) {
                if (res.status == PS_FAULT || res.status == PS_LAMP_REPL)
                    oled_show_alarm("!! ALARM !!");
                else
                    oled_show_measure(&res, &g_cal);
            }
        }

        /* UART log — 100ms'de bir */
        if ((now - last_log_ms) >= LOG_PERIOD_MS) {
            last_log_ms = now;
            photo_log_csv(&res, &g_cal);
        }
    }
}

/* ════════════════════════════════════════════════════════
   BAŞLATMA — MX_FREERTOS_Init() içinden çağrılır
════════════════════════════════════════════════════════ */

void fotometri_init(void)
{
    /* Kuyruklar */
    xAdcQ = xQueueCreate(5, sizeof(AdcPkt_t));
    xResQ = xQueueCreate(3, sizeof(PhotoResult_t));
    configASSERT(xAdcQ != NULL);
    configASSERT(xResQ != NULL);

    /* Kalibrasyon yükle ya da varsayılan kullan */
    if (!photo_cal_load(&g_cal))
        photo_cal_default(&g_cal);

    /* Görevler */
    xTaskCreate(ADC_Task,  "ADC",  512,  NULL, 4, NULL);
    xTaskCreate(Calc_Task, "CALC", 1024, NULL, 3, NULL);
    xTaskCreate(Cal_Task,  "CAL",  768,  NULL, 2, NULL);
    xTaskCreate(HMI_Task,  "HMI",  1024, NULL, 1, NULL);
}
