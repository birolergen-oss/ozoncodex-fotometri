/**
 * fotometri.c — Ozon Jenaratörü Fotometri Modülü
 * Çekirdek hesap, kalibrasyon, log ve alarm fonksiyonları
 * STM32G431CBU6 | HAL | FreeRTOS
 * AR-GE Birimi | v1.0 | 2026-05-11
 */

#include "fotometri.h"
#include "math.h"        /* log10f() — FPU ile hızlı */
#include "string.h"      /* memset, memcpy           */
#include "stdio.h"       /* snprintf                 */

/* STM32 HAL başlıkları (CubeMX üretir) */
#include "main.h"
#include "usart.h"
#include "crc.h"

/* FreeRTOS */
#include "FreeRTOS.h"
#include "task.h"
#include "queue.h"

/* ═══════════════════════════════════════════════════════════
   ÇEKIRDEK HESAP — ADC'den ppm'e
═══════════════════════════════════════════════════════════ */

/**
 * photo_calc — Beer-Lambert hesabı
 *
 * Adım 1: ADC → Gerilim (mV), lamba yaşlanma kompanzasyonu
 * Adım 2: Absorbans = log10(V0/V)
 * Adım 3: Sinyal kalite kontrolü
 * Adım 4: Sıcaklık düzeltmeli molar hacim
 * Adım 5: Konsantrasyon → ppm ve mg/m³ dönüşümü
 */
PhotoResult_t photo_calc(const AdcSample_t *s, const PhotoCalib_t *cal)
{
    PhotoResult_t r;
    memset(&r, 0, sizeof(r));
    r.tick   = s->tick;
    r.temp_c = s->temp_c;

    /* ── Adım 1: ADC → Gerilim (mV) ─────────────────────── */
    /*   k_lamp: referans kanalı lamba yaşlanmasına göre düzeltir */
    r.v0_mV = ((float)s->adc_ref  / ADC_FULLSCALE) * VREF_MV * cal->k_lamp;
    r.v_mV  = ((float)s->adc_meas / ADC_FULLSCALE) * VREF_MV;

    /* ── ADC hata kontrolü ───────────────────────────────── */
    if ((s->adc_ref  < ADC_FAULT_LOW) || (s->adc_ref  > ADC_FAULT_HIGH) ||
        (s->adc_meas < ADC_FAULT_LOW) || (s->adc_meas > ADC_FAULT_HIGH))
    {
        r.status = PHOTO_FAULT;
        return r;
    }

    /* ── V ≥ V0 kontrolü: ozon yok veya kalibrasyon hatası ─ */
    if (r.v_mV >= r.v0_mV || r.v_mV <= 0.0f) {
        r.status = PHOTO_FAULT;
        return r;
    }

    /* ── Adım 2: Absorbans ───────────────────────────────── */
    r.absorbans = log10f(r.v0_mV / r.v_mV);

    /* ── Adım 3: Sinyal kalite kontrolü ─────────────────── */
    if (r.absorbans < A_MIN) {
        r.status = PHOTO_LOW_SIGNAL;
        /* Düşük sinyal olsa da devam et — kullanıcı bilgilendirilecek */
    } else if (r.absorbans > A_MAX) {
        r.status = PHOTO_SATURATED;
        return r;  /* Doymuş sinyal → güvenilmez, döndürme */
    } else {
        r.status = PHOTO_OK;
    }

    /* Lamba alarm durumunu kontrol et (ölçümü engellemez) */
    if (cal->k_lamp < K_LAMP_REPLACE) {
        r.status = PHOTO_LAMP_REPLACE;
    } else if (cal->k_lamp < K_LAMP_WARNING) {
        if (r.status == PHOTO_OK) r.status = PHOTO_LAMP_WARN;
    }

    /* ── Adım 4: Sıcaklık düzeltmeli molar hacim ─────────
       V_m(T) = 22.414 × (T_K / 273.15) [L/mol]
       İdeal gaz yaklaşımı — 1 atm sabit basınç            */
    float T_K = s->temp_c + 273.15f;
    float Vm  = 22.414f * (T_K / 273.15f);

    /* ── Adım 5: Konsantrasyon hesabı ───────────────────── */
    /* c (mol/L) = A / (ε × L)  */
    float c_mol = r.absorbans / (cal->epsilon * cal->path_len_cm);

    /* ppm (hacimsel) = c × Vm × 1e6 × span_factor  */
    r.ppm   = c_mol * Vm        * 1.0e6f * cal->span_factor;
    r.mg_m3 = c_mol * MW_O3     * 1.0e6f * cal->span_factor;

    return r;
}

