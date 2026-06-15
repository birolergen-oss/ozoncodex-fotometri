#ifndef THERAPY_PHOTOMETRY_V2_H
#define THERAPY_PHOTOMETRY_V2_H

#include <stdint.h>
#include <stdbool.h>

typedef enum {
    PH_BOOT_SELF_TEST = 0,
    PH_WARMUP,
    PH_AUTO_ZERO_PURGE,
    PH_I0_CAPTURE,
    PH_READY,
    PH_MEASURE_O3,
    PH_PERIODIC_ZERO_CHECK,
    PH_POST_TREATMENT_PURGE,
    PH_SERVICE_SPAN_CAL,
    PH_FAULT_SAFE_SHUTDOWN
} PhotoStateV2_t;

typedef enum {
    PH_FAULT_NONE = 0,
    PH_FAULT_UV_WEAK,
    PH_FAULT_REF_SATURATED,
    PH_FAULT_MEAS_SATURATED,
    PH_FAULT_FLOW_LOW,
    PH_FAULT_ZERO_FAILED,
    PH_FAULT_DRIFT_LIMIT,
    PH_FAULT_VALVE,
    PH_FAULT_ADC
} PhotoFaultV2_t;

typedef struct {
    float ppm;
    float ug_ml;
    float absorbance;
    float ref_mv;
    float meas_mv;
    float flow_lpm;
    float temp_c;
    PhotoStateV2_t state;
    PhotoFaultV2_t fault;
    bool ready;
    bool o3_enable_safe;
} PhotoTelemetryV2_t;

typedef struct {
    uint32_t warmup_ms;
    uint32_t zero_purge_ms;
    uint32_t post_purge_ms;
    uint32_t periodic_zero_interval_ms;
    float zero_abs_max;
    float flow_min_lpm;
    float flow_max_lpm;
    float drift_abs_limit;
} PhotoConfigV2_t;

void photo_v2_init(const PhotoConfigV2_t *cfg);
void photo_v2_tick_100ms(bool treatment_active, bool zero_req, bool service_span_req);
PhotoTelemetryV2_t photo_v2_get_telemetry(void);

#endif
