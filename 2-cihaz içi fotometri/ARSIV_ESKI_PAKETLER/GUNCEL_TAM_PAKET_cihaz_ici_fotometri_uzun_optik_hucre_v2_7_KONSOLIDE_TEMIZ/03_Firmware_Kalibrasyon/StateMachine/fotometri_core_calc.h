/**
 ******************************************************************************
 * fotometri_core_calc.h
 * 254 nm Ozon Fotometri ModÃ¼lÃ¼ â€” STM32G431CBU6
 *
 * REVIZYON v2.7 â€” 2026-06-14
 * GATE A2 KARARI: Birincil Ã§Ä±ktÄ± birimi Âµg/ml olarak deÄŸiÅŸtirildi.
 * GATE A3 KARARI: Optik yol 0.06 cm (0.6 mm) olarak gÃ¼ncellendi.
 *   Kaynak: BMT TN-1 doÄŸrulamasÄ± + Beer-Lambert hesabÄ±
 *   Eski deÄŸer: 0.2 cm (2 mm) â€” 50 Âµg/mL Ã¼zerinde saturasyon veriyordu
 *   Yeni deÄŸer: 0.06 cm (0.6 mm) â€” 1-120 Âµg/mL tam aralÄ±k Ã¶lÃ§Ã¼lebilir
 *   K_SPAN = 309 Ã— 0.06 = 18.49 (eski: 61.8)
 *   (v2.4: CAL_MAGIC "O3M6" idi, v2.7'de "O3M7"'ye gÃ¼ncellendi)
 *   - PhotoResult_t.ug_ml  â†’ birincil Ã§Ä±ktÄ± (OLED, DAC, ana kart UART)
 *   - PhotoResult_t.ppm    â†’ dahili / log Ã§Ä±ktÄ±sÄ± (debug UART, kalibrasyon)
 *   - mg_m3 alanÄ± kaldÄ±rÄ±ldÄ± (ortam Ã¶lÃ§Ã¼mÃ¼ne Ã¶zgÃ¼ydÃ¼, terapi iÃ§in anlamsÄ±z)
 *   - DAC Ã¶lÃ§eÄŸi gÃ¼ncellendi: 0â€“120 Âµg/ml â†’ 0â€“10V (DAC_UGML_MAX = 120.0)
 *   - UART CSV: ug_ml sÃ¼tunu eklendi, mg_m3 kaldÄ±rÄ±ldÄ±
 *   - OLED: birinci satÄ±r Âµg/ml gÃ¶sterir
 *
 * GATE B1 KARARI (REV-B-006): SÄ±caklÄ±k + basÄ±nÃ§ + debi kompanzasyonu
 *   ZORUNLU hale getirildi (opsiyonel deÄŸil).
 *   - AdcPkt_t.pressure_kpa eklendi â€” basÄ±nÃ§ kompanzasyonu artÄ±k aktif
 *   - AdcPkt_t.flow_ml_min eklendi â€” debi izleme + FLOW_OK eÅŸiÄŸi
 *   - PS_NO_PRESSURE, PS_NO_FLOW, PS_FLOW_FAULT durum kodlarÄ± eklendi
 *   - PhotoResult_t.ug_ml_norm eklendi â€” normalize (g/Nm3 sÄ±nÄ±fÄ±) Ã§Ä±ktÄ±
 *   - CAL_MAGIC gÃ¼ncellendi: "O3M7", CAL_VERSION 0x0007 (Flash silinmeli!)
 *
 * v1.3 dÃ¼zeltmesi (Beer-Lambert ln formÃ¼lÃ¼) korunmaktadÄ±r.
 * Kaynak: ENVEA O342e + NIST + Gate A2 kararÄ± 2026-05-17
 *
 * AR-GE Birimi | v2.3 | 2026-05-17
 ******************************************************************************
 */
#ifndef FOTOMETRI_CORE_CALC_H
#define FOTOMETRI_CORE_CALC_H

#include <stdint.h>
#include <stdbool.h>

