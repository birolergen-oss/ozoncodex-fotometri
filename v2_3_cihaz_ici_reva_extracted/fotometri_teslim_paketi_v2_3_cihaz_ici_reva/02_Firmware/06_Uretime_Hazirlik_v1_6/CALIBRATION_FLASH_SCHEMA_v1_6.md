# Calibration Flash Schema v1.6

```c
typedef struct {
    uint32_t magic;              // 0x50484654, "PHFT"
    uint16_t schema_version;     // 0x0106
    uint16_t struct_size;
    char     serial_number[24];
    float    adc_ref_zero;
    float    adc_meas_zero;
    float    temp_zero_c;
    float    span_factor;
    float    alpha_cm2_per_molecule;
    float    path_len_cm;
    float    lamp_ref_t0_mV;
    uint32_t calibration_unix;
    uint32_t write_counter;
    uint32_t crc32;
} PhotoCalFlash_v1_6_t;
```

## Kabul kurallari

- `magic` ve `schema_version` dogru degilse default kalibrasyon yuklenmez; servis alarmi verilir.
- `span_factor` kabul araligi: 0.80 - 1.20. Bu aralik disinda operator onayi gerekir.
- `path_len_cm` firmware sabiti ile uyusmazsa release reddedilir.
- `crc32` hataliysa kalibrasyon gecersiz sayilir.
