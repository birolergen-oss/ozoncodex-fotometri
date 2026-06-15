/**
 ******************************************************************************
 * fotometri_core_calc.c
 * 254 nm Ozon Fotometri ModÃ¼lÃ¼ â€” Ã‡ekirdek implementasyon
 *
 * REVIZYON v2.7 â€” 2026-06-14
 * GATE A2 KARARI: Birincil Ã§Ä±ktÄ± birimi Âµg/ml olarak deÄŸiÅŸtirildi.
 * GATE A3 KARARI: Optik yol 2.0 mm â†’ 0.6 mm. K_SPAN = 309 Ã— 0.06 = 18.49
 * GATE B1 KARARI (REV-B-006): T/P/debi kompanzasyonu ZORUNLU.
 *   Flash silinmeli! CAL_MAGIC = "O3M7", CAL_VERSION = 0x0007
 *
 * DeÄŸiÅŸen iÅŸlevler:
 *   photo_calc()        : r.ug_ml eklendi (birincil), r.ppm korundu (log)
 *   photo_dac_set_ugml(): YENÄ° â€” DAC 0â€“120 Âµg/ml â†’ 0â€“10V
 *   photo_dac_set()     : KALDIRILDI â€” photo_dac_set_ugml() kullanÄ±n
 *   photo_span_ugml()   : YENÄ° â€” ref_ugml cinsinden span kalibrasyon
 *   photo_log_header()  : ug_ml sÃ¼tunu eklendi, mg_m3 kaldÄ±rÄ±ldÄ±
 *   photo_log_csv()     : ug_ml birincil kolon olarak eklendi
 *   oled_show_measure() : SatÄ±r 1 = Âµg/ml
 *   oled_show_span_entry(): ref_ugml cinsinden
 *   CAL_MAGIC           : "O3ML" â€” eski Flash verisi otomatik geÃ§ersiz
 *   photo_cal_default() : ugml_alarm/ugml_overload baÅŸlatÄ±ldÄ±
 *
 * Korunan:
 *   Beer-Lambert ln formÃ¼lÃ¼ (v1.3 dÃ¼zeltmesi)
 *   T/P dÃ¼zeltme
 *   Lamba yaÅŸlanma (k_lamp)
 *   Flash CRC32
 *   GPIO alarm
 *
 * AR-GE Birimi | v2.3 | 2026-05-17
 ******************************************************************************
 */
#include "fotometri_core_calc.h"
#include <math.h>
#include <string.h>
#include <stdio.h>
#include <stdlib.h>
#include "main.h"
#include "adc.h"
#include "dac.h"
#include "usart.h"
#include "crc.h"
#include "i2c.h"

/* â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•
   Ã‡EKIRDEK HESAP â€” Beer-Lambert v2.3
â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â• */

/**
 * photo_calc() â€” v2.3
 *
 * AdÄ±m 1 : ADC â†’ mV (lamba yaÅŸlanma kompanzasyonu dahil)
 * AdÄ±m 2 : ln(V0/V) â€” Napierian absorbans (O342e yÃ¶ntemi)
 * AdÄ±m 3 : Sinyal kalite ve overload kontrolÃ¼
 * AdÄ±m 4 : Ham ppm = (1e6/K) Ã— ln(V0/V)
 * AdÄ±m 5 : T/P dÃ¼zeltme + span
 * AdÄ±m 6 : ppm â†’ Âµg/ml dÃ¶nÃ¼ÅŸÃ¼mÃ¼ [GATE A2: YENÄ° BÄ°RÄ°NCÄ°L Ã‡IKTI]
 *
 * NOT (v2.3, optik yol 2mm):
 *   K = ALPHA_O3 Ã— 0.2 cm = 309 Ã— 0.2 = 61.8
 *   Bu deÄŸer v1.x'e gÃ¶re Ã§ok kÃ¼Ã§Ã¼k â†’ aynÄ± ADC farkÄ± iÃ§in daha yÃ¼ksek ppm.
 *   Âµg/ml = ppm Ã— 0.002143 (STP'de)
 *   GerÃ§ek deÄŸer prototip bench testle doÄŸrulanmalÄ±dÄ±r.
 */
