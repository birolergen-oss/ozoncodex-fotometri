#ifndef PHOTO_CALC_CORE_H
#define PHOTO_CALC_CORE_H
#include <stdint.h>
#define ALPHA_O3 309.0f
#define PATH_LEN_CM 10.0f
#define K_SPAN (ALPHA_O3 * PATH_LEN_CM)
#define ADC_FULLSCALE 4095.0f
#define VREF_MV 3300.0f
#define T0_K 273.15f
#define MW_O3 48.0f
typedef struct { uint16_t adc_ref, adc_meas; float temp_c; uint32_t tick_ms; } AdcPkt_t;
typedef struct { float span_factor, k_lamp, k_span; } PhotoCal_t;
typedef struct { float ppm, mg_m3, ln_ratio, v0_mV, v_mV; unsigned status; } PhotoResult_t;
PhotoResult_t photo_calc_core(const AdcPkt_t *s, const PhotoCal_t *cal);
#endif
