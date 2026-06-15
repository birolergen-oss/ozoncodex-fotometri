/**
 ******************************************************************************
 * fotometri.c
 * 254 nm Ozon Fotometri Modülü — Çekirdek implementasyon
 * AR-GE Birimi | v1.3 | 2026-05-16 — KRİTİK DÜZELTME: Beer-Lambert ln formülü
 ******************************************************************************
 */
#include "fotometri.h"
#include <math.h>
#include <string.h>
#include <stdio.h>
#include <stdlib.h>  /* abs() için */
#include "main.h"
#include "adc.h"
#include "dac.h"
#include "usart.h"
#include "crc.h"
#include "i2c.h"

/* ════════════════════════════════════════════════════════
   ÇEKIRDEK HESAP — Beer-Lambert
════════════════════════════════════════════════════════ */

/**
 * photo_calc() — v1.3 DÜZELTİLMİŞ
 *
 * Adım 1 : ADC → mV (lamba yaşlanma kompanzasyonu dahil)
 * Adım 2 : ln(V0/V) — Napierian absorbans (O342e yöntemi)
 * Adım 3 : Sinyal kalite kontrolü
 * Adım 4 : Ham ppm = (1e6/K) × ln(V0/V)
 * Adım 5 : T/P düzeltme + span + mg/m³
 *
 * DÜZELTME NOTU (v1.3):
 * Eski formül: c_mol = A/(ε×L); ppm = c_mol×Vm×1e6
 * Bu formül ~1000x fazla ppm üretiyordu (birim analizi hatası).
 * Yeni formül: ppm = (1e6/K) × ln(I0/I) × (T/T0) × (P0/P)
 * K = ALPHA_O3 × PATH_LEN_CM = 309 × 10 = 3090
 * Kaynak: ENVEA O342e teknik kılavuzu + NIST cross-section doğrulaması.
 */
PhotoResult_t photo_calc(const AdcPkt_t *s, const PhotoCal_t *cal)
{
    PhotoResult_t r = {0};
    r.tick_ms = s->tick_ms;
    r.temp_c  = s->temp_c;
    r.k_lamp  = cal->k_lamp;

    /* Adım 1 — ADC → mV */
    r.v0_mV = ((float)s->adc_ref  / ADC_FULLSCALE) * VREF_MV * cal->k_lamp;
    r.v_mV  = ((float)s->adc_meas / ADC_FULLSCALE) * VREF_MV;

    /* ADC sınır kontrol */
    if (s->adc_ref  < ADC_FAULT_LO || s->adc_ref  > ADC_FAULT_HI ||
        s->adc_meas < ADC_FAULT_LO || s->adc_meas > ADC_FAULT_HI) {
        r.status = PS_FAULT;
        return r;
    }

    /* V ≥ V0 → ozon yok veya hata */
    if (r.v_mV >= r.v0_mV || r.v_mV <= 0.0f) {
        r.status = PS_FAULT;
        return r;
    }

    /* Adım 2 — ln(V0/V) Napierian absorbans [O342e yöntemi] */
    r.ln_ratio  = logf(r.v0_mV / r.v_mV);
    r.absorbans = r.ln_ratio;  /* geriye dönük uyumluluk için */

    /* Adım 3 — Sinyal kalite */
    if (r.ln_ratio < A_MIN)      r.status = PS_LOW_SIG;
    else if (r.ln_ratio > A_MAX) { r.status = PS_SATURATED; return r; }
    else                          r.status = PS_OK;

    /* Lamba durumu (ölçümü engellemez) */
    if      (cal->k_lamp < K_LAMP_REPLACE) r.status = PS_LAMP_REPL;
    else if (cal->k_lamp < K_LAMP_WARN && r.status == PS_OK)
                                            r.status = PS_LAMP_WARN;

    /* Adım 4 — Ham ppm: O342e formülü
     * ppm_raw = (1e6 / K) × ln(I0/I)
     * K = ALPHA_O3 × path_len_cm = 309 × 10 = 3090
     */
    float ppm_raw = (1.0e6f / cal->k_span) * r.ln_ratio;

    /* Adım 5 — T ve P düzeltmesi + span
     * ppm = ppm_raw × (T_K/T0_K) × (P0_kPa/P_kPa) × span_factor
     * Basit versiyon (basınç sensörü yoksa P0/P = 1):
     */
    float T_K    = s->temp_c + 273.15f;
    float corr_T = T_K / T0_K;           /* Sıcaklık düzeltme katsayısı */
    float corr_P = 1.0f;                  /* Basınç sens. yoksa 1.0      */
    /* corr_P = P0_KPA / pressure_kpa; — BMP388 eklenince etkinleştir   */

    r.ppm   = ppm_raw * corr_T * corr_P * cal->span_factor;
    /* mg/m³ = ppm × M_O3(g/mol) / Vm_STP(L/mol)
     * 1 ppm O3 ≈ 2.14 mg/m³ @ STP. Eski ifade 1000x yüksek veriyordu.
     */
    r.mg_m3 = r.ppm * MW_O3 / 22.414f;

    return r;
}