PhotoResult_t photo_calc(const AdcPkt_t *s, const PhotoCal_t *cal)
{
    PhotoResult_t r = {0};
    r.tick_ms = s->tick_ms;
    r.temp_c  = s->temp_c;
    r.k_lamp  = cal->k_lamp;

    /* AdÄ±m 1 â€” ADC â†’ mV */
    r.v0_mV = ((float)s->adc_ref  / ADC_FULLSCALE) * VREF_MV * cal->k_lamp;
    r.v_mV  = ((float)s->adc_meas / ADC_FULLSCALE) * VREF_MV;

    /* ADC sÄ±nÄ±r kontrol */
    if (s->adc_ref  < ADC_FAULT_LO || s->adc_ref  > ADC_FAULT_HI ||
        s->adc_meas < ADC_FAULT_LO || s->adc_meas > ADC_FAULT_HI) {
        r.status = PS_FAULT;
        return r;
    }

    /* V >= V0 â†’ sinyalsiz veya hata */
    if (r.v_mV >= r.v0_mV || r.v_mV <= 0.0f) {
        r.status = PS_FAULT;
        return r;
    }

    /* AdÄ±m 2 â€” ln(V0/V) */
    r.ln_ratio  = logf(r.v0_mV / r.v_mV);
    r.absorbans = r.ln_ratio;

    /* AdÄ±m 3 â€” Sinyal kalite */
    if (r.ln_ratio < A_MIN)      r.status = PS_LOW_SIG;
    else if (r.ln_ratio > A_MAX) { r.status = PS_SATURATED; return r; }
    else                          r.status = PS_OK;

    if      (cal->k_lamp < K_LAMP_REPLACE) r.status = PS_LAMP_REPL;
    else if (cal->k_lamp < K_LAMP_WARN && r.status == PS_OK)
                                            r.status = PS_LAMP_WARN;

    /* AdÄ±m 4 â€” Ham ppm (O342e formÃ¼lÃ¼)
     * ppm_raw = (1e6 / K) Ã— ln(I0/I)
     * K = cal->k_span = ALPHA_O3 Ã— path_len_cm
     *   = 309 Ã— 0.06 = 18.49 (0.6mm hÃ¼cre)
     */
    float ppm_raw = (1.0e6f / cal->k_span) * r.ln_ratio;

    /* AdÄ±m 5 â€” T/P dÃ¼zeltme + span [GATE B1 â€” REV-B-006 ZORUNLU]
     *
     * BasÄ±nÃ§ ve debi artÄ±k opsiyonel deÄŸildir. SensÃ¶r verisi yoksa
     * veya makul aralÄ±k dÄ±ÅŸÄ±ndaysa PS_NO_PRESSURE / PS_NO_FLOW /
     * PS_FLOW_FAULT durumu set edilir; Ã¶lÃ§Ã¼m devam eder ancak
     * normalize Ã§Ä±ktÄ± (ug_ml_norm) gÃ¼venilmez olarak iÅŸaretlenir.
     */
    r.pressure_kpa = s->pressure_kpa;
    r.flow_ml_min  = s->flow_ml_min;

    float T_K    = s->temp_c + 273.15f;
    float corr_T = T_K / T0_K;

    /* BasÄ±nÃ§ sensÃ¶r doÄŸrulama */
    bool pressure_valid = (s->pressure_kpa >= PRESSURE_MIN_KPA) &&
                          (s->pressure_kpa <= PRESSURE_MAX_KPA);
    float corr_P = pressure_valid
                 ? (P0_KPA / s->pressure_kpa)
                 : 1.0f;  /* sensÃ¶r geÃ§ersizse STP varsay, ama uyar */

    /* Debi sensÃ¶r doÄŸrulama */
    bool flow_valid = (s->flow_ml_min > FLOW_FAULT_ML_MIN) &&
                      (s->flow_ml_min <= FLOW_MAX_ML_MIN);
    bool flow_ok    = flow_valid && (s->flow_ml_min >= FLOW_MIN_ML_MIN);

    r.ppm = ppm_raw * corr_T * corr_P * cal->span_factor;

    /* AdÄ±m 6 â€” ppm â†’ Âµg/ml [GATE A2: BÄ°RÄ°NCÄ°L Ã‡IKTI]
     *
     * Âµg/ml = ppm Ã— M_O3(g/mol) / Vm_STP(L/mol) Ã— 10â»Â³
     *       = ppm Ã— 48.0 / 22.4 Ã— 0.001
     *       = ppm Ã— 0.002143
     *
     * T dÃ¼zeltmeli (cal->temp_zero_c referans alÄ±narak):
     *   Vm_T = 22.4 Ã— (T_K / 273.15)
     *   Âµg/ml_T = ppm Ã— M_O3 / Vm_T Ã— 10â»Â³
     *
     * Terapi cihazÄ± iÃ§inde gaz sÄ±caklÄ±ÄŸÄ± sabit (oda sÄ±caklÄ±ÄŸÄ± ~20-25Â°C)
     * varsayÄ±ldÄ±ÄŸÄ±nda STP yaklaÅŸÄ±mÄ± yeterli; daha hassas Ã¶lÃ§Ã¼m iÃ§in
     * sÄ±caklÄ±k dÃ¼zeltmeli dÃ¶nÃ¼ÅŸÃ¼m aÅŸaÄŸÄ±da yorumda:
     */
    float Vm_T   = O3_MOLAR_VOL_STP * (T_K / 273.15f); /* T dÃ¼zeltmeli */
    r.ug_ml = r.ppm * MW_O3 / Vm_T * 0.001f;           /* ppm â†’ Âµg/ml  */

    /* AdÄ±m 6b â€” Normalize Ã§Ä±ktÄ± [GATE B1 â€” REV-B-006]
     * ug_ml zaten T-dÃ¼zeltmeli; ug_ml_norm ayrÄ±ca P-dÃ¼zeltmeli olup
     * analizÃ¶r seviyesinde (g/Nm3 sÄ±nÄ±fÄ±) referans deÄŸer verir.
     * corr_P zaten r.ppm iÃ§inde uygulandÄ±, bu nedenle ug_ml_norm = ug_ml
     * â€” ancak pressure_valid=false ise bu deÄŸer GÃœVENÄ°LMEZ sayÄ±lÄ±r
     * (PS_NO_PRESSURE durumu ile iÅŸaretlenir).
     */
    r.ug_ml_norm = r.ug_ml;

    /* AdÄ±m 6c â€” BasÄ±nÃ§/debi durum gÃ¼ncellemesi (status Ã¶nceliÄŸi:
     * FAULT/SATURATED > FLOW_FAULT > NO_FLOW > NO_PRESSURE > diÄŸerleri)
     */
    if (r.status == PS_OK || r.status == PS_LOW_SIG ||
        r.status == PS_LAMP_WARN) {
        if (!pressure_valid) {
            r.status = PS_NO_PRESSURE;
        } else if (!flow_valid) {
            r.status = PS_NO_FLOW;
        } else if (!flow_ok) {
            r.status = PS_FLOW_FAULT;
        }
    }

    /* Overload kontrolÃ¼ */
    if (r.ug_ml > cal->ugml_overload && r.status == PS_OK)
        r.status = PS_OVERLOAD;

    return r;
}

