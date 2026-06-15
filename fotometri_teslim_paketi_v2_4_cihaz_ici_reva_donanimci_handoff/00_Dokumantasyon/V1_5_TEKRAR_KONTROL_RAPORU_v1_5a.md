# v1.5 Tekrar Kontrol Raporu — v1.5a Düzeltmeli Paket

**Tarih:** 2026-05-17

## Özet
v1.5 paketi donanım tarafında v1.4’e göre belirgin ilerlemiş; özellikle ESD, bias seçimi, tam BOM ve CubeMX dosyası eklenmiş. Ancak aktif dosyalarda U2 opamp MPN çelişkisi, EVT script import sorunu ve manifest self-hash problemi vardı. v1.5a paketinde bu maddeler düzeltildi.

## Bulgular
- **Paket yapısı [OK]:** 81 dosya manifest dahil; klasör yapısı doküman, PCB, firmware, mekanik/optik, entegrasyon, test/kalibrasyon, üretim QA ve risk başlıklarını koruyor.
- **Manifest [DÜZELTİLDİ]:** v1.5 ilk kontrolünde self-hash problemi vardı. v1.5a manifestinde MANIFEST.csv satırı SELF olarak işaretlendi; diğer tüm dosyalar SHA256 ile doğrulandı.
- **Donanım gelişimi [İLERLEME]:** v1.5, v1.4 üzerine ESD koruma, TIA bias jumper, Rf/Cf opsiyon footprintleri, şase-GND RC seçeneği, tam MPN BOM ve CubeMX .ioc eklemiş.
- **U2 opamp MPN [KRİTİK DÜZELTME]:** v1.5 aktif BOM/şema/layout dosyalarında hâlâ OPA2188AIDBVR yazıyordu; bu SOIC-8 dual hedefle çelişiyordu. Aktif dosyalarda OPA2188AIDR olarak düzeltildi.
- **Firmware hesap testleri [OK]:** Aktif host testleri çalıştırıldı: test_photo_calc_v1_3.py = 7 PASS / 0 FAIL; test_pop16_photo_calc_host_v1_3c.py = PASS.
- **Firmware syntax check [OK]:** fotometri.c + freertos_tasks.c stub HAL/FreeRTOS ortamında gcc -fsyntax-only ile kontrol edildi; gerçek derleme yerine geçen tam kanıt değildir ama belirgin C syntax hatası görülmedi.
- **EVT bring-up script [DÜZELTİLDİ]:** v1.5 scriptte import serial üstte olduğu için pyserial yoksa --help bile çalışmıyordu. Import güvenli hale getirildi, requirements.txt eklendi, span limit hesabı ppm_1ppm_min/max ile düzeltildi.
- **PCB layout seviyesi [AÇIK]:** Bir .kicad_pcb mevcut; ancak PCB içinde 23 referans yerleşimi görülüyor, BOM_v1_5 ise 70 satır. Layout hâlâ tamamlanmış üretim layoutu değil.
- **Üretim çıktıları [AÇIK]:** Gerber, drill, pick-place, STEP/STP/DXF yok. Bunlar olmadan seri PCB/mekanik üretime gönderilmemeli.

## v1.5a ile yapılan düzeltmeler

1. Aktif BOM, KiCad şema, netlist, PCB layout ve aktif SVG dosyalarında `OPA2188AIDBVR` yerine `OPA2188AIDR` kullanıldı.
2. EVT bring-up scripti pyserial yokken bile yardım ekranını gösterecek şekilde düzeltildi.
3. EVT span doğruluk limiti artık `ppm_1ppm_min` / `ppm_1ppm_max` değerlerini kullanıyor.
4. `requirements.txt` eklendi: `pyserial>=3.5`.
5. Manifest yeniden üretildi; MANIFEST.csv satırı self-hash yerine `SELF` olarak işaretlendi.

## Son karar

v1.5a, v1.5’e göre daha tutarlı bir EVT/prototip paketidir. Donanım bilgisi önceki paketlere göre daha güçlüdür. Buna rağmen seri üretim paketi değildir; KiCad DRC/ERC, gerçek STM32CubeIDE derlemesi, Gerber/drill/pick-place ve mekanik STEP/DXF çıktıları tamamlanmalıdır.