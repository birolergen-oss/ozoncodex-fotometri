#include "therapy_photometry_v2.h"
#include <math.h>
#include <string.h>

static PhotoConfigV2_t g_cfg;
static PhotoTelemetryV2_t g_t;
static uint32_t state_ms = 0;
static uint32_t since_zero_ms = 0;

/* Hardware abstraction hooks - platform code must implement these */
extern void valve_sample_set(bool on);
extern void valve_zero_set(bool on);
extern void valve_purge_set(bool on);
extern void uv_source_set(bool on);
extern bool flow_is_ok(float *flow_lpm);
extern bool read_adc_mv(float *ref_mv, float *meas_mv, float *temp_c);
extern float calc_o3_ppm_from_mv(float ref_mv, float meas_mv, float temp_c);
extern float calc_absorbance_from_mv(float ref_mv, float meas_mv);

static void enter_state(PhotoStateV2_t s) {
    g_t.state = s;
    state_ms = 0;
}

static void all_valves_off(void) {
    valve_sample_set(false);
    valve_zero_set(false);
    valve_purge_set(false);
}

static void fault(PhotoFaultV2_t f) {
    g_t.fault = f;
    g_t.ready = false;
    g_t.o3_enable_safe = false;
    uv_source_set(false);
    all_valves_off();
    enter_state(PH_FAULT_SAFE_SHUTDOWN);
}

void photo_v2_init(const PhotoConfigV2_t *cfg) {
    memset(&g_t, 0, sizeof(g_t));
    g_cfg = *cfg;
    g_t.state = PH_BOOT_SELF_TEST;
    g_t.fault = PH_FAULT_NONE;
    g_t.ready = false;
    g_t.o3_enable_safe = false;
}

void photo_v2_tick_100ms(bool treatment_active, bool zero_req, bool service_span_req) {
    float ref_mv=0, meas_mv=0, temp_c=25, flow=0;
    state_ms += 100;
    since_zero_ms += 100;

    bool adc_ok = read_adc_mv(&ref_mv, &meas_mv, &temp_c);
    bool flow_ok = flow_is_ok(&flow);
    g_t.ref_mv = ref_mv; g_t.meas_mv = meas_mv; g_t.temp_c = temp_c; g_t.flow_lpm = flow;

    if (!adc_ok) { fault(PH_FAULT_ADC); return; }

    switch (g_t.state) {
    case PH_BOOT_SELF_TEST:
        all_valves_off();
        uv_source_set(true);
        g_t.o3_enable_safe = false;
        enter_state(PH_WARMUP);
        break;

    case PH_WARMUP:
        if (state_ms >= g_cfg.warmup_ms) enter_state(PH_AUTO_ZERO_PURGE);
        break;

    case PH_AUTO_ZERO_PURGE:
        valve_sample_set(false);
        valve_zero_set(true);
        valve_purge_set(true);
        g_t.o3_enable_safe = false;
        if (!flow_ok) { fault(PH_FAULT_FLOW_LOW); return; }
        if (state_ms >= g_cfg.zero_purge_ms) enter_state(PH_I0_CAPTURE);
        break;

    case PH_I0_CAPTURE:
        g_t.absorbance = calc_absorbance_from_mv(ref_mv, meas_mv);
        if (fabsf(g_t.absorbance) > g_cfg.zero_abs_max) { fault(PH_FAULT_ZERO_FAILED); return; }
        since_zero_ms = 0;
        valve_zero_set(false);
        valve_purge_set(false);
        enter_state(PH_READY);
        break;

    case PH_READY:
        g_t.ready = true;
        g_t.o3_enable_safe = true;
        if (service_span_req) { enter_state(PH_SERVICE_SPAN_CAL); break; }
        if (zero_req || since_zero_ms >= g_cfg.periodic_zero_interval_ms) { enter_state(PH_PERIODIC_ZERO_CHECK); break; }
        if (treatment_active) enter_state(PH_MEASURE_O3);
        break;

    case PH_MEASURE_O3:
        valve_sample_set(true);
        valve_zero_set(false);
        valve_purge_set(false);
        if (!flow_ok) { fault(PH_FAULT_FLOW_LOW); return; }
        g_t.ppm = calc_o3_ppm_from_mv(ref_mv, meas_mv, temp_c);
        g_t.ug_ml = g_t.ppm * 2.14f; /* 1 ppm O3 approx 2.14 mg/m3 = 2.14 ug/L; adapt to therapy display separately */
        g_t.absorbance = calc_absorbance_from_mv(ref_mv, meas_mv);
        g_t.o3_enable_safe = true;
        if (!treatment_active) enter_state(PH_POST_TREATMENT_PURGE);
        if (zero_req || since_zero_ms >= g_cfg.periodic_zero_interval_ms) enter_state(PH_PERIODIC_ZERO_CHECK);
        break;

    case PH_PERIODIC_ZERO_CHECK:
        valve_sample_set(false);
        valve_zero_set(true);
        valve_purge_set(true);
        g_t.o3_enable_safe = false;
        if (!flow_ok) { fault(PH_FAULT_FLOW_LOW); return; }
        if (state_ms >= g_cfg.zero_purge_ms) enter_state(PH_I0_CAPTURE);
        break;

    case PH_POST_TREATMENT_PURGE:
        valve_sample_set(false);
        valve_zero_set(true);
        valve_purge_set(true);
        g_t.o3_enable_safe = false;
        if (state_ms >= g_cfg.post_purge_ms) enter_state(PH_READY);
        break;

    case PH_SERVICE_SPAN_CAL:
        g_t.o3_enable_safe = false;
        /* Service UI must apply certified reference gas or validated reference analyzer. */
        if (!service_span_req) enter_state(PH_READY);
        break;

    case PH_FAULT_SAFE_SHUTDOWN:
    default:
        all_valves_off();
        uv_source_set(false);
        g_t.ready = false;
        g_t.o3_enable_safe = false;
        break;
    }
}

PhotoTelemetryV2_t photo_v2_get_telemetry(void) { return g_t; }
