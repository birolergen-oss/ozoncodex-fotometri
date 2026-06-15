/**
 * test_fotometri_core_v2_3.c
 * Gate A2 kararÄ± doÄŸrulama testleri
 * - ug_ml birincil Ã§Ä±ktÄ±
 * - ppm dahili log deÄŸeri
 * - DAC Ã¶lÃ§eÄŸi 0-120 Âµg/ml
 * - span kalibrasyonu Âµg/ml cinsinden
 * - PS_OVERLOAD durumu
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <stdbool.h>
#include <stdint.h>

/* â”€â”€ Stub HAL â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€ */
typedef int HAL_StatusTypeDef;
#define HAL_OK 0
typedef struct { int x; } DAC_HandleTypeDef;
typedef struct { int x; } UART_HandleTypeDef;
typedef struct { int x; } CRC_HandleTypeDef;
typedef struct { int TypeErase,Banks,Page,NbPages; } FLASH_EraseInitTypeDef;
#define FLASH_TYPEERASE_PAGES 0
#define FLASH_BANK_1 1
#define FLASH_TYPEPROGRAM_DOUBLEWORD 0
typedef struct { int IDR; } GPIO_TypeDef;
#define GPIO_PIN_0 1
#define GPIO_PIN_RESET 0
#define GPIO_PIN_SET 1
#define DAC_CHANNEL_1 1
#define DAC_ALIGN_12B_R 1
DAC_HandleTypeDef hdac1;
UART_HandleTypeDef huart1;
CRC_HandleTypeDef hcrc;
GPIO_TypeDef _gpiob;
GPIO_TypeDef *GPIOB = &_gpiob;
#define ALARM_N_GPIO_Port GPIOB
#define ALARM_N_Pin GPIO_PIN_0

static uint32_t g_tick = 0;
static uint32_t g_dac_val = 0;
static float    g_dac_ugml_written = -1.0f;
static uint8_t  g_uart_buf[256];
static int      g_uart_len = 0;
static uint8_t  g_flash[512];

uint32_t HAL_GetTick(void)               { return g_tick; }
HAL_StatusTypeDef HAL_DAC_SetValue(DAC_HandleTypeDef*h,uint32_t c,uint32_t a,uint32_t v) {
    (void)h;(void)c;(void)a; g_dac_val=v; return 0;
}
HAL_StatusTypeDef HAL_UART_Transmit(UART_HandleTypeDef*h,uint8_t*d,uint16_t s,uint32_t t){
    (void)h;(void)t;
    if(s<sizeof(g_uart_buf)){memcpy(g_uart_buf,d,s);g_uart_len=s;g_uart_buf[s]=0;}
    return 0;
}
HAL_StatusTypeDef HAL_UART_Transmit_DMA(UART_HandleTypeDef*h,uint8_t*d,uint16_t s){
    return HAL_UART_Transmit(h,d,s,0);
}
uint32_t HAL_CRC_Calculate(CRC_HandleTypeDef*h,uint32_t*d,uint32_t l){
    (void)h; uint32_t r=0xDEAD;
    for(uint32_t i=0;i<l;i++) r^=d[i];
    return r;
}
HAL_StatusTypeDef HAL_FLASH_Unlock(void){return 0;}
HAL_StatusTypeDef HAL_FLASH_Lock(void){return 0;}
HAL_StatusTypeDef HAL_FLASHEx_Erase(FLASH_EraseInitTypeDef*e,uint32_t*err){
    (void)e;(void)err;memset(g_flash,0xFF,sizeof(g_flash));return 0;
}
HAL_StatusTypeDef HAL_FLASH_Program(uint32_t t,uint32_t a,uint64_t d){
    (void)t; uint32_t off=a-0x0801F800;
    if(off+8<=sizeof(g_flash)) memcpy(g_flash+off,&d,8);
    return 0;
}
void HAL_GPIO_WritePin(GPIO_TypeDef*p,uint16_t n,int s){(void)p;(void)n;(void)s;}

/* Flash stub â€” cal_load iÃ§in */
void* memcpy_flash(void*dst,const void*src,size_t n){return memcpy(dst,src,n);}
#define FLASH_BASE_ADDR 0x0801F800UL

