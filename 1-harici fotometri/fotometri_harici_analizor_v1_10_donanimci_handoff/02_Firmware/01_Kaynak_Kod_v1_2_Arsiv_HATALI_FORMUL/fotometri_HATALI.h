/**
 ******************************************************************************
 * fotometri.h
 * 254 nm Ozon Fotometri Modülü — STM32G431CBU6
 * Kapsam: Beer-Lambert hesabı, kalibrasyon, OLED ekran, UART, alarm
 *
 * AR-GE Birimi | v1.0 | 2026-05-15
 ******************************************************************************
 */
#ifndef FOTOMETRI_H
#define FOTOMETRI_H

#include <stdint.h>
#include <stdbool.h>

/* ── Fizik sabitleri ─────────────────────────────────── */
#define EPSILON_O3        130.0f   /* M⁻¹cm⁻¹ @ 254 nm          */
#define PATH_LEN_CM        10.0f  /* Optik yol uzunluğu (cm)    */
#define VM_20C             24.04f /* Molar hacim 20°C (L/mol)   */
#define MW_O3              48.0f  /* O3 molekül ağırlığı g/mol  */

/* ── ADC / Donanım ───────────────────────────────────── */
#define ADC_FULLSCALE    4095.0f  /* 12-bit                      */
#define VREF_MV          3300.0f  /* ADC referans (mV)           */
#define ADC_SAMPLES          64   /* DMA ortalama sayısı         */
#define ADC_CH               2    /* REF + MEAS                  */
#define ADC_BUF_LEN    (ADC_SAMPLES * ADC_CH)

/* ── Sinyal kalite sınırları ─────────────────────────── */
#define A_MIN            0.005f   /* Altı → sinyal yetersiz      */
#define A_MAX            1.500f   /* Üstü → doymuş               */
#define ADC_FAULT_LO        50    /* ADC alt hata sınırı         */
#define ADC_FAULT_HI      4050    /* ADC üst hata sınırı         */

/* ── Alarm eşikleri ──────────────────────────────────── */
#define PPM_ALARM          5.0f  /* ppm alarm üst sınırı        */
#define K_LAMP_WARN        0.80f /* %20 düşüş → uyarı           */
#define K_LAMP_REPLACE     0.50f /* %50 düşüş → değiştir        */
#define SPAN_MIN           0.80f /* Span faktörü alt kabul       */
#define SPAN_MAX           1.20f /* Span faktörü üst kabul       */
#define WARMUP_MS       (30UL * 60UL * 1000UL)  /* 30 dakika    */
#define K_UPDATE_MS     (100UL * 3600UL * 1000UL) /* 100 saat   */

/* ── DAC / Analog çıkış ──────────────────────────────── */
#define DAC_FULLSCALE    4095.0f  /* 12-bit DAC                  */
#define DAC_PPM_MAX       200.0f  /* 200 ppm = 10V (POP 16 uyumlu) */

/* ── UART log ────────────────────────────────────────── */
#define LOG_PERIOD_MS       100   /* CSV çıkış periyodu          */
#define UART_BUF            128   /* TX tampon boyutu            */

/* ── Flash kalibrasyon ───────────────────────────────── */
#define CAL_MAGIC    0x50484F54UL /* "PHOT" imzası               */
#define CAL_VERSION       0x0003U

/* ════════════════════════════════════════════════════════
   VERİ YAPILARI
════════════════════════════════════════════════════════ */

/** ADC DMA paketi — ISR → Calc_Task */
typedef struct {
    uint16_t adc_ref;   /* Referans kanal 64-örnek ort.  */
    uint16_t adc_meas;  /* Ölçüm kanal 64-örnek ort.     */
    float    temp_c;    /* NTC sıcaklık (°C)             */
    uint32_t tick_ms;   /* HAL_GetTick() zaman damgası   */
} AdcPkt_t;

