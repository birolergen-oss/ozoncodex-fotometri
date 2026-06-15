# PCB Fabrication Notes v1.7

## Kart tipi
- 4 katman onerilir: Signal / GND / Power / Signal
- FR-4, TG >= 150 C
- Bakir: 1 oz dis katman, 1 oz ic katman baslangic onerisi
- Solder mask: yesil veya siyah; TIA bolgesi temizlenebilir olmalidir
- Minimum iz/genislik: uretici DFM sonucuna gore

## Kritik bolgeler
- TIA input bolgesi guard ring ile korunmali.
- Analog bolgede flux temizligi ve opsiyonel conformal coating notu ureticiye verilmeli.
- HV ozon besleme kablolari kart uzerinden gecmemeli; zorunluysa fiziksel izolasyon ve creepage mesafesi yeniden kontrol edilmeli.

## Kabul sartlari
- Edge cuts kapali kontur.
- DRC 0 critical error.
- Fab house DFM raporu kabul edildi.
