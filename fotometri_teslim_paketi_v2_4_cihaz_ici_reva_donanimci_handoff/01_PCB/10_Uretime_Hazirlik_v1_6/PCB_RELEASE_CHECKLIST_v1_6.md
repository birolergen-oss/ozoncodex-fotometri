# PCB Release Checklist v1.6

Bu liste tamamlanmadan PCB ureticiye gonderilmemelidir.

## 1. Schematic / ERC

- [ ] KiCad projesi acilirken eksik symbol library uyarisi yok.
- [ ] Tum power netleri isimlendirilmis: +12V_IN, +3V3_A, +3V3_D, AGND, DGND, CHASSIS.
- [ ] U2 opamp MPN ve footprint uyumu dogrulandi: OPA2188AIDR / SOIC-8.
- [ ] Fotodiyot pinleri ve polaritesi datasheet ile dogrulandi.
- [ ] TIA bias konfigurasyonu uretim versiyonu icin sabitlendi veya jumper net tanimi yapildi.
- [ ] ADC giris filtresi her kanal icin var: seri 1 kOhm + 100 nF GND.
- [ ] ESD/TVS secimleri konnektor hatlari icin yerlestirildi.
- [ ] ERC temiz: 0 kritik hata, kalan uyarilar gerekcelendirilmis.

## 2. PCB Layout / DRC

- [ ] Tum BOM referanslari PCB'ye aktarildi; eksik footprint yok.
- [ ] TIA giris hattinda guard ring uygulandi.
- [ ] Fotodiyot - TIA eksi giris hatti 5 mm hedefini asmayacak kadar kisa tutuldu.
- [ ] Analog ve dijital bolgeler ayrildi; AGND/DGND tek noktadan baglandi.
- [ ] HV ozon jeneratörü kablolarindan analog frontend icin guvenli mesafe birakildi.
- [ ] Crystal/clock, SWD ve UART hatlari analog bolgeden uzak tutuldu.
- [ ] Konnektor pin-1 isareti ve silkscreen acik.
- [ ] Test noktalarina prob erisimi var.
- [ ] Mounting hole ve sasi baglanti alanlari mekanik ile uyumlu.
- [ ] DRC temiz: 0 kritik hata.

## 3. Uretim ciktilari

- [ ] Gerber dosyalari: F.Cu, B.Cu, mask, silk, paste, edge cuts.
- [ ] Drill dosyasi: PTH/NPTH ayrimi dogru.
- [ ] Pick-place / centroid dosyasi.
- [ ] BOM: MPN, package, tolerance, voltage, distributor, alternates.
- [ ] Assembly drawing PDF.
- [ ] Fabrication drawing PDF.
- [ ] Stack-up ve bakir kalinligi tanimli.
- [ ] Panelizasyon gerekiyorsa panel notu ekli.

## 4. Review ciktilari

- [ ] Gerber viewer ekran goruntuleri arsivlendi.
- [ ] BOM-vs-PnP-vs-PCB referans sayimi tutarli.
- [ ] Revizyon etiketi PCB uzerinde var: POP16-FOTO-v1.6 veya karar verilen isim.
- [ ] Release imzasi: elektronik, firmware, mekanik, kalite.