/* â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•
   KALÄ°BRASYON
â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â• */

bool photo_zero(PhotoCal_t *cal, uint16_t avg_ref,
                uint16_t avg_meas, float temp_c)
{
    if (avg_ref < 100) return false;

    /* Ä°ki kanal farkÄ± < %0.5 (ozonsuz O2 flush sonrasÄ± beklenen) */
    float diff = (float)abs((int)avg_ref - (int)avg_meas) / (float)avg_ref;
    if (diff > 0.005f) return false;

    cal->v_ref_t0_mV = ((float)avg_ref / ADC_FULLSCALE) * VREF_MV;
    cal->temp_zero_c  = temp_c;
    cal->k_lamp       = 1.0f;
    cal->zero_tick    = HAL_GetTick();
    return photo_cal_save(cal);
}

/**
 * photo_span_ugml() â€” v2.3 GATE A2
 * Span kalibrasyonu Âµg/ml cinsinden referans deÄŸerle yapÄ±lÄ±r.
 * ref_ugml : referans analizÃ¶rden okunan Âµg/ml deÄŸeri
 * meas_ugml: cihazÄ±n Ã¶lÃ§tÃ¼ÄŸÃ¼ Âµg/ml deÄŸeri (photo_calc().ug_ml)
 */
bool photo_span_ugml(PhotoCal_t *cal, float ref_ugml, float meas_ugml)
{
    if (meas_ugml < 0.1f) return false;        /* SÄ±fÄ±ra bÃ¶lme korumasÄ± */
    float sf = ref_ugml / meas_ugml;
    if (sf < SPAN_MIN || sf > SPAN_MAX) return false;
    cal->span_factor = sf;
    cal->span_tick   = HAL_GetTick();
    return photo_cal_save(cal);
}

