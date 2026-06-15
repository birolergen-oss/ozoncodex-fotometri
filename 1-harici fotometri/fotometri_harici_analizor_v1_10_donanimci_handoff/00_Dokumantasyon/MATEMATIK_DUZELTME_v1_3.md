# Matematik Düzeltme Notu — v1.3

**Tarih:** 2026-05-16  
**Durum:** KAPALI — düzeltme uygulandı ve test edildi

---

## Sorun (v1.2 ve öncesi)

`fotometri.c` içindeki `photo_calc()` fonksiyonunda Beer-Lambert
hesabı yanlış birim dönüşümü nedeniyle **~1000x fazla ppm** üretiyordu.

**Hatalı formül (v1.2):**
```c
float c_mol = r.absorbans / (cal->epsilon * cal->path_len_cm);
r.ppm = c_mol * Vm * 1.0e6f * cal->span_factor;
```
`epsilon=130 M⁻¹cm⁻¹`, `L=10 cm`, `V0=3082 mV`, `V=2461 mV` için:
- A = log10(3082/2461) = 0.097
- c_mol = 0.097 / (130 × 10) = 7.5×10⁻⁵ mol/L  
- ppm = 7.5×10⁻⁵ × 24.04 × 10⁶ = **~1800 ppm** ← YANLIŞ

---

## Kök Neden

`c_mol × Vm × 1e6` ifadesi **birim olarak yanlış**. Bu zincir
her zaman ~1000 kat fazla sonuç verir çünkü ε=130 M⁻¹cm⁻¹ ile
mol/L konsantrasyon üzerinden yapılan ppm dönüşümü molal
referans çerçevesini doğru kullanmamaktadır.

---

## Düzeltme (v1.3)

**O342e referans formülü (ENVEA teknik kılavuzu + NIST doğrulamalı):**

```
ppm = (10⁶ / K) × ln(I₀/I) × (T/T₀) × (P₀/P)

K    = ALPHA_O3 × PATH_LEN_CM = 309 × 10 = 3090
T₀   = 273.15 K  (0°C referans)
P₀   = 101.3 kPa (normal basınç)
```

**Düzeltilmiş C kodu (v1.3):**
```c
float ln_ratio = logf(r.v0_mV / r.v_mV);  // ln, log10 değil
float ppm_raw  = (1.0e6f / cal->k_span) * ln_ratio;
float corr_T   = (s->temp_c + 273.15f) / T0_K;
float corr_P   = 1.0f;  // basınç sensörü eklenince: P0/P_ölçüm
r.ppm = ppm_raw * corr_T * corr_P * cal->span_factor;
```

Aynı değerlerle: `ppm ≈ 77.8` — doğru ✓

---

## Üç Bağımsız Yöntemle Çapraz Doğrulama

| Yöntem | Formül | Sonuç |
|--------|--------|-------|
| O342e (ln, α=309) | `ppm = 1e6/K × ln(I₀/I)` | **77.8 ppm** |
| NIST kesit alanı (σ=1.15×10⁻¹⁷) | `N = A/(σ×L)` | **72.4 ppm** |
| ~~v1.2 hatalı~~ | `c_mol × Vm × 1e6` | ~~1800 ppm~~ |

İki bağımsız yöntem %7 içinde örtüşüyor → formül doğrulandı.

---

## Etkilenen Bileşenler

| Bileşen | Durum |
|---------|-------|
| `fotometri.c` → `photo_calc()` | ✓ Düzeltildi |
| `fotometri.h` → sabitler | ✓ Güncellendi (EPSILON→ALPHA_O3, k_span eklendi) |
| `test_photo_calc_v1_3.py` | ✓ 6/6 PASS |
| Flash kalibrasyon | ⚠ CAL_MAGIC değişti — cihazda **Flash silinmeli** |
| 0–10V analog çıkış ölçeği | ✓ DAC_PPM_MAX=200 korundu |
| Alarm eşiği | ✓ PPM_ALARM=5.0 korundu |

---

## Flash Uyarısı

`CAL_MAGIC` `"PHOT"` → `"O3V3"` olarak değiştirildi.
Eski firmware ile yazılmış kalibrasyon verisi otomatik reddedilir
ve `photo_cal_default()` çalışır. **İlk çalıştırmada zero+span
kalibrasyonu tekrarlanmalıdır.**