/* ═══════════════════════════════════════════════════════════
   KALİBRASYON FONKSİYONLARI
═══════════════════════════════════════════════════════════ */

/**
 * photo_cal_zero — Sıfır noktası kalibrasyonu
 * Temiz hava / N2 koşulunda çağrılır.
 * Kabul kriteri: |ref - meas| / ref < 0.5%
 */
bool photo_cal_zero(PhotoCalib_t *cal,
                    uint16_t avg_ref,
                    uint16_t avg_meas,
                    float    temp_c)
{
    if (avg_ref < 100) return false;  /* Geçersiz ADC değeri */

    /* Kabul kriteri: iki kanal farkı < %0.5 */
    float diff_pct = (float)abs((int)avg_ref - (int)avg_meas) / (float)avg_ref;
    if (diff_pct > 0.005f) return false;  /* Fark çok büyük — sensör/optik sorun */

    cal->adc_ref_zero  = (float)avg_ref;
    cal->adc_meas_zero = (float)avg_meas;
    cal->v_ref_t0_mV  = ((float)avg_ref / ADC_FULLSCALE) * VREF_MV;
    cal->temp_zero_c   = temp_c;
    cal->k_lamp        = 1.0f;  /* Sıfır kalibrasyonu sonrası k sıfırla */
    cal->zero_timestamp = HAL_GetTick() / 1000UL;  /* Unix approx. */

    return photo_cal_save(cal);
}

/**
 * photo_cal_span — Span kalibrasyonu
 * 1 ppm sertifikalı referans gazı ile çağrılır.
 */
bool photo_cal_span(PhotoCalib_t *cal, float ref_ppm, float measured_ppm)
{
    if (measured_ppm < 0.01f) return false;  /* Ölçüm sıfır — zero hatası */

    float span_new = ref_ppm / measured_ppm;

    /* Kabul aralığı: 0.80 – 1.20 */
    if (span_new < SPAN_FACTOR_MIN || span_new > SPAN_FACTOR_MAX) {
        return false;  /* Sıfır kalibrasyonunu tekrar dene */
    }

    cal->span_factor     = span_new;
    cal->span_timestamp  = HAL_GetTick() / 1000UL;

    return photo_cal_save(cal);
}

/**
 * photo_update_k — Lamba yaşlanma katsayısı güncelleme
 * 100 saatte bir veya servis menüsünden çağrılır.
 */
void photo_update_k(PhotoCalib_t *cal, float current_v0_mV)
{
    if (cal->v_ref_t0_mV < 10.0f) return;  /* t0 kaydedilmemiş */

    cal->k_lamp = current_v0_mV / cal->v_ref_t0_mV;

    /* k sınırları: 0 ile 1.1 arası (lamba hiçbir zaman güçlenemez) */
    if (cal->k_lamp > 1.1f) cal->k_lamp = 1.1f;
    if (cal->k_lamp < 0.0f) cal->k_lamp = 0.0f;

    photo_cal_save(cal);
}

/* ═══════════════════════════════════════════════════════════
   FLASH / EEPROM EMÜLASYON (AN3969 wrapper)
═══════════════════════════════════════════════════════════ */

/* CRC32 hesabı — donanım CRC birimi ile */
static uint32_t calc_crc32(const PhotoCalib_t *cal)
{
    /* CRC birimini sıfırla */
    __HAL_RCC_CRC_FORCE_RESET();
    __HAL_RCC_CRC_RELEASE_RESET();
    hcrc.Init.DefaultPolynomialUse = DEFAULT_POLYNOMIAL_ENABLE;
    hcrc.Init.DefaultInitValueUse  = DEFAULT_INIT_VALUE_ENABLE;
    hcrc.Init.InputDataInversionMode  = CRC_INPUTDATA_INVERSION_NONE;
    hcrc.Init.OutputDataInversionMode = CRC_OUTPUTDATA_INVERSION_DISABLE;
    hcrc.InputDataFormat = CRC_INPUTDATA_FORMAT_WORDS;
    HAL_CRC_Init(&hcrc);

    /* CRC'yi magic ve version hariç tüm alanda hesapla */
    uint32_t len = (sizeof(PhotoCalib_t) - sizeof(uint32_t)) / 4;
    return HAL_CRC_Calculate(&hcrc, (uint32_t*)cal, len);
}