/* â”€â”€ Fizik sabitleri â€” O342e referanslÄ± â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€ */
#define ALPHA_O3          309.0f   /* atmâ»Â¹cmâ»Â¹ @ 255 nm (O342e)           */
#define PATH_LEN_CM        0.06f  /* Optik yol (cm) â€” 0.6mm prototip hÃ¼cre  */
                                   /* PROTOTIP: 0.5/0.6/0.7/1.0mm varyantlar*/
#define K_SPAN   (ALPHA_O3 * PATH_LEN_CM)  /* = 18.5 (0.6mm hÃ¼cre)        */

#define T0_K              273.15f  /* 0Â°C referans (K)                      */
#define P0_KPA            101.3f   /* Normal basÄ±nÃ§ (kPa)                   */
#define MW_O3              48.0f   /* g/mol â€” O3 mol kÃ¼tlesi                */
#define O3_MOLAR_VOL_STP   22.4f  /* L/mol @ 0Â°C, 1 atm                    */

/*
 * ppm â†’ Âµg/ml dÃ¶nÃ¼ÅŸÃ¼mÃ¼:
 *   Âµg/ml = ppm Ã— MW_O3(g/mol) / O3_MOLAR_VOL_STP(L/mol) Ã— 1e-3
 *         = ppm Ã— 48.0 / 22.4 Ã— 0.001
 *         = ppm Ã— 0.002143
 *
 * Ters dÃ¶nÃ¼ÅŸÃ¼m:
 *   ppm = Âµg/ml Ã— O3_MOLAR_VOL_STP / MW_O3 Ã— 1000
 *       = Âµg/ml Ã— 466.67
 *
 * NOT: Bu dÃ¶nÃ¼ÅŸÃ¼m 0Â°C STP koÅŸullarÄ±nda geÃ§erlidir.
 * Terapi cihazÄ± iÃ§i sÄ±caklÄ±k iÃ§in T dÃ¼zeltmesi photo_calc() iÃ§inde yapÄ±lÄ±r.
 */
#define PPM_TO_UGML(ppm)   ((ppm) * MW_O3 / O3_MOLAR_VOL_STP * 0.001f)
#define UGML_TO_PPM(ugml)  ((ugml) * O3_MOLAR_VOL_STP / MW_O3 * 1000.0f)

/* â”€â”€ ADC / DonanÄ±m â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€ */
#define ADC_FULLSCALE    4095.0f
#define VREF_MV          3300.0f
#define ADC_SAMPLES          64
#define ADC_CH               2
#define ADC_BUF_LEN    (ADC_SAMPLES * ADC_CH)

/* â”€â”€ Sinyal kalite sÄ±nÄ±rlarÄ± â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€ */
#define A_MIN            0.005f   /* ln(I0/I) alt sÄ±nÄ±r                     */
#define A_MAX            1.500f   /* ln(I0/I) Ã¼st sÄ±nÄ±r (doyum)            */
#define ADC_FAULT_LO        50
#define ADC_FAULT_HI      4050

/* â”€â”€ Alarm eÅŸikleri (Âµg/ml) â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€ */
#define UGML_ALARM        100.0f  /* Âµg/ml alarm Ã¼st sÄ±nÄ±rÄ± (terapi aralÄ±ÄŸÄ±) */
#define UGML_OVERLOAD     120.0f  /* Âµg/ml extended range / overload         */
#define K_LAMP_WARN        0.80f
#define K_LAMP_REPLACE     0.50f
#define SPAN_MIN           0.80f
#define SPAN_MAX           1.20f
/* â”€â”€ BasÄ±nÃ§/Debi kompanzasyon eÅŸikleri (REV-B-006, ZORUNLU) â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€ */
#define PRESSURE_MIN_KPA    50.0f   /* SensÃ¶r makul alt sÄ±nÄ±r (arÄ±za tespiti) */
#define PRESSURE_MAX_KPA   150.0f   /* SensÃ¶r makul Ã¼st sÄ±nÄ±r (arÄ±za tespiti) */
#define PRESSURE_FAULT_KPA   0.0f   /* 0 veya negatif = sensÃ¶r yok/arÄ±zalÄ±   */

