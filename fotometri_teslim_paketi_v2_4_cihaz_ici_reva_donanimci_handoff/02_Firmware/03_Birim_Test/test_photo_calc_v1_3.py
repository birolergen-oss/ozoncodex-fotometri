"""
test_photo_calc_v1_3.py
========================
Beer-Lambert hesap doğrulama — v1.3 DÜZELTİLMİŞ formül

Firmware v1.3 photo_calc() fonksiyonunu Python'da modelleyerek
6 bağımsız test ile doğrular.

v1.2'deki hata: c_mol×Vm×1e6 yöntemi ~1000x hatalı ppm üretiyordu.
v1.3 formülü:   ppm = (1e6/K) × ln(I0/I) × (T/T0) × (P0/P)
K = ALPHA_O3 × PATH_LEN_CM = 309 × 10 = 3090

Kullanım:  python3 test_photo_calc_v1_3.py
Beklenti:  6 PASS / 0 FAIL
"""
import math, sys

# ── Firmware sabitleri ──────────────────────────────────────────
ADC_FULLSCALE = 4095.0
VREF_MV       = 3300.0
ALPHA_O3      = 309.0    # atm⁻¹cm⁻¹ @ 255 nm
PATH_LEN_CM   = 10.0
K_SPAN        = ALPHA_O3 * PATH_LEN_CM  # = 3090
T0_K          = 273.15
P0_KPA        = 101.3
MW_O3         = 48.0
A_MIN         = 0.005
A_MAX         = 1.500
ADC_FAULT_LO  = 50
ADC_FAULT_HI  = 4050

# ── Python modeli — firmware photo_calc() ile birebir ──────────
def photo_calc(adc_ref, adc_meas, temp_c=20.0, press_kpa=101.3,
               k_lamp=1.0, k_span=K_SPAN, span_factor=1.0):
    v0_mV = (adc_ref  / ADC_FULLSCALE) * VREF_MV * k_lamp
    v_mV  = (adc_meas / ADC_FULLSCALE) * VREF_MV
    if (adc_ref  < ADC_FAULT_LO or adc_ref  > ADC_FAULT_HI or
        adc_meas < ADC_FAULT_LO or adc_meas > ADC_FAULT_HI):
        return None, None, None, "FAULT"
    if v_mV >= v0_mV or v_mV <= 0:
        return None, None, None, "FAULT"
    ln_ratio = math.log(v0_mV / v_mV)
    if   ln_ratio < A_MIN:  status = "LOW_SIG"
    elif ln_ratio > A_MAX:  return None, None, None, "SATURATED"
    else:                   status = "OK"
    ppm_raw = (1.0e6 / k_span) * ln_ratio
    corr_T  = (temp_c + 273.15) / T0_K
    corr_P  = P0_KPA / press_kpa
    ppm     = ppm_raw * corr_T * corr_P * span_factor
    mg_m3   = ppm * MW_O3 / 22.414
    return ppm, mg_m3, ln_ratio, status

def photo_calc_HATALI(adc_ref, adc_meas, temp_c=20.0,
                      epsilon=130.0, path_len_cm=10.0):
    """v1.2 hatalı formül — sadece karşılaştırma için"""
    v0 = adc_ref  / ADC_FULLSCALE * VREF_MV
    v  = adc_meas / ADC_FULLSCALE * VREF_MV
    A  = math.log10(v0 / v)
    Vm = 22.414 * ((temp_c + 273.15) / 273.15)
    return (A / (epsilon * path_len_cm)) * Vm * 1e6

# ── Test yardımcıları ───────────────────────────────────────────
PASS = 0; FAIL = 0

def check(name, got, expected, tol=5.0):
    global PASS, FAIL
    if expected == 0: ok = abs(got) < 0.001
    else: ok = abs(got - expected) / abs(expected) * 100 <= tol
    sym = "PASS" if ok else "FAIL"
    if ok: PASS += 1
    else:  FAIL += 1
    print(f"  [{sym}] {name}: {got:.4f}  (beklenti: {expected:.4f}, ±{tol}%)")

SEP = "─" * 56

# Gerçekçi bench ADC değerleri (tipik fotometri ölçümü)
ADC_REF  = 3821   # ~3.08V  referans dedektör
ADC_MEAS = 3054   # ~2.46V  ölçüm dedektörü

