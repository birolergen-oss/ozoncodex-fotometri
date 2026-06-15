#include "photo_calc_core.h"
#include <stdio.h>
int main(void){
    PhotoCal_t cal={.span_factor=1.0f,.k_lamp=1.0f,.k_span=K_SPAN};
    AdcPkt_t s={.adc_ref=3300,.adc_meas=2640,.temp_c=20.0f,.tick_ms=1};
    PhotoResult_t r=photo_calc_core(&s,&cal);
    printf("ln=%.6f ppm=%.3f mg_m3=%.3f status=%u\n", r.ln_ratio,r.ppm,r.mg_m3,r.status);
    if(r.ppm < 70.0f || r.ppm > 80.0f) return 1;
    if(r.mg_m3 < 140.0f || r.mg_m3 > 170.0f) return 2;
    return 0;
}
