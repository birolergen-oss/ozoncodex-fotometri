# Ana Ozon Terapi Karti ile Haberlesme v2.0

## Minimum veri seti
- state
- fault_code
- ready
- o3_enable_safe
- ppm
- therapy_display_value
- ref_mv
- meas_mv
- absorbance
- flow_lpm
- temp_c
- lamp_k
- zero_age_s

## Komutlar
- ZERO_START
- PURGE_START
- MEASURE_ENABLE
- SERVICE_SPAN_START
- SERVICE_SPAN_APPLY
- FAULT_RESET
- GET_STATUS
- GET_CAL_DATA

## Emniyet
Ana kart, fotometri modulu FAULT veya READY=false verirse ozon uretimini durdurmalidir. Fotometri modulu de kendi O3_ENABLE_SAFE hattini false yapmalidir.