/* ════════════════════════════════════════════════════════
   KALİBRASYON
════════════════════════════════════════════════════════ */

bool photo_zero(PhotoCal_t *cal, uint16_t avg_ref,
                uint16_t avg_meas, float temp_c)
{
    if (avg_ref < 100) return false;

    /* Kabul: iki kanal farkı < %0.5 */
    float diff = (float)abs((int)avg_ref - (int)avg_meas) / (float)avg_ref;
    if (diff > 0.005f) return false;

    cal->v_ref_t0_mV  = ((float)avg_ref / ADC_FULLSCALE) * VREF_MV;
    cal->temp_zero_c   = temp_c;
    cal->k_lamp        = 1.0f;
    cal->zero_tick     = HAL_GetTick();
    return photo_cal_save(cal);
}

bool photo_span(PhotoCal_t *cal, float ref_ppm, float meas_ppm)
{
    if (meas_ppm < 0.01f) return false;
    float sf = ref_ppm / meas_ppm;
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

/* ════════════════════════════════════════════════════════
   FLASH — CRC32 + EEPROM Emülasyon
════════════════════════════════════════════════════════ */

static uint32_t _crc32(const PhotoCal_t *c)
{
    /* Donanım CRC birimi — STM32G431 dahili */
    uint32_t len = (sizeof(PhotoCal_t) - sizeof(uint32_t)) / 4;
    return HAL_CRC_Calculate(&hcrc, (uint32_t *)c, len);
}

bool photo_cal_save(const PhotoCal_t *cal)
{
    PhotoCal_t tmp;
    memcpy(&tmp, cal, sizeof(tmp));
    tmp.magic   = CAL_MAGIC;
    tmp.version = CAL_VERSION;
    tmp.crc32   = _crc32(&tmp);

    HAL_FLASH_Unlock();
    /* Flash son sayfa (128KB STM32G431CB): 0x0801F800 */
    FLASH_EraseInitTypeDef er = {
        .TypeErase = FLASH_TYPEERASE_PAGES,
        .Banks     = FLASH_BANK_1,
        .Page      = 63,   /* Son sayfa */
        .NbPages   = 1
    };
    uint32_t err;
    HAL_FLASHEx_Erase(&er, &err);

    uint64_t *src = (uint64_t *)&tmp;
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
    cal->span_factor  = 1.0f;
    cal->k_lamp       = 1.0f;
    cal->path_len_cm  = PATH_LEN_CM;
    cal->k_span       = ALPHA_O3 * PATH_LEN_CM;  /* = 3090 */
    cal->ppm_alarm    = PPM_ALARM;
    cal->crc32        = _crc32(cal);
}

/* ════════════════════════════════════════════════════════
   DAC — 0–10V Analog Çıkış
════════════════════════════════════════════════════════ */

/**
 * photo_dac_set()
 * ppm değerini 0–10V'a çevirir ve DAC'a yazar.
 * STM32 DAC1_OUT (PA4) → U5 op-amp ×3.03 → 0–10V
 * 0 ppm  → 0V (DAC=0)
 * 200 ppm → 10V (DAC=4095), POP 16 ile aynı ölçek
 */
void photo_dac_set(float ppm)
{
    if (ppm < 0.0f)          ppm = 0.0f;
    if (ppm > DAC_PPM_MAX)   ppm = DAC_PPM_MAX;
    uint32_t dac_val = (uint32_t)((ppm / DAC_PPM_MAX) * DAC_FULLSCALE);
    HAL_DAC_SetValue(&hdac1, DAC_CHANNEL_1, DAC_ALIGN_12B_R, dac_val);
}

/* ════════════════════════════════════════════════════════
   ALARM GPIO
════════════════════════════════════════════════════════ */

void photo_alarm_set(bool active)
{
    /* PB0, aktif-düşük, Q1 BSS138 aracılığıyla J1:5 */
    HAL_GPIO_WritePin(ALARM_N_GPIO_Port, ALARM_N_Pin,
                      active ? GPIO_PIN_RESET : GPIO_PIN_SET);
}

/* ════════════════════════════════════════════════════════
   UART CSV LOG
════════════════════════════════════════════════════════ */

static const char *_ps_str[] = {
    "OK","LOW_SIG","DOYMUS","HATA","LAMBA_UY","LAMBA_DEG","ISINMA"
};

void photo_log_header(void)
{
    const char *h =
        "tick_ms,adc_ref,adc_meas,v0_mV,v_mV,"
        "A,ppm,mg_m3,temp_C,k,span,status\r\n";
    HAL_UART_Transmit(&huart1, (uint8_t *)h, strlen(h), 100);
}

void photo_log_csv(const PhotoResult_t *r, const PhotoCal_t *cal)
{
    char buf[UART_BUF];
    int len = snprintf(buf, sizeof(buf),
        "%lu,%d,%d,%.1f,%.1f,%.4f,%.3f,%.3f,%.1f,%.3f,%.3f,%s\r\n",
        (unsigned long)r->tick_ms,
        (int)(r->v0_mV / VREF_MV * ADC_FULLSCALE),
        (int)(r->v_mV  / VREF_MV * ADC_FULLSCALE),
        r->v0_mV, r->v_mV,
        r->ln_ratio, r->ppm, r->mg_m3, r->temp_c,
        cal->k_lamp, cal->span_factor,
        _ps_str[r->status < 7 ? r->status : 3]
    );
    HAL_UART_Transmit_DMA(&huart1, (uint8_t *)buf, (uint16_t)len);
}

/* ════════════════════════════════════════════════════════
   OLED EKRAN (SSD1306, 128×64, I2C)
   SSD1306 kütüphanesi: stm32-ssd1306 (GitHub)
   veya u8g2 — kullanılan kütüphaneye göre güncelle
════════════════════════════════════════════════════════ */

/* SSD1306 kütüphanesi başlık dosyası — projeye ekle */
/* #include "ssd1306.h" */

void oled_show_measure(const PhotoResult_t *r, const PhotoCal_t *cal)
{
    /* Satır 1: büyük ppm değeri */
    /* ssd1306_SetCursor(0, 0);
       ssd1306_WriteString("O3:", Font_11x18, White);
       char val[16];
       snprintf(val, sizeof(val), "%.2f ppm", r->ppm);
       ssd1306_SetCursor(36, 0);
       ssd1306_WriteString(val, Font_11x18, White); */

    /* Satır 2: mg/m³ */
    /* snprintf(val, sizeof(val), "%.1f mg/m3", r->mg_m3);
       ssd1306_SetCursor(0, 22);
       ssd1306_WriteString(val, Font_7x10, White); */

    /* Satır 3: absorbans ve sıcaklık */
    /* snprintf(val, sizeof(val), "ln=%.3f T=%.0fC", r->ln_ratio, r->temp_c);
       ssd1306_SetCursor(0, 36);
       ssd1306_WriteString(val, Font_7x10, White); */

    /* Satır 4: durum ve k faktörü */
    /* const char *st = (r->status == PS_OK) ? "OK" :
                      (r->status == PS_LOW_SIG) ? "LOW" :
                      (r->status == PS_LAMP_WARN) ? "L-UY" : "!!!";
       snprintf(val, sizeof(val), "k=%.2f  %s", cal->k_lamp, st);
       ssd1306_SetCursor(0, 52);
       ssd1306_WriteString(val, Font_7x10, White);
       ssd1306_UpdateScreen(); */
    (void)r; (void)cal;
}

void oled_show_warmup(uint32_t remaining_s)
{
    /* ssd1306_Fill(Black);
       ssd1306_SetCursor(0, 10);
       ssd1306_WriteString("ISINMA...", Font_11x18, White);
       char buf[16];
       snprintf(buf, sizeof(buf), "%lu sn kaldi", remaining_s);
       ssd1306_SetCursor(0, 40);
       ssd1306_WriteString(buf, Font_7x10, White);
       ssd1306_UpdateScreen(); */
    (void)remaining_s;
}

void oled_show_cal_menu(uint8_t item)
{
    /* item: 0=Zero, 1=Span, 2=Çıkış */
    /* ssd1306_Fill(Black);
       ssd1306_SetCursor(0, 0);
       ssd1306_WriteString("KAL MENÜSÜ", Font_7x10, White);
       const char *items[] = {"1.Zero Cal","2.Span Cal","3.Cikis"};
       for (uint8_t i = 0; i < 3; i++) {
           ssd1306_SetCursor(8, 18 + i * 14);
           if (i == item) ssd1306_WriteString(">", Font_7x10, White);
           ssd1306_SetCursor(16, 18 + i * 14);
           ssd1306_WriteString(items[i], Font_7x10, White);
       }
       ssd1306_UpdateScreen(); */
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
    /* Yüzde çubuğu */
    /* ssd1306_Fill(Black);
       ssd1306_SetCursor(0, 10);
       ssd1306_WriteString("ZERO KAL.", Font_11x18, White);
       uint8_t bar = (pct * 100) / 100;  // 0-128 piksel
       ssd1306_DrawRectangle(0, 40, 127, 54, White);
       ssd1306_FillRectangle(2, 42, 2 + bar, 52, White);
       char buf[8];
       snprintf(buf, sizeof(buf), "%d%%", pct);
       ssd1306_SetCursor(55, 42);
       ssd1306_WriteString(buf, Font_7x10, White);
       ssd1306_UpdateScreen(); */
    (void)pct;
}

void oled_show_span_entry(float ref_ppm)
{
    /* ssd1306_Fill(Black);
       ssd1306_SetCursor(0, 0);
       ssd1306_WriteString("SPAN KAL.", Font_11x18, White);
       ssd1306_SetCursor(0, 24);
       ssd1306_WriteString("Ref. gaz (ppm):", Font_7x10, White);
       char buf[12];
       snprintf(buf, sizeof(buf), "%.2f", ref_ppm);
       ssd1306_SetCursor(20, 40);
       ssd1306_WriteString(buf, Font_11x18, White);
       ssd1306_UpdateScreen(); */
    (void)ref_ppm;
}