void photo_update_k(PhotoCal_t *cal, float v0_mV_now)
{
    if (cal->v_ref_t0_mV < 10.0f) return;
    float k = v0_mV_now / cal->v_ref_t0_mV;
    if (k > 1.1f) k = 1.1f;
    if (k < 0.0f) k = 0.0f;
    cal->k_lamp = k;
    photo_cal_save(cal);
}

/* â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•
   FLASH â€” CRC32 + EEPROM emÃ¼lasyon
â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â• */

static uint32_t _crc32(const PhotoCal_t *c)
{
    uint32_t len = (sizeof(PhotoCal_t) - sizeof(uint32_t)) / 4;
    return HAL_CRC_Calculate(&hcrc, (uint32_t *)c, len);
}

bool photo_cal_save(const PhotoCal_t *cal)
{
    PhotoCal_t tmp;
    memcpy(&tmp, cal, sizeof(tmp));
    tmp.magic   = CAL_MAGIC;    /* "O3ML" â€” v2.3 */
    tmp.version = CAL_VERSION;
    tmp.crc32   = _crc32(&tmp);

    HAL_FLASH_Unlock();
    FLASH_EraseInitTypeDef er = {
        .TypeErase = FLASH_TYPEERASE_PAGES,
        .Banks     = FLASH_BANK_1,
        .Page      = 63,
        .NbPages   = 1
    };
    uint32_t err;
    HAL_FLASHEx_Erase(&er, &err);

    uint64_t *src  = (uint64_t *)&tmp;
    uint32_t  addr = 0x0801F800;
    for (uint32_t i = 0; i < sizeof(PhotoCal_t) / 8; i++) {
        HAL_FLASH_Program(FLASH_TYPEPROGRAM_DOUBLEWORD, addr, src[i]);
        addr += 8;
    }
    HAL_FLASH_Lock();
    return true;
}

bool photo_cal_load(PhotoCal_t *cal)
{
    PhotoCal_t tmp;
    memcpy(&tmp, (void *)0x0801F800, sizeof(tmp));
    if (tmp.magic   != CAL_MAGIC)   return false;
    if (tmp.version != CAL_VERSION) return false;
    if (_crc32(&tmp) != tmp.crc32)  return false;
    memcpy(cal, &tmp, sizeof(*cal));
    return true;
}

void photo_cal_default(PhotoCal_t *cal)
{
    memset(cal, 0, sizeof(*cal));
    cal->span_factor    = 1.0f;
    cal->k_lamp         = 1.0f;
    cal->path_len_cm    = PATH_LEN_CM;          /* 0.06 cm = 0.6 mm        */
    cal->k_span         = ALPHA_O3 * PATH_LEN_CM; /* 309 Ã— 0.06 = 18.49   */
    cal->ugml_alarm     = UGML_ALARM;           /* 100 Âµg/ml               */
    cal->ugml_overload  = UGML_OVERLOAD;        /* 120 Âµg/ml               */
    cal->magic       = CAL_MAGIC;
    cal->version     = CAL_VERSION;
    cal->crc32          = _crc32(cal);
}

/* â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•
   DAC â€” 0â€“10V Analog Ã‡Ä±kÄ±ÅŸ [GATE A2: Âµg/ml Ã¶lÃ§eÄŸi]
â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â• */

/**
 * photo_dac_set_ugml() â€” v2.3
 *
 * GATE A2 KARARI: DAC artÄ±k Âµg/ml Ã¶lÃ§eÄŸinde Ã§alÄ±ÅŸÄ±r.
 *   0 Âµg/ml   â†’ 0V    (DAC = 0)
 *   120 Âµg/ml â†’ 10V   (DAC = 4095)
 *
 * Ana kart bu voltajÄ± ADC ile okuyup terapi dozunu yÃ¶netir.
 *
 * Eski: photo_dac_set(ppm) â€” artÄ±k kullanÄ±lmÄ±yor.
 */
void photo_dac_set_ugml(float ug_ml)
{
    if (ug_ml < 0.0f)              ug_ml = 0.0f;
    if (ug_ml > DAC_UGML_MAX)      ug_ml = DAC_UGML_MAX;
    uint32_t dac_val = (uint32_t)((ug_ml / DAC_UGML_MAX) * DAC_FULLSCALE);
    HAL_DAC_SetValue(&hdac1, DAC_CHANNEL_1, DAC_ALIGN_12B_R, dac_val);
}

/* â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•
   ALARM GPIO
â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â• */