/* fotometri_core_calc.h/c stub iÃ§in include dÃ¼zeltme */
#include "fotometri_core_calc.h"

/* â”€â”€ 0x0801F800 â†’ g_flash stub â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€ */
#undef  HAL_FLASH_Program
#define HAL_FLASH_Program(t,a,d) _flash_write(a,d)
static void _flash_write(uint32_t a,uint64_t d){
    uint32_t off=a-0x0801F800; if(off+8<=sizeof(g_flash)) memcpy(g_flash+off,&d,8);
}

/* â”€â”€ Test yardÄ±mcÄ±larÄ± â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€ */
static int _pass=0, _fail=0;

#define CHECK(name, cond) do { \
    if(cond){ _pass++; printf("  [PASS] %s\n",name); } \
    else { _fail++; printf("  [FAIL] %s\n",name); } \
} while(0)

#define CHECK_NEAR(name, got, exp, tol) \
    CHECK(name, fabsf((float)(got)-(float)(exp)) <= (float)(tol))

/* â”€â”€ YardÄ±mcÄ±: ADC deÄŸerini mV'dan hesapla â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€ */
static uint16_t mv_to_adc(float mv) {
    return (uint16_t)(mv / 3300.0f * 4095.0f);
}

/* â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â• */

int main(void)
{
    printf("\n%s\n", "â•â•â•â• Gate A2 Birim Testleri v2.3 â•â•â•â•");

    PhotoCal_t cal;
    photo_cal_default(&cal);

    /* â”€â”€ T01: VarsayÄ±lan kalibrasyon deÄŸerleri â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€ */
    printf("\nâ”€â”€ T01: VarsayÄ±lan kalibrasyon â”€â”€\n");
    CHECK("k_span = 18.49 (0.6mm hÃ¼cre)", fabsf(cal.k_span - 18.49f) < 0.1f);
    CHECK("path_len_cm = 0.06", fabsf(cal.path_len_cm - 0.06f) < 0.001f);
    CHECK("ugml_alarm = 100", fabsf(cal.ugml_alarm - 100.0f) < 0.01f);
    CHECK("ugml_overload = 120", fabsf(cal.ugml_overload - 120.0f) < 0.01f);
    CHECK("span_factor = 1.0", fabsf(cal.span_factor - 1.0f) < 0.001f);
    CHECK("CAL_MAGIC = O3M7", cal.magic == CAL_MAGIC);

    /* â”€â”€ T02: photo_calc() birincil Ã§Ä±ktÄ± ug_ml â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€ */
    printf("\nâ”€â”€ T02: ug_ml birincil Ã§Ä±ktÄ± â”€â”€\n");
    /* V0=3082mV (I0), V=2900mV (I) â€” dÃ¼ÅŸÃ¼k absorbans */
    AdcPkt_t s = {
        .adc_ref       = mv_to_adc(3082.0f),
        .adc_meas      = mv_to_adc(2900.0f),
        .temp_c        = 20.0f,
        .pressure_kpa  = 101.3f,   /* REV-B-006: geÃ§erli basÄ±nÃ§ */
        .flow_ml_min   = 250.0f,   /* REV-B-006: geÃ§erli debi   */
        .tick_ms       = 1000
    };
    PhotoResult_t r = photo_calc(&s, &cal);

    printf("  ln_ratio=%.4f ppm=%.3f ug_ml=%.4f status=%d\n",
           r.ln_ratio, r.ppm, r.ug_ml, r.status);

    CHECK("status OK", r.status == PS_OK);
    CHECK("ug_ml > 0", r.ug_ml > 0.0f);
    CHECK("ppm > 0 (log amaÃ§lÄ± korundu)", r.ppm > 0.0f);
    /* ppm â†’ ug_ml tutarlÄ±lÄ±k kontrolÃ¼ (STP'de ~0.002143 Ã§arpanÄ±) */
    float expected_ugml = r.ppm * 48.0f / (22.4f * (293.15f/273.15f)) * 0.001f;
    CHECK_NEAR("ug_ml = ppm Ã— dÃ¶nÃ¼ÅŸÃ¼m faktÃ¶rÃ¼", r.ug_ml, expected_ugml, expected_ugml*0.01f);

    /* â”€â”€ T03: DAC Ã¶lÃ§eÄŸi Âµg/ml â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€ */
    printf("\nâ”€â”€ T03: DAC Ã¶lÃ§eÄŸi 0-120 Âµg/ml â†’ 0-10V â”€â”€\n");
    photo_dac_set_ugml(0.0f);
    CHECK("0 Âµg/ml â†’ DAC=0", g_dac_val == 0);

    photo_dac_set_ugml(60.0f);
    uint32_t dac_60 = (uint32_t)(60.0f / 120.0f * 4095.0f);
    CHECK_NEAR("60 Âµg/ml â†’ DACâ‰ˆ2047", (float)g_dac_val, (float)dac_60, 2.0f);

    photo_dac_set_ugml(120.0f);
    CHECK("120 Âµg/ml â†’ DAC=4095", g_dac_val == 4095);

    photo_dac_set_ugml(150.0f);   /* Ã¼st sÄ±nÄ±r aÅŸÄ±mÄ± */
    CHECK("150 Âµg/ml â†’ klamp â†’ DAC=4095", g_dac_val == 4095);

    photo_dac_set_ugml(-5.0f);    /* alt sÄ±nÄ±r aÅŸÄ±mÄ± */
    CHECK("-5 Âµg/ml â†’ klamp â†’ DAC=0", g_dac_val == 0);

    /* â”€â”€ T04: PS_OVERLOAD durumu â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€ */
    printf("\nâ”€â”€ T04: PS_OVERLOAD (ug_ml > 120) â”€â”€\n");
    /* YÃ¼ksek ozon: V Ã§ok dÃ¼ÅŸÃ¼k absorbans versin */
    AdcPkt_t s_high = {
        .adc_ref      = mv_to_adc(3000.0f),
        .adc_meas     = mv_to_adc(100.0f),  /* Ã§ok dÃ¼ÅŸÃ¼k â†’ yÃ¼ksek absorbans */
        .temp_c       = 20.0f,
        .pressure_kpa = 101.3f,
        .flow_ml_min  = 250.0f,
        .tick_ms      = 2000
    };
    PhotoResult_t r_high = photo_calc(&s_high, &cal);
    printf("  ln_ratio=%.3f ug_ml=%.1f status=%d\n",
           r_high.ln_ratio, r_high.ug_ml, r_high.status);
    /* YÃ¼ksek absorbans â†’ ya SATURATED ya OVERLOAD */
    CHECK("yÃ¼ksek konsantrasyon â†’ SATURATED veya OVERLOAD",
          r_high.status == PS_SATURATED || r_high.status == PS_OVERLOAD);

    /* â”€â”€ T05: photo_span_ugml() â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€ */
    printf("\nâ”€â”€ T05: Span kalibrasyonu Âµg/ml cinsinden â”€â”€\n");
    float ref_ugml  = 50.0f;
    float meas_ugml = 48.0f;   /* %4 hata â€” kabul edilebilir */
    bool span_ok = photo_span_ugml(&cal, ref_ugml, meas_ugml);
    CHECK("span_ugml kabul edildi", span_ok);
    float expected_sf = ref_ugml / meas_ugml;  /* â‰ˆ 1.042 */
    CHECK_NEAR("span_factor = ref/meas", cal.span_factor, expected_sf, 0.001f);

    /* Reddedilmesi gereken: fark Ã§ok bÃ¼yÃ¼k */
    bool span_rej = photo_span_ugml(&cal, 50.0f, 30.0f);  /* %67 fark */
    CHECK("aÅŸÄ±rÄ± fark â†’ span reddedildi", !span_rej);
    photo_cal_default(&cal);  /* sÄ±fÄ±rla */

    /* â”€â”€ T06: UART log formatÄ± ug_ml iÃ§eriyor mu â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€ */
    printf("\nâ”€â”€ T06: UART log formatÄ± â”€â”€\n");
    photo_log_header();
    char hdr[256]; memcpy(hdr, g_uart_buf, g_uart_len); hdr[g_uart_len]=0;
    printf("  Header: %s", hdr);
    CHECK("header 'ug_ml' iÃ§eriyor", strstr(hdr, "ug_ml") != NULL);
    CHECK("header 'ppm' iÃ§eriyor (log amaÃ§lÄ±)", strstr(hdr, "ppm") != NULL);
    /* mg_m3 kaldÄ±rÄ±ldÄ± */
    CHECK("header 'mg_m3' iÃ§ermiyor", strstr(hdr, "mg_m3") == NULL);

    photo_log_csv(&r, &cal);
    char csv[256]; memcpy(csv, g_uart_buf, g_uart_len); csv[g_uart_len]=0;
    printf("  CSV:    %s", csv);
    /* CSV'de ug_ml deÄŸeri var mÄ± (sayÄ±sal deÄŸer olarak) */
    CHECK("CSV satÄ±rÄ± Ã¼retildi", g_uart_len > 10);

    /* â”€â”€ T07: Zero kalibrasyonu hÃ¢lÃ¢ Ã§alÄ±ÅŸÄ±yor mu â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€ */
    printf("\nâ”€â”€ T07: Zero kalibrasyon â”€â”€\n");
    uint16_t avg_ref  = mv_to_adc(3082.0f);
    uint16_t avg_meas = mv_to_adc(3082.0f * 0.997f);  /* %0.3 fark < %0.5 */
    bool zero_ok = photo_zero(&cal, avg_ref, avg_meas, 22.0f);
    CHECK("zero kabul edildi", zero_ok);
    CHECK("v_ref_t0_mV gÃ¼ncellendi", cal.v_ref_t0_mV > 0.0f);
    CHECK("k_lamp = 1.0 (zero sonrasÄ±)", fabsf(cal.k_lamp - 1.0f) < 0.001f);

    /* â”€â”€ T08: PPM_TO_UGML / UGML_TO_PPM makro tutarlÄ±lÄ±ÄŸÄ± â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€ */
    printf("\nâ”€â”€ T08: Birim dÃ¶nÃ¼ÅŸÃ¼m makrolarÄ± â”€â”€\n");
    float ppm_test   = 100.0f;
    float ugml_test  = PPM_TO_UGML(ppm_test);
    float ppm_back   = UGML_TO_PPM(ugml_test);
    printf("  100 ppm â†’ %.4f Âµg/ml â†’ %.2f ppm\n", ugml_test, ppm_back);
    CHECK_NEAR("PPMâ†’UGMLâ†’PPM ters Ã§evrim", ppm_back, ppm_test, 0.01f);
    /* 1 ppm O3 @ STP â‰ˆ 0.2143 Âµg/ml */
    CHECK_NEAR("1 ppm = 0.002143 Âµg/ml (fiziksel)", PPM_TO_UGML(1.0f), 0.002143f, 0.0001f);

    /* â”€â”€ T09: BasÄ±nÃ§ sensÃ¶rÃ¼ yok/arÄ±zalÄ± [GATE B1 â€” REV-B-006] â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€ */
    printf("\nâ”€â”€ T09: BasÄ±nÃ§ sensÃ¶rÃ¼ eksik â†’ PS_NO_PRESSURE â”€â”€\n");
    AdcPkt_t s_nopress = {
        .adc_ref      = mv_to_adc(3082.0f),
        .adc_meas     = mv_to_adc(2900.0f),
        .temp_c       = 20.0f,
        .pressure_kpa = 0.0f,
        .flow_ml_min  = 250.0f,
        .tick_ms      = 3000
    };
    PhotoResult_t r_nopress = photo_calc(&s_nopress, &cal);
    printf("  status=%d (PS_NO_PRESSURE=%d)\n", r_nopress.status, PS_NO_PRESSURE);
    CHECK("basÄ±nÃ§=0 â†’ PS_NO_PRESSURE", r_nopress.status == PS_NO_PRESSURE);
    CHECK("ug_ml hesabÄ± devam ediyor", r_nopress.ug_ml > 0.0f);

    /* â”€â”€ T10: BasÄ±nÃ§ sensÃ¶rÃ¼ aralÄ±k dÄ±ÅŸÄ± (arÄ±za) â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€ */
    printf("\nâ”€â”€ T10: BasÄ±nÃ§ aralÄ±k dÄ±ÅŸÄ± (200 kPa) â†’ PS_NO_PRESSURE â”€â”€\n");
    AdcPkt_t s_badpress = {
        .adc_ref      = mv_to_adc(3082.0f),
        .adc_meas     = mv_to_adc(2900.0f),
        .temp_c       = 20.0f,
        .pressure_kpa = 200.0f,
        .flow_ml_min  = 250.0f,
        .tick_ms      = 3100
    };
    PhotoResult_t r_badpress = photo_calc(&s_badpress, &cal);
    CHECK("basÄ±nÃ§=200kPa â†’ PS_NO_PRESSURE", r_badpress.status == PS_NO_PRESSURE);

    /* â”€â”€ T11: Debi sensÃ¶rÃ¼ yok/arÄ±zalÄ± [GATE B1 â€” REV-B-006] â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€ */
    printf("\nâ”€â”€ T11: Debi sensÃ¶rÃ¼ eksik â†’ PS_NO_FLOW â”€â”€\n");
    AdcPkt_t s_noflow = {
        .adc_ref      = mv_to_adc(3082.0f),
        .adc_meas     = mv_to_adc(2900.0f),
        .temp_c       = 20.0f,
        .pressure_kpa = 101.3f,
        .flow_ml_min  = 0.0f,
        .tick_ms      = 3200
    };
    PhotoResult_t r_noflow = photo_calc(&s_noflow, &cal);
    printf("  status=%d (PS_NO_FLOW=%d)\n", r_noflow.status, PS_NO_FLOW);
    CHECK("debi=0 â†’ PS_NO_FLOW", r_noflow.status == PS_NO_FLOW);

    /* â”€â”€ T12: Debi dÃ¼ÅŸÃ¼k (FLOW_MIN altÄ±) â†’ PS_FLOW_FAULT â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€ */
    printf("\nâ”€â”€ T12: Debi dÃ¼ÅŸÃ¼k (30 mL/dak) â†’ PS_FLOW_FAULT â”€â”€\n");
    AdcPkt_t s_lowflow = {
        .adc_ref      = mv_to_adc(3082.0f),
        .adc_meas     = mv_to_adc(2900.0f),
        .temp_c       = 20.0f,
        .pressure_kpa = 101.3f,
        .flow_ml_min  = 30.0f,
        .tick_ms      = 3300
    };
    PhotoResult_t r_lowflow = photo_calc(&s_lowflow, &cal);
    printf("  status=%d (PS_FLOW_FAULT=%d)\n", r_lowflow.status, PS_FLOW_FAULT);
    CHECK("debi=30mL/dak â†’ PS_FLOW_FAULT", r_lowflow.status == PS_FLOW_FAULT);

    /* â”€â”€ T13: Normalize Ã§Ä±ktÄ± ug_ml_norm tutarlÄ±lÄ±ÄŸÄ± â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€ */
    printf("\nâ”€â”€ T13: ug_ml_norm â€” geÃ§erli T/P ile ug_ml'e eÅŸit â”€â”€\n");
    CHECK_NEAR("ug_ml_norm == ug_ml (geÃ§erli sensÃ¶rlerle)",
               r.ug_ml_norm, r.ug_ml, 0.0001f);

    /* â”€â”€ T14: TÃ¼m sensÃ¶rler nominal â†’ PS_OK (regresyon) â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€ */
    printf("\nâ”€â”€ T14: Nominal koÅŸullarda PS_OK korunuyor â”€â”€\n");
    CHECK("T02 senaryosu hÃ¢lÃ¢ PS_OK", r.status == PS_OK);

    /* â”€â”€ SONUÃ‡ â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€ */
    printf("\n%s\n", "â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•");
    printf("  GATE A2 TEST SONUCU: %d PASS / %d FAIL\n", _pass, _fail);
    printf("%s\n\n", "â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•â•");

    return (_fail == 0) ? 0 : 1;
}