/** Hesap sonucu — Calc_Task → HMI_Task */
typedef struct {
    float    ppm;         /* Ozon konsantrasyonu (ppm)   */
    float    mg_m3;       /* Ozon konsantrasyonu (mg/m³) */
    float    absorbans;   /* Beer-Lambert A değeri (AU)  */
    float    v0_mV;       /* Ref. dedektör gerilimi (mV) */
    float    v_mV;        /* Ölç. dedektör gerilimi (mV) */
    float    temp_c;      /* Anlık sıcaklık (°C)         */
    float    k_lamp;      /* Lamba yaşlanma katsayısı    */
    uint8_t  status;      /* PhotoStatus_t                */
    uint32_t tick_ms;
} PhotoResult_t;

/** Kalibrasyon yapısı — Flash'ta saklanır */
typedef struct {
    uint32_t magic;
    uint16_t version;
    float    span_factor;      /* Span kalibrasyon çarpanı  */
    float    k_lamp;           /* Lamba yaşlanma k          */
    float    v_ref_t0_mV;     /* t₀ referans gerilimi      */
    float    temp_zero_c;      /* Zero kal. sıcaklık        */
    float    path_len_cm;      /* Optik yol uzunluğu        */
    float    epsilon;          /* Molar absorptivite        */
    float    ppm_alarm;        /* ppm alarm eşiği           */
    uint32_t zero_tick;        /* Zero kal. zamanı          */
    uint32_t span_tick;        /* Span kal. zamanı          */
    uint32_t total_hours;      /* Toplam çalışma saati      */
    uint32_t crc32;
} PhotoCal_t;

/** Sistem durum makinesi */
typedef enum {
    ST_BOOT    = 0,
    ST_WARMUP  = 1,
    ST_MEASURE = 2,
    ST_CAL_Z   = 3,   /* Zero kalibrasyon              */
    ST_CAL_S   = 4,   /* Span kalibrasyon              */
    ST_MENU    = 5,   /* Parametre menüsü              */
    ST_ERROR   = 6,
} SysState_t;

/** Ölçüm durum kodları */
typedef enum {
    PS_OK          = 0,
    PS_LOW_SIG     = 1,  /* A < A_MIN                   */
    PS_SATURATED   = 2,  /* A > A_MAX                   */
    PS_FAULT       = 3,  /* ADC hata / negatif A        */
    PS_LAMP_WARN   = 4,  /* k < K_LAMP_WARN             */
    PS_LAMP_REPL   = 5,  /* k < K_LAMP_REPLACE          */
    PS_WARMUP      = 6,  /* Isınma süresi dolmadı       */
} PhotoStatus_t;

/* ════════════════════════════════════════════════════════
   FONKSİYON PROTOTİPLERİ
════════════════════════════════════════════════════════ */

/* Çekirdek hesap */
PhotoResult_t photo_calc(const AdcPkt_t *s, const PhotoCal_t *cal);

/* Kalibrasyon */
bool     photo_zero(PhotoCal_t *cal, uint16_t avg_ref,
                    uint16_t avg_meas, float temp_c);
bool     photo_span(PhotoCal_t *cal, float ref_ppm, float meas_ppm);
void     photo_update_k(PhotoCal_t *cal, float v0_mV_now);

/* Flash */
bool     photo_cal_save(const PhotoCal_t *cal);
bool     photo_cal_load(PhotoCal_t *cal);
void     photo_cal_default(PhotoCal_t *cal);

/* Çıkışlar */
void     photo_dac_set(float ppm);       /* 0–10V analog çıkış   */
void     photo_alarm_set(bool active);   /* ALARM_N GPIO          */
void     photo_log_header(void);         /* UART CSV başlık       */
void     photo_log_csv(const PhotoResult_t *r, const PhotoCal_t *cal);

/* OLED ekran */
void     oled_show_measure(const PhotoResult_t *r, const PhotoCal_t *cal);
void     oled_show_warmup(uint32_t remaining_s);
void     oled_show_cal_menu(uint8_t item);
void     oled_show_zero_progress(uint8_t pct);
void     oled_show_span_entry(float ref_ppm);
void     oled_show_alarm(const char *msg);

/* FreeRTOS başlatma */
void     fotometri_init(void);

#endif /* FOTOMETRI_H */
