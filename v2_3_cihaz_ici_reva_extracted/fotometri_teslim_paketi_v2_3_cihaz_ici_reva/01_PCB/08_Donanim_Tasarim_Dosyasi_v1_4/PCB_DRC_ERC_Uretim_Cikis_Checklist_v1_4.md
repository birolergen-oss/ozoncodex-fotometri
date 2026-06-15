# PCB DRC/ERC ve Üretim Çıkış Checklist v1.4

## ERC
- [ ] Tüm güç pinleri doğru nete bağlı.
- [ ] LT3042 set/enable/stabilite komponentleri datasheet ile uyumlu.
- [ ] OPA2188 gerçek MPN ve sembol/pin eşleşmesi doğrulandı.
- [ ] Fotodiyot polaritesi TIA çıkışını pozitif yönde sürecek şekilde doğrulandı.
- [ ] UART/MOD_EN/CAL_IN/ALARM_N seviye uyumluluğu ana kart ile doğrulandı.
- [ ] Şase, AGND, DGND bağlantı stratejisi notlandı.

## DRC
- [ ] Minimum iz/boşluk üretici kabiliyetiyle uyumlu.
- [ ] TIA input node altında dijital/power hattı yok.
- [ ] Guard ring uygulandı ve doğru potansiyele bağlı.
- [ ] GND plane kesintileri kritik dönüş yollarını bölmüyor.
- [ ] Rf/Cf opamp pinlerine yakın.
- [ ] Test padler üretim fikstürü için erişilebilir.
- [ ] Board edge/optik hücre mekanik çakışma kontrol edildi.

## Fabrication çıktısı
- [ ] Gerber X2
- [ ] NC drill
- [ ] IPC-356 netlist opsiyonel
- [ ] Pick-place centroid
- [ ] BOM CSV/XLSX
- [ ] Assembly drawing PDF
- [ ] Schematic PDF
- [ ] 3D STEP
