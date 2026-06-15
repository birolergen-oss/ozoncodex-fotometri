# Firmware Mimari Notu v2.0

## Yeni hedef
Firmware, harici analizor gibi sürekli ölçüm yapan bir modül olmaktan çıkar; ana ozon terapi cihazının tedavi döngüsüyle senkron çalışan otomatik zero/purge/measure state-machine olur.

## Ana cihazdan gelen sinyaller
- TREATMENT_ACTIVE
- ZERO_REQ
- SERVICE_SPAN_REQ
- O3_SETPOINT opsiyonel

## Ana cihaza giden sinyaller
- READY
- FAULT_N
- O3_ENABLE_SAFE
- ppm / terapi ekran birimi
- state / fault code

## Periyodik zero önerisi
- Her açılışta
- Her tedavi öncesinde
- Tedavi sonunda
- Tedavi sırasında, tedavi akışını bozmayacak kısa aralıkta veya tedaviler arasında
- Drift limiti aşıldığında

## Span kalibrasyonu
Sürekli otomatik span kalibrasyonu cihaz içinde referans gaz olmadan yapılamaz. Span, servis menüsünde referans cihaz/gaz ile yapılmalıdır.
