# Firmware-Hardware Interface Contract v1.9

## Analog inputlar
| Signal | Firmware name | Expected range | Fault condition |
|---|---|---:|---|
| ADC_REF | adc_ref | 100-3900 counts | <50 veya >4050 |
| ADC_MEAS | adc_meas | 50-3900 counts | <=0 veya >=ADC_REF surekli |
| TEMP | temp_c | -20..60 C | sensor open/short |

## Dijital cikislar
| Signal | Use | Default |
|---|---|---|
| ALARM_O3 | Ozon alarm | LOW/passive |
| LAMP_WARN | UV lamba uyari | LOW/passive |
| CAL_MODE | Servis/kalibrasyon | input pull-up |

## UART CSV minimum alanlari
timestamp_ms,adc_ref,adc_meas,v0_mV,v_mV,absorbans,ppm,mg_m3,temp_C,k_lamp,span_f,status

## Status kodlari
0 OK; 1 Low absorbance; 2 Saturated; 3 Invalid/ref fault; 4 Calibration required; 5 Lamp warning; 6 Lamp replace