void photo_alarm_set(bool active)
{
    /* PB0, aktif-dÃ¼ÅŸÃ¼k, Q1 BSS138 â†’ J1:5 */
    HAL_GPIO_WritePin(ALARM_N_GPIO_Port, ALARM_N_Pin,
                      active ? GPIO_PIN_RESET : GPIO_PIN_SET);
}

/* â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•
   UART CSV LOG [GATE A2: ug_ml sÃ¼tunu eklendi]
â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â• */

static const char *_ps_str[] = {
    "OK","LOW_SIG","DOYMUS","HATA",
    "LAMBA_UY","LAMBA_DEG","ISINMA","OVERLOAD",
    "NO_PRES","NO_FLOW","FLOW_ERR"   /* REV-B-006 */
};

/**
 * UART CSV format v2.3:
 * tick_ms, adc_ref, adc_meas, v0_mV, v_mV, ln_ratio,
 * ug_ml,   ppm,     temp_C,   k,     span,  status
 *
 * ug_ml : BÄ°RÄ°NCÄ°L Ã§Ä±ktÄ± â€” ana kart haberleÅŸme protokolÃ¼ bu sÃ¼tunu okur
 * ppm   : dahili / debug â€” kalibrasyon ve formÃ¼l doÄŸrulama iÃ§in korundu
 */
void photo_log_header(void)
{
    const char *h =
        "tick_ms,adc_ref,adc_meas,v0_mV,v_mV,ln_ratio,"
        "ug_ml,ug_ml_norm,ppm,temp_C,pressure_kPa,flow_mlmin,k,span,status\r\n";
    HAL_UART_Transmit(&huart1, (uint8_t *)h, strlen(h), 100);
}

void photo_log_csv(const PhotoResult_t *r, const PhotoCal_t *cal)
{
    char buf[UART_BUF];
    int len = snprintf(buf, sizeof(buf),
        "%lu,%d,%d,%.1f,%.1f,%.4f,"
        "%.3f,%.3f,%.3f,%.1f,%.1f,%.1f,%.3f,%.3f,%s\r\n",
        (unsigned long)r->tick_ms,
        (int)(r->v0_mV / VREF_MV * ADC_FULLSCALE),
        (int)(r->v_mV  / VREF_MV * ADC_FULLSCALE),
        r->v0_mV, r->v_mV, r->ln_ratio,
        r->ug_ml,           /* BÄ°RÄ°NCÄ°L */
        r->ug_ml_norm,      /* REV-B-006: normalize */
        r->ppm,             /* log/debug */
        r->temp_c,
        r->pressure_kpa,    /* REV-B-006 */
        r->flow_ml_min,     /* REV-B-006 */
        cal->k_lamp, cal->span_factor,
        _ps_str[r->status < 11 ? r->status : 3]
    );
    HAL_UART_Transmit_DMA(&huart1, (uint8_t *)buf, (uint16_t)len);
}

/* â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•
   OLED EKRAN [GATE A2: SatÄ±r 1 = Âµg/ml]
â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â• */

void oled_show_measure(const PhotoResult_t *r, const PhotoCal_t *cal)
{
    /* SatÄ±r 1 (bÃ¼yÃ¼k): O3 Âµg/ml â€” BÄ°RÄ°NCÄ°L Ã‡IKTI
     *   ssd1306_SetCursor(0, 0);
     *   char val[20];
     *   snprintf(val, sizeof(val), "%.1f ug/ml", r->ug_ml);
     *   ssd1306_WriteString(val, Font_11x18, White);
     */

    /* SatÄ±r 2: ppm (referans / debug)
     *   snprintf(val, sizeof(val), "%.0f ppm", r->ppm);
     *   ssd1306_SetCursor(0, 22);
     *   ssd1306_WriteString(val, Font_7x10, White);
     */

    /* SatÄ±r 3: absorbans ve sÄ±caklÄ±k
     *   snprintf(val, sizeof(val), "ln=%.3f T=%.0fC", r->ln_ratio, r->temp_c);
     *   ssd1306_SetCursor(0, 36);
     *   ssd1306_WriteString(val, Font_7x10, White);
     */

    /* SatÄ±r 4: durum ve k faktÃ¶rÃ¼
     *   const char *st = (r->status==PS_OK)       ? "OK"     :
     *                    (r->status==PS_LOW_SIG)   ? "LOW"    :
     *                    (r->status==PS_OVERLOAD)  ? "OVER"   :
     *                    (r->status==PS_LAMP_WARN) ? "L-UY"   : "!!!";
     *   snprintf(val, sizeof(val), "k=%.2f  %s", cal->k_lamp, st);
     *   ssd1306_SetCursor(0, 52);
     *   ssd1306_WriteString(val, Font_7x10, White);
     *   ssd1306_UpdateScreen();
     */
    (void)r; (void)cal;
}