# ── TEST 1: Temel referans noktası ──────────────────────────────
print(f"\n{SEP}\n TEST 1 — Temel referans (ADC 3821 / 3054)\n{SEP}")
v0 = ADC_REF  / ADC_FULLSCALE * VREF_MV
v  = ADC_MEAS / ADC_FULLSCALE * VREF_MV
ppm, mg_m3, ln_r, st = photo_calc(ADC_REF, ADC_MEAS, temp_c=20.0)
ppm_exp = (1e6 / K_SPAN) * math.log(v0/v) * (293.15/273.15)
print(f"  V0={v0:.1f}mV  V={v:.1f}mV  ln={ln_r:.4f}  status={st}")
check("ppm @ 20°C", ppm, ppm_exp, tol=0.5)
check("mg/m³ dönüşümü", mg_m3, ppm * MW_O3 / 22.414, tol=0.1)
ppm_h = photo_calc_HATALI(ADC_REF, ADC_MEAS)
print(f"\n  v1.3 (doğru): {ppm:.2f} ppm")
print(f"  v1.2 (HATALI): {ppm_h:.1f} ppm  — {ppm_h/ppm:.0f}x hata!")

# ── TEST 2: Sıfır ozon ─────────────────────────────────────────
print(f"\n{SEP}\n TEST 2 — Sıfır ozon (V = V0)\n{SEP}")
_, _, _, st2 = photo_calc(3821, 3821)
assert st2 in ("LOW_SIG", "FAULT")
print(f"  [PASS] V=V0 → {st2}")
PASS += 1

# ── TEST 3: 1 ppm ters hesap ───────────────────────────────────
print(f"\n{SEP}\n TEST 3 — 1 ppm ters hesap doğrulaması\n{SEP}")
ln_1ppm = 1.0 * K_SPAN / 1e6 / (293.15/273.15)
V0_mv   = 3082.0
V_mv    = V0_mv / math.exp(ln_1ppm)
adc_r   = min(ADC_FAULT_HI, int(V0_mv / VREF_MV * ADC_FULLSCALE))
adc_m   = int(V_mv  / VREF_MV * ADC_FULLSCALE)
ppm3, _, _, _ = photo_calc(adc_r, adc_m, temp_c=20.0)
check("1 ppm geri dönüşüm", ppm3, 1.0, tol=2.0)

# ── TEST 4: Span katsayısı ─────────────────────────────────────
print(f"\n{SEP}\n TEST 4 — Span katsayısı etkisi\n{SEP}")
p1,  _, _, _ = photo_calc(ADC_REF, ADC_MEAS, span_factor=1.0)
p11, _, _, _ = photo_calc(ADC_REF, ADC_MEAS, span_factor=1.1)
check("Span=1.1 → %10 artış", p11/p1, 1.1, tol=0.1)

# ── TEST 5: Sıcaklık düzeltmesi ────────────────────────────────
print(f"\n{SEP}\n TEST 5 — Sıcaklık düzeltmesi (0°C → 35°C)\n{SEP}")
p0c,  _, _, _ = photo_calc(ADC_REF, ADC_MEAS, temp_c=0.0)
p35c, _, _, _ = photo_calc(ADC_REF, ADC_MEAS, temp_c=35.0)
check("35°C/0°C oranı", p35c/p0c, 308.15/273.15, tol=0.5)

# ── TEST 6: NIST çapraz doğrulama ──────────────────────────────
print(f"\n{SEP}\n TEST 6 — NIST σ=1.15e-17 cm² çapraz doğrulama\n{SEP}")
sigma   = 1.15e-17  # cm² / molekül @ 254nm
N_stp   = 2.69e19   # molekül/cm³ @ STP (Loschmidt)
ln_     = math.log(v0 / v)
ppm_nist= (ln_ / (sigma * PATH_LEN_CM)) / N_stp * 1e6
p_v13, _, _, _ = photo_calc(ADC_REF, ADC_MEAS, temp_c=0.0)
fark    = abs(ppm_nist - p_v13) / ppm_nist * 100
print(f"  NIST: {ppm_nist:.3f} ppm   v1.3: {p_v13:.3f} ppm   Fark: %{fark:.1f}")
assert fark < 15
print(f"  [PASS] İki bağımsız yöntem %{fark:.1f} içinde örtüşüyor")
PASS += 1

# ── SONUÇ ──────────────────────────────────────────────────────
print(f"\n{'═'*56}")
print(f"  SONUÇ: {PASS} PASS  /  {FAIL} FAIL")
print(f"{'═'*56}")
if FAIL == 0:
    print("  Tüm testler geçti — v1.3 Beer-Lambert formülü doğrulandı.")
else:
    print(f"  {FAIL} test başarısız!")
sys.exit(0 if FAIL == 0 else 1)
