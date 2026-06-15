#!/usr/bin/env python3
"""
POP16/Fotometri host testi — v1.3c aktif test
Düzeltilmiş ln + ALPHA_O3 yöntemi ve mg/m³ dönüşümü kontrol edilir.
"""
import math

ALPHA_O3 = 309.0
PATH_LEN_CM = 10.0
K_SPAN = ALPHA_O3 * PATH_LEN_CM
T0_K = 273.15
P0_KPA = 101.3
MW_O3 = 48.0
ADC_FULLSCALE = 4095.0
VREF_MV = 3300.0

def calc(adc_ref, adc_meas, temp_c=20.0, span=1.0, k_lamp=1.0):
    v0 = adc_ref / ADC_FULLSCALE * VREF_MV * k_lamp
    v = adc_meas / ADC_FULLSCALE * VREF_MV
    if v >= v0 or v <= 0:
        return {"status":"FAULT", "ppm":0.0, "mg_m3":0.0, "ln_ratio":0.0}
    ln_ratio = math.log(v0 / v)
    ppm_raw = 1.0e6 / K_SPAN * ln_ratio
    ppm = ppm_raw * ((temp_c + 273.15) / T0_K) * span
    mg_m3 = ppm * MW_O3 / 22.414
    return {"status":"OK", "ppm":ppm, "mg_m3":mg_m3, "ln_ratio":ln_ratio, "v0_mV":v0, "v_mV":v}

# V0=3300mV, V=2640mV örneği: ln(1.25)=0.2231; sonuç yaklaşık 78ppm @20C.
r = calc(4095, int(4095 * 2640 / 3300), temp_c=20.0)
print(r)
assert r["status"] == "OK"
assert 0.222 < r["ln_ratio"] < 0.225
assert 76.0 < r["ppm"] < 80.0
assert 162.0 < r["mg_m3"] < 172.0
assert calc(4095,4095)["status"] == "FAULT"
print("PASS")