#define FLOW_MIN_ML_MIN     50.0f   /* FLOW_OK alt eÅŸik â€” bu altÄ± debi hatasÄ± */
#define FLOW_MAX_ML_MIN   2000.0f   /* Ãœst sÄ±nÄ±r â€” aÅŸÄ±rÄ± debi/sensÃ¶r arÄ±zasÄ±  */
#define FLOW_FAULT_ML_MIN    0.0f   /* 0 = debi sensÃ¶rÃ¼ yok/arÄ±zalÄ±           */

#define WARMUP_MS       (30UL * 60UL * 1000UL)
#define K_UPDATE_MS     (100UL * 3600UL * 1000UL)

/* â”€â”€ DAC / Analog Ã§Ä±kÄ±ÅŸ (Âµg/ml Ã¶lÃ§eÄŸi) â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€ */
/*
 * GATE A2 KARARI: DAC Ã¶lÃ§eÄŸi Âµg/ml'ye taÅŸÄ±ndÄ±.
 *   0 Âµg/ml   â†’ 0V   (DAC = 0)
 *   120 Âµg/ml â†’ 10V  (DAC = 4095)
 * Ana kart bu deÄŸeri okuyarak terapi dozunu kontrol eder.
 */
#define DAC_FULLSCALE    4095.0f
#define DAC_UGML_MAX      120.0f  /* 120 Âµg/ml = 10V (extended range Ã¼st)  */

/* â”€â”€ UART log â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€ */
#define LOG_PERIOD_MS       100
#define UART_BUF            160

/* â”€â”€ Flash kalibrasyon â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€ */
#define CAL_MAGIC    0x4F334D37UL  /* "O3M7" â€” v2.7 T/P/debi zorunlu imzasÄ± */
#define CAL_VERSION       0x0007U  /* v2.7 ile deÄŸiÅŸti â€” Flash silinmeli!   */

/* â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•
   VERÄ° YAPILARI
â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â• */

typedef struct {
    uint16_t adc_ref;
    uint16_t adc_meas;
    float    temp_c;        /* Gaz sÄ±caklÄ±ÄŸÄ± (Â°C)                          */
    float    pressure_kpa;  /* Gaz basÄ±ncÄ± (kPa) â€” REV-B-006 ZORUNLU       */
    float    flow_ml_min;   /* Gaz debisi (mL/dak) â€” REV-B-006 ZORUNLU     */
    uint32_t tick_ms;
} AdcPkt_t;

typedef struct {
    /* â”€â”€ Birincil Ã§Ä±ktÄ± (GATE A2: Âµg/ml) â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€ */
    float    ug_ml;       /* O3 konsantrasyonu Âµg/ml â€” birincil Ã§Ä±ktÄ±      */

    /* â”€â”€ Dahili / log Ã§Ä±ktÄ±larÄ± â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€  */
    float    ppm;         /* ppm (v/v) â€” kalibrasyon ve debug log          */
    float    ln_ratio;    /* ln(V0/V) â€” Napierian absorbans                */
    float    absorbans;   /* ln_ratio ile aynÄ± â€” geriye uyumluluk          */

    /* â”€â”€ Analog sinyal â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€ */
    float    v0_mV;       /* Referans (I0) gerilimi (mV)                   */
    float    v_mV;        /* Ã–lÃ§Ã¼m (I) gerilimi (mV)                       */

    /* â”€â”€ Ortam â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€ */
    float    temp_c;       /* Gaz sÄ±caklÄ±ÄŸÄ± (Â°C)                            */
    float    pressure_kpa; /* Gaz basÄ±ncÄ± (kPa) â€” REV-B-006                 */
    float    flow_ml_min;  /* Gaz debisi (mL/dak) â€” REV-B-006               */

    /* â”€â”€ Normalize Ã§Ä±ktÄ± (REV-B-006) â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€ */
    float    ug_ml_norm;  /* T/P normalize edilmiÅŸ Âµg/ml (analizÃ¶r seviyesi)*/

    /* â”€â”€ Sistem â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€ */
    float    k_lamp;      /* Lamba yaÅŸlanma katsayÄ±sÄ±                       */
    uint8_t  status;      /* PhotoStatus_t                                  */
    uint32_t tick_ms;
} PhotoResult_t;