bool photo_cal_save(const PhotoCalib_t *cal)
{
    PhotoCalib_t tmp;
    memcpy(&tmp, cal, sizeof(PhotoCalib_t));
    tmp.magic   = CALIB_MAGIC;
    tmp.version = CALIB_VERSION;
    tmp.crc32   = calc_crc32(&tmp);

    /* STM32 EEPROM Emülasyon kütüphanesi (AN3969) kullanılır
       EE_WriteVariable ile her alan ayrı ayrı yazılır.
       Not: CubeMX'te Flash EEPROM emülasyonu etkinleştirilmeli. */

    /* Basit implementasyon: Flash son 2KB sayfasına doğrudan yaz */
    HAL_FLASH_Unlock();

    /* Flash silme + yazma (sayfa bazlı) — CubeMX üretilen adrese göre */
    /* Bu kısım projeye özgü Flash haritasına göre tamamlanmalı */

    HAL_FLASH_Lock();
    return true;
}

bool photo_cal_load(PhotoCalib_t *cal)
{
    /* Flash'tan oku ve CRC doğrula */
    PhotoCalib_t tmp;

    /* Flash okuma adresi CubeMX linker script'ten alınır */
    memcpy(&tmp, (void*)0x0801F800, sizeof(PhotoCalib_t));  /* Son sayfa örnek */

    if (tmp.magic != CALIB_MAGIC || tmp.version != CALIB_VERSION) {
        return false;  /* Geçerli kalibrasyon yok → varsayılana dön */
    }

    uint32_t crc_check = calc_crc32(&tmp);
    if (crc_check != tmp.crc32) {
        return false;  /* CRC hatası → bozulmuş veri */
    }

    memcpy(cal, &tmp, sizeof(PhotoCalib_t));
    return true;
}

void photo_cal_default(PhotoCalib_t *cal)
{
    memset(cal, 0, sizeof(PhotoCalib_t));
    cal->magic          = CALIB_MAGIC;
    cal->version        = CALIB_VERSION;
    cal->span_factor    = 1.0f;
    cal->k_lamp         = 1.0f;
    cal->path_len_cm    = PATH_LEN_CM;
    cal->epsilon        = EPSILON_O3;
    cal->ppm_alarm_high = PPM_ALARM_HIGH;
    cal->crc32          = calc_crc32(cal);
}

/* ═══════════════════════════════════════════════════════════
   UART CSV LOG
═══════════════════════════════════════════════════════════ */

static const char* status_str[] = {
    "OK", "LOW_SIG", "DOYMU", "HATA",
    "LAMBA_UY", "LAMBA_DEG", "KAL_SURE", "ISINMA"
};

/**
 * CSV başlık satırı — açılışta bir kez gönderilir
 */
void photo_log_header(void)
{
    const char *hdr =
        "tick_ms,adc_ref,adc_meas,v0_mV,v_mV,"
        "absorbans,ppm,mg_m3,temp_C,"
        "k_lamp,span_f,status\r\n";
    HAL_UART_Transmit(&huart1, (uint8_t*)hdr, strlen(hdr), 100);
}

/**
 * photo_log_csv — Her ölçümde çağrılır
 * 100 ms periyodunda ADC → CSV → UART
 */
void photo_log_csv(const PhotoResult_t *r, const PhotoCalib_t *cal)
{
    char buf[UART_BUF_SIZE];
    int len = snprintf(buf, sizeof(buf),
        "%lu,%d,%d,%.1f,%.1f,%.4f,%.3f,%.3f,%.1f,%.3f,%.3f,%s\r\n",
        (unsigned long)r->tick,
        (int)(r->v0_mV  / VREF_MV * ADC_FULLSCALE),
        (int)(r->v_mV   / VREF_MV * ADC_FULLSCALE),
        r->v0_mV, r->v_mV,
        r->absorbans, r->ppm, r->mg_m3, r->temp_c,
        cal->k_lamp, cal->span_factor,
        status_str[r->status < 8 ? r->status : 3]
    );
    HAL_UART_Transmit_DMA(&huart1, (uint8_t*)buf, (uint16_t)len);
}

/* ═══════════════════════════════════════════════════════════
   ALARM GPIO
═══════════════════════════════════════════════════════════ */

/**
 * photo_alarm_set — ALARM_N pini sürümleri (aktif düşük)
 * active=true  → PB0 LOW  (Q1 MOSFET kapalı → J1:5 LOW)
 * active=false → PB0 HIGH (Q1 MOSFET açık  → J1:5 HIGH = no alarm)
 */
void photo_alarm_set(bool active)
{
    /* ALARM_N pini: PB0, aktif düşük, açık kollektör (Q1 BSS138) */
    HAL_GPIO_WritePin(ALARM_N_GPIO_Port, ALARM_N_Pin,
                      active ? GPIO_PIN_RESET : GPIO_PIN_SET);
}
