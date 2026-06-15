# Eksik Kalan Aksiyon Listesi — v1.3c Kontrol Edilmiş

## Kritik — üretim öncesi zorunlu
1. KiCad PCB layout fiziksel DRC/ERC ile gerçek KiCad ortamında kontrol edilmeli.
2. Gerber, drill, pick-place, centroid ve assembly drawing üretilmeli. Bu pakette üretim çıktıları hâlâ yoktur.
3. STM32CubeIDE içinde `.ioc` import edilerek gerçek HAL proje derlemesi yapılmalı.
4. `fotometri.c`, CubeMX tarafından üretilen gerçek `main.h`, `usart.h`, `dac.h`, `crc.h` ve pin adlarıyla derlenmeli.
5. Ozon referans gazı ile zero/span kalibrasyon ve 0–10V analog çıkış doğrulaması yapılmalı.
6. HV ozon sürücüsü açıkken ADC gürültüsü ve TIA kararlılığı ölçülmeli.
7. Optik hücre CAD çıktıları FreeCAD/OpenSCAD ile STEP/DXF olarak üretilip mekanik tolerans kontrolünden geçirilmeli.
8. Gaz hattı sızdırmazlık, numune akışı, nem/yoğuşma ve quartz pencere kirlenme testleri yapılmalı.

## v1.3c ile kapatılan işler
- `.kicad_pcb` dosyası artık var; fakat routed/DRC-onaylı üretim çıktısı değildir.
- Tam MPN'li BOM eklendi; tedarikçi PN ve fiyatlar canlı tedarik kontrolünden geçmeli.
- `.ioc` dosyası eklendi; gerçek STM32CubeIDE derleme testi hâlâ yapılmalı.
- OpenSCAD/FreeCAD kaynakları eklendi; STEP/DXF çıktıları hâlâ üretilmeli.
- Beer-Lambert formülü ve `mg/m³` dönüşümü aktif host testlerle doğrulandı.

## DVT öncesi
- 8 saat drift testi.
- 15–35°C sıcaklık kompanzasyon testi.
- 0.5 / 1 / 2 / 5 ppm lineerlik testi.
- Lamba yaşlanma katsayısı ve servis kalibrasyon menüsü doğrulaması.
- EMC ön uyumluluk ve analog/dijital topraklama kontrolü.
