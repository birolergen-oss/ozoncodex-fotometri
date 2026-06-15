/**
 * fotometri.h — Ozon Jenaratörü Fotometri Modülü
 * STM32G431CBU6 | FreeRTOS | Beer-Lambert
 * AR-GE Birimi | v1.0 | 2026-05-11
 */
#ifndef FOTOMETRI_H
#define FOTOMETRI_H

#include "stdint.h"
#include "stdbool.h"

/* ═══════════════════════════════════════════════════════════
   FİZİK SABİTLERİ
═══════════════════════════════════════════════════════════ */
#define EPSILON_O3        130.0f    /* M⁻¹cm⁻¹ @ 254 nm (Molina 1986) */
#define PATH_LEN_CM        10.0f   /* Optik hücre yol uzunluğu (cm)   */
#define VM_20C             24.04f  /* Molar hacim 20°C 1atm (L/mol)   */
#define MW_O3              48.0f   /* O3 molekül ağırlığı (g/mol)     */

/* ═══════════════════════════════════════════════════════════
   ADC / DONANIM SABİTLERİ
═══════════════════════════════════════════════════════════ */
#define ADC_FULLSCALE     4095.0f  /* STM32 12-bit ADC tam skala      */
#define VREF_MV           3300.0f  /* ADC referans gerilimi (mV)      */
#define ADC_SAMPLE_COUNT     64    /* DMA tampon — her kanal          */
#define ADC_CHANNELS          2    /* REF + MEAS                      */
#define ADC_BUF_SIZE    (ADC_SAMPLE_COUNT * ADC_CHANNELS)

/* ═══════════════════════════════════════════════════════════
   SINYAL KALİTE SINIRLARI
═══════════════════════════════════════════════════════════ */
#define A_MIN             0.005f   /* Altında: sinyal yetersiz        */
#define A_MAX             1.500f   /* Üstünde: lineerlik bozulur      */
#define ADC_FAULT_LOW        50    /* ADC bu değer altında → hata     */
#define ADC_FAULT_HIGH     4050    /* ADC bu değer üstünde → hata     */

/* ═══════════════════════════════════════════════════════════
   ALARM EŞİKLERİ
═══════════════════════════════════════════════════════════ */
#define PPM_ALARM_HIGH       5.0f  /* ppm alarm üst sınır (servis ayarlı) */
#define K_LAMP_WARNING       0.80f /* Lamba %20 zayıfladı → uyarı    */
#define K_LAMP_REPLACE       0.50f /* Lamba %50 zayıfladı → değiştir */
#define SPAN_FACTOR_MIN      0.80f /* Span faktörü kabul alt sınırı  */
#define SPAN_FACTOR_MAX      1.20f /* Span faktörü kabul üst sınırı  */
#define CAL_EXPIRE_DAYS        30  /* Kalibrasyon süresi (gün)        */
#define WARMUP_SECONDS       1800  /* Isınma süresi = 30 dakika       */

/* ═══════════════════════════════════════════════════════════
   UART LOG KONFİGÜRASYONU
═══════════════════════════════════════════════════════════ */
#define UART_LOG_PERIOD_MS    100  /* Log periyodu (ms)               */
#define UART_BUF_SIZE         128  /* UART TX tampon boyutu           */

/* ═══════════════════════════════════════════════════════════
   FLASH / EEPROM EMÜLASYONu
═══════════════════════════════════════════════════════════ */
#define CALIB_MAGIC       0x50484F54UL  /* "PHOT" */
#define CALIB_VERSION     0x0002U

/* ═══════════════════════════════════════════════════════════
   VERİ YAPILARI
═══════════════════════════════════════════════════════════ */

/** ADC DMA örnek paketi — Queue'ya gönderilen */
typedef struct {
    uint16_t adc_ref;    /* Referans kanal ortalaması (64 örnek)  */
    uint16_t adc_meas;   /* Ölçüm kanal ortalaması (64 örnek)     */
    float    temp_c;     /* Sıcaklık (°C) — NTC veya DS18B20     */
    uint32_t tick;       /* HAL_GetTick() zaman damgası           */
} AdcSample_t;