typedef struct {
    uint32_t magic;
    uint16_t version;

    /* Beer-Lambert parametreleri */
    float    span_factor;     /* Span kalibrasyon Ã§arpanÄ±                  */
    float    k_lamp;          /* Lamba yaÅŸlanma katsayÄ±sÄ±                  */
    float    v_ref_t0_mV;     /* Zero anÄ± referans gerilimi (mV)           */
    float    temp_zero_c;     /* Zero anÄ± gaz sÄ±caklÄ±ÄŸÄ± (Â°C)              */
    float    press_zero_kpa;  /* Zero anÄ± basÄ±nÃ§ (kPa)                     */
    float    k_span;          /* ALPHA Ã— path_len_cm                       */
    float    path_len_cm;     /* Optik yol (cm) â€” Ã¼retimde seri no ile eÅŸleÅŸ */

    /* Alarm eÅŸikleri (Âµg/ml) */
    float    ugml_alarm;      /* Alarm eÅŸiÄŸi Âµg/ml â€” varsayÄ±lan 100       */
    float    ugml_overload;   /* Overload eÅŸiÄŸi Âµg/ml â€” varsayÄ±lan 120    */

    /* Zaman sayaÃ§larÄ± */
    uint32_t zero_tick;
    uint32_t span_tick;
    uint32_t total_hours;

    uint32_t crc32;
} PhotoCal_t;

typedef enum {
    ST_BOOT=0, ST_WARMUP, ST_O2_FLUSH, ST_AUTO_ZERO,
    ST_READY, ST_MEASURE, ST_PERIODIC_ZERO,
    ST_CAL_Z, ST_CAL_S, ST_MENU,
    ST_POST_PURGE, ST_FAULT_SHUTDOWN, ST_ERROR
} SysState_t;

typedef enum {
    PS_OK=0, PS_LOW_SIG, PS_SATURATED, PS_FAULT,
    PS_LAMP_WARN, PS_LAMP_REPL, PS_WARMUP,
    PS_OVERLOAD,        /* Âµg/ml > UGML_OVERLOAD                 */
    PS_NO_PRESSURE,     /* REV-B-006: basÄ±nÃ§ sensÃ¶rÃ¼ yok/arÄ±zalÄ± */
    PS_NO_FLOW,         /* REV-B-006: debi sensÃ¶rÃ¼ yok/arÄ±zalÄ±   */
    PS_FLOW_FAULT       /* REV-B-006: debi FLOW_MIN altÄ±nda      */
} PhotoStatus_t;

/* â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•
   FONKSÄ°YON PROTOTÄ°PLERÄ°
â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â• */

/* Ã‡ekirdek hesap */
PhotoResult_t photo_calc(const AdcPkt_t *s, const PhotoCal_t *cal);

/* Kalibrasyon */
bool     photo_zero(PhotoCal_t *cal, uint16_t avg_ref,
                    uint16_t avg_meas, float temp_c);
bool     photo_span_ugml(PhotoCal_t *cal, float ref_ugml, float meas_ugml);
void     photo_update_k(PhotoCal_t *cal, float v0_mV_now);

/* Flash */
bool     photo_cal_save(const PhotoCal_t *cal);
bool     photo_cal_load(PhotoCal_t *cal);
void     photo_cal_default(PhotoCal_t *cal);

/* Ã‡Ä±kÄ±ÅŸlar */
void     photo_dac_set_ugml(float ug_ml);  /* DAC: 0â€“120 Âµg/ml â†’ 0â€“10V    */
void     photo_alarm_set(bool active);

/* UART log */
void     photo_log_header(void);
void     photo_log_csv(const PhotoResult_t *r, const PhotoCal_t *cal);

/* OLED */
void     oled_show_measure(const PhotoResult_t *r, const PhotoCal_t *cal);
void     oled_show_warmup(uint32_t remaining_s);
void     oled_show_o2_flush(uint8_t pct);
void     oled_show_auto_zero(uint8_t pct);
void     oled_show_cal_menu(uint8_t item);
void     oled_show_alarm(const char *msg);
void     oled_show_zero_progress(uint8_t pct);
void     oled_show_span_entry(float ref_ugml);

/* BaÅŸlatma */
void     fotometri_init(void);

#endif /* FOTOMETRI_CORE_CALC_H */


