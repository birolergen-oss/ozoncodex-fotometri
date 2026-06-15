# ARŞİV — Eski Aksiyon Listesi v1.2

Bu dosya v1.3c tarafından güncellendi. Güncel liste için:
`EKSIK_AKSIYON_LISTESI_v1_3c.md`

---

# Eksik Kalan Aksiyon Listesi — v1.2 POP16 Birleşik Paket

## Kritik — üretime geçmeden önce zorunlu
1. KiCad şeması gözden geçirilecek ve ERC hataları kapatılacak.
2. PCB layout hazırlanacak: `.kicad_pcb` dosyası bu pakette yok.
3. Gerber, drill, pick-place ve assembly drawing üretilecek: bu pakette yok.
4. Tam MPN'li BOM hazırlanacak; mevcut BOM ön listedir.
5. STM32CubeIDE projesi ve `.ioc` dosyası üretilecek: POP16 firmware HAL/CubeMX dosyalarına bağlıdır.
6. Firmware derleme testi gerçek CubeMX projesiyle yapılacak.
7. Optik hücre için STEP/DXF mekanik üretim dosyaları hazırlanacak; mevcut SVG teknik referanstır.
8. Ozon jeneratörü ana kartı ile güç, alarm, analog çıkış ve UART/RS485 arayüzleri kesinleştirilecek.
9. Gaz hattı üzerinde numune akış/pompa/bypass çözümü prototipte doğrulanacak.
10. 1 ppm sertifikalı O3 referans gazıyla zero/span kalibrasyon doğrulaması yapılacak.

## Önemli — DVT öncesi
- EMI/EMC ön uyumluluk testi yapılacak.
- HV ozon sürücüsü açıkken ADC gürültüsü ölçülecek.
- Quartz pencere kirlenme etkisi ve temizlik prosedürü doğrulanacak.
- 8 saat drift, 15-35°C sıcaklık testi ve farklı konsantrasyon lineerlik testi yapılacak.
- Servis menüsü, kalibrasyon kilidi ve alarm davranışları HMI tarafında tamamlanacak.

## Not
POP16 paketi v1.1'e göre gerçek KiCad şema/netlist ve daha güncel firmware içerir. Buna rağmen bu paket hâlâ prototip/EVT hazırlık paketidir; seri üretim paketi değildir.