void oled_show_warmup(uint32_t remaining_s)
{
    /* ssd1306_Fill(Black);
       ssd1306_SetCursor(0, 10);
       ssd1306_WriteString("ISINMA...", Font_11x18, White);
       char buf[16];
       snprintf(buf, sizeof(buf), "%lu sn", remaining_s);
       ssd1306_SetCursor(0, 40);
       ssd1306_WriteString(buf, Font_7x10, White);
       ssd1306_UpdateScreen(); */
    (void)remaining_s;
}

void oled_show_o2_flush(uint8_t pct)
{
    /* ssd1306_Fill(Black);
       ssd1306_SetCursor(0, 0);
       ssd1306_WriteString("O2 FLUSH", Font_11x18, White);
       ssd1306_DrawRectangle(0, 40, 127, 54, White);
       ssd1306_FillRectangle(2, 42, 2 + (pct * 124 / 100), 52, White);
       ssd1306_UpdateScreen(); */
    (void)pct;
}

void oled_show_auto_zero(uint8_t pct)
{
    /* ssd1306_Fill(Black);
       ssd1306_SetCursor(0, 0);
       ssd1306_WriteString("AUTO ZERO", Font_11x18, White);
       ssd1306_DrawRectangle(0, 40, 127, 54, White);
       ssd1306_FillRectangle(2, 42, 2 + (pct * 124 / 100), 52, White);
       ssd1306_UpdateScreen(); */
    (void)pct;
}

void oled_show_cal_menu(uint8_t item)
{
    /* item: 0=Zero, 1=Span (Âµg/ml), 2=Ã‡Ä±kÄ±ÅŸ
     * ssd1306_Fill(Black);
     * ssd1306_SetCursor(0, 0);
     * ssd1306_WriteString("KAL MENU", Font_7x10, White);
     * const char *items[] = {"1.Zero Cal","2.Span (ug/ml)","3.Cikis"};
     * for (uint8_t i = 0; i < 3; i++) {
     *     ssd1306_SetCursor(8, 18 + i * 14);
     *     if (i == item) ssd1306_WriteString(">", Font_7x10, White);
     *     ssd1306_SetCursor(16, 18 + i * 14);
     *     ssd1306_WriteString(items[i], Font_7x10, White);
     * }
     * ssd1306_UpdateScreen(); */
    (void)item;
}

void oled_show_alarm(const char *msg)
{
    /* ssd1306_Fill(Black);
       ssd1306_SetCursor(0, 20);
       ssd1306_WriteString("!! ALARM !!", Font_11x18, White);
       ssd1306_SetCursor(0, 46);
       ssd1306_WriteString(msg, Font_7x10, White);
       ssd1306_UpdateScreen(); */
    (void)msg;
}

void oled_show_zero_progress(uint8_t pct)
{
    /* ssd1306_Fill(Black);
       ssd1306_SetCursor(0, 10);
       ssd1306_WriteString("ZERO KAL.", Font_11x18, White);
       ssd1306_DrawRectangle(0, 40, 127, 54, White);
       ssd1306_FillRectangle(2, 42, 2 + (pct * 124 / 100), 52, White);
       char buf[8];
       snprintf(buf, sizeof(buf), "%d%%", pct);
       ssd1306_SetCursor(55, 42);
       ssd1306_WriteString(buf, Font_7x10, White);
       ssd1306_UpdateScreen(); */
    (void)pct;
}

void oled_show_span_entry(float ref_ugml)
{
    /* Span kalibrasyonu artÄ±k Âµg/ml cinsinden.
     * ssd1306_Fill(Black);
     * ssd1306_SetCursor(0, 0);
     * ssd1306_WriteString("SPAN KAL.", Font_11x18, White);
     * ssd1306_SetCursor(0, 24);
     * ssd1306_WriteString("Ref.(ug/ml):", Font_7x10, White);
     * char buf[12];
     * snprintf(buf, sizeof(buf), "%.1f", ref_ugml);
     * ssd1306_SetCursor(20, 40);
     * ssd1306_WriteString(buf, Font_11x18, White);
     * ssd1306_UpdateScreen(); */
    (void)ref_ugml;
}


