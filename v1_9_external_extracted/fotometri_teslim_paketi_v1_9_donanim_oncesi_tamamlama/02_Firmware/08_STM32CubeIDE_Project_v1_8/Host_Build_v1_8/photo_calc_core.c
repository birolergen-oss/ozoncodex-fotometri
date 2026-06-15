#include "photo_calc_core.h"
#include <math.h>
PhotoResult_t photo_calc_core(const AdcPkt_t *s, const PhotoCal_t *cal){
    PhotoResult_t r={0};
    r.v0_mV=((float)s->adc_ref/ADC_FULLSCALE)*VREF_MV*cal->k_lamp;
    r.v_mV=((float)s->adc_meas/ADC_FULLSCALE)*VREF_MV;
    if(s->adc_ref<50 || s->adc_ref>4050 || s->adc_meas<50 || s->adc_meas>4050 || r.v_mV>=r.v0_mV || r.v_mV<=0.0f){r.status=3;return r;}
    r.ln_ratio=logf(r.v0_mV/r.v_mV);
    if(r.ln_ratio<0.005f) r.status=1; else if(r.ln_ratio>1.5f){r.status=2; return r;} else r.status=0;
    float ppm_raw=(1.0e6f/cal->k_span)*r.ln_ratio;
    float T_K=s->temp_c+273.15f;
    r.ppm=ppm_raw*(T_K/T0_K)*cal->span_factor;
    r.mg_m3=r.ppm*MW_O3/22.414f;
    return r;
}
