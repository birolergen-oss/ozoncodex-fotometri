/**
 ******************************************************************************
 * fotometri.h
 * 254 nm Ozon Fotometri Modülü — STM32G431CBU6
 *
 * REVIZYON v1.3 — 2026-05-16
 * KRITIK DUZELTME: Beer-Lambert formülü O342e referans alınarak
 * ln tabanlı yönteme geçildi. Eski c_mol×Vm×1e6 formülü 1000x
 * hatalı ppm üretiyordu. Bakınız: MATEMATIK_DUZELTME_v1_3.md
 *
 * AR-GE Birimi | v1.3 | 2026-05-16
 ******************************************************************************
 */
#ifndef FOTOMETRI_H
#define FOTOMETRI_H

#include <stdint.h>
#include <stdbool.h>

/* ── Fizik sabitleri — O342e referanslı ──────────────── */
/*
 * ALPHA_O3: Ozonun 255 nm'deki Napierian (ln tabanlı) absorpsiyon
 * katsayısı. Kaynak: O342e teknik kılavuzu + NIST.
 * Birimi: atm⁻¹ cm⁻¹ (ya da eşdeğer: (mol/L at STP)⁻¹ cm⁻¹ × RT₀/P₀)
 */
#define ALPHA_O3          309.0f   /* atm⁻¹cm⁻¹ @ 255 nm (O342e)  */
#define PATH_LEN_CM        10.0f  /* Optik yol uzunluğu (cm)      */
#define K_SPAN (ALPHA_O3 * PATH_LEN_CM)  /* = 3090 (bench'te ayarlanır) */

/* Referans koşullar (T/P düzeltmesi için) */
#define T0_K              273.15f  /* 0°C referans (K)             */
#define P0_KPA            101.3f   /* Normal basınç (kPa)          */

/* mg/m³ dönüşümü için O3 mol kütlesi */
#define MW_O3              48.0f   /* g/mol                        */

/*
 * NOT — Neden eski epsilon=130 M⁻¹cm⁻¹ artık kullanılmıyor:
 * log10 absorbans yöntemiyle c_mol = A/(ε×L) hesaplanıp sonra
 * ppm = c_mol × Vm × 1e6 yapıldığında birim analizi tutarsız
 * sonuç vermekte; aynı ADC değerleri için ~1000x fazla ppm
 * çıkmaktadır. O342e'nin kullandığı ln + ALPHA yöntemi hem
 * fiziksel olarak doğru hem de kalibrasyon geçmişiyle uyumludur.
 */

/* ── ADC / Donanım ───────────────────────────────────── */
#define ADC_FULLSCALE    4095.0f
#define VREF_MV          3300.0f
#define ADC_SAMPLES          64
#define ADC_CH               2
#define ADC_BUF_LEN    (ADC_SAMPLES * ADC_CH)

/* ── Sinyal kalite sınırları ─────────────────────────── */
#define A_MIN            0.005f   /* ln(I0/I) alt sınır           */
#define A_MAX            1.500f   /* ln(I0/I) üst sınır (doyum)  */
#define ADC_FAULT_LO        50
#define ADC_FAULT_HI      4050

/* ── Alarm eşikleri ──────────────────────────────────── */
#define PPM_ALARM          5.0f
#define K_LAMP_WARN        0.80f
#define K_LAMP_REPLACE     0.50f
#define SPAN_MIN           0.80f
#define SPAN_MAX           1.20f
#define WARMUP_MS       (30UL * 60UL * 1000UL)
#define K_UPDATE_MS     (100UL * 3600UL * 1000UL)

/* ── DAC / Analog çıkış ──────────────────────────────── */
#define DAC_FULLSCALE    4095.0f
#define DAC_PPM_MAX       200.0f  /* 200 ppm = 10V (POP 16 uyumlu) */

/* ── UART log ────────────────────────────────────────── */
#define LOG_PERIOD_MS       100
#define UART_BUF            128

/* ── Flash kalibrasyon ───────────────────────────────── */
#define CAL_MAGIC    0x4F335633UL /* "O3V3" — v1.3 imzası         */
#define CAL_VERSION       0x0004U /* v1.3 ile değişti — Flash sil! */

/* ════════════════════════════════════════════════════════
   VERİ YAPILARI
════════════════════════════════════════════════════════ */

typedef struct {
    uint16_t adc_ref;
    uint16_t adc_meas;
    float    temp_c;
    uint32_t tick_ms;
} AdcPkt_t;

typedef struct {
    float    ppm;
    float    mg_m3;
    float    ln_ratio;    /* ln(V0/V) — artık log10 değil ln     */
    float    absorbans;   /* Geriye uyumluluk: ln_ratio ile aynı  */
    float    v0_mV;
    float    v_mV;
    float    temp_c;
    float    k_lamp;
    uint8_t  status;
    uint32_t tick_ms;
} PhotoResult_t;

typedef struct {
    uint32_t magic;
    uint16_t version;
    float    span_factor;
    float    k_lamp;
    float    v_ref_t0_mV;
    float    temp_zero_c;
    float    press_zero_kpa;  /* v1.3'te eklendi — basınç referansı */
    float    k_span;          /* = ALPHA × L — kalibrasyon sonrası */
    float    path_len_cm;      /* Optik yol uzunluğu — izlenebilirlik */
    float    ppm_alarm;
    uint32_t zero_tick;
    uint32_t span_tick;
    uint32_t total_hours;
    uint32_t crc32;
} PhotoCal_t;

typedef enum {
    ST_BOOT=0, ST_WARMUP, ST_MEASURE, ST_CAL_Z, ST_CAL_S, ST_MENU, ST_ERROR
} SysState_t;

typedef enum {
    PS_OK=0, PS_LOW_SIG, PS_SATURATED, PS_FAULT,
    PS_LAMP_WARN, PS_LAMP_REPL, PS_WARMUP
} PhotoStatus_t;

/* ════════════════════════════════════════════════════════
   FONKSİYON PROTOTİPLERİ
════════════════════════════════════════════════════════ */

PhotoResult_t photo_calc(const AdcPkt_t *s, const PhotoCal_t *cal);
bool     photo_zero(PhotoCal_t *cal, uint16_t avg_ref,
                    uint16_t avg_meas, float temp_c);
bool     photo_span(PhotoCal_t *cal, float ref_ppm, float meas_ppm);
void     photo_update_k(PhotoCal_t *cal, float v0_mV_now);
bool     photo_cal_save(const PhotoCal_t *cal);
bool     photo_cal_load(PhotoCal_t *cal);
void     photo_cal_default(PhotoCal_t *cal);
void     photo_dac_set(float ppm);
void     photo_alarm_set(bool active);
void     photo_log_header(void);
void     photo_log_csv(const PhotoResult_t *r, const PhotoCal_t *cal);
void     oled_show_measure(const PhotoResult_t *r, const PhotoCal_t *cal);
void     oled_show_warmup(uint32_t remaining_s);
void     oled_show_cal_menu(uint8_t item);
void     oled_show_zero_progress(uint8_t pct);
void     oled_show_span_entry(float ref_ppm);
void     oled_show_alarm(const char *msg);
void     fotometri_init(void);

#endif /* FOTOMETRI_H */