/** Ölçüm sonucu — Calc_Task → HMI_Task Queue */
typedef struct {
    float    ppm;         /* Ozon konsantrasyonu (ppm)            */
    float    mg_m3;       /* Ozon konsantrasyonu (mg/m³)          */
    float    absorbans;   /* Beer-Lambert absorbans değeri (AU)   */
    float    v0_mV;       /* Referans dedektör gerilimi (mV)      */
    float    v_mV;        /* Ölçüm dedektörü gerilimi (mV)        */
    float    uvc_mWcm2;   /* UV-C şiddeti (mW/cm²) — opsiyonel   */
    float    temp_c;      /* Sıcaklık (°C)                        */
    uint8_t  status;      /* 0=OK 1=DüşükSinyal 2=Doymuş 3=Hata */
    uint32_t tick;        /* Ölçüm zaman damgası                  */
} PhotoResult_t;

/** Kalibrasyon veritabanı — Flash'ta saklanır */
typedef struct {
    uint32_t magic;            /* CALIB_MAGIC doğrulama           */
    uint16_t version;          /* CALIB_VERSION                   */
    float    adc_ref_zero;     /* Zero kal. referans ADC          */
    float    adc_meas_zero;    /* Zero kal. ölçüm ADC             */
    float    v_ref_t0_mV;     /* t₀ anındaki referans gerilim    */
    float    temp_zero_c;      /* Zero kal. sıcaklık (°C)        */
    float    span_factor;      /* Span kalibrasyonu çarpanı       */
    float    k_lamp;           /* Lamba yaşlanma katsayısı        */
    float    path_len_cm;      /* Optik yol uzunluğu (cm)         */
    float    epsilon;          /* Molar absorptivite (M⁻¹cm⁻¹)   */
    float    ppm_alarm_high;   /* ppm alarm eşiği                 */
    uint32_t zero_timestamp;   /* Zero kal. Unix zaman damgası    */
    uint32_t span_timestamp;   /* Span kal. Unix zaman damgası    */
    uint32_t total_hours;      /* Toplam çalışma saati            */
    uint32_t crc32;            /* CRC32 bütünlük kontrolü         */
} PhotoCalib_t;

/** Alarm / durum kodları */
typedef enum {
    PHOTO_OK           = 0,
    PHOTO_LOW_SIGNAL   = 1,   /* A < A_MIN                        */
    PHOTO_SATURATED    = 2,   /* A > A_MAX                        */
    PHOTO_FAULT        = 3,   /* ADC hata / negatif absorbans     */
    PHOTO_LAMP_WARN    = 4,   /* k_lamp < K_LAMP_WARNING          */
    PHOTO_LAMP_REPLACE = 5,   /* k_lamp < K_LAMP_REPLACE          */
    PHOTO_CAL_EXPIRED  = 6,   /* Kalibrasyon süresi aşıldı        */
    PHOTO_WARMUP       = 7,   /* Isınma süresi dolmadı            */
} PhotoStatus_t;

/** Sistem durum makinesi */
typedef enum {
    STATE_BOOT       = 0,
    STATE_WARMUP     = 1,
    STATE_MEASURE    = 2,
    STATE_CAL_ZERO   = 3,
    STATE_CAL_SPAN   = 4,
    STATE_ERROR      = 5,
} SystemState_t;

/* ═══════════════════════════════════════════════════════════
   FONKSİYON PROTOTİPLERİ
═══════════════════════════════════════════════════════════ */

/* Çekirdek hesap */
PhotoResult_t photo_calc(const AdcSample_t *s, const PhotoCalib_t *cal);

/* Kalibrasyon */
bool     photo_cal_zero(PhotoCalib_t *cal, uint16_t avg_ref, uint16_t avg_meas, float temp_c);
bool     photo_cal_span(PhotoCalib_t *cal, float ref_ppm, float measured_ppm);
void     photo_update_k(PhotoCalib_t *cal, float current_v0_mV);

/* Flash (EEPROM emülasyon wrapper) */
bool     photo_cal_save(const PhotoCalib_t *cal);
bool     photo_cal_load(PhotoCalib_t *cal);
void     photo_cal_default(PhotoCalib_t *cal);

/* UART log */
void     photo_log_csv(const PhotoResult_t *r, const PhotoCalib_t *cal);

/* Alarm GPIO */
void     photo_alarm_set(bool active);

#endif /* FOTOMETRI_H */
