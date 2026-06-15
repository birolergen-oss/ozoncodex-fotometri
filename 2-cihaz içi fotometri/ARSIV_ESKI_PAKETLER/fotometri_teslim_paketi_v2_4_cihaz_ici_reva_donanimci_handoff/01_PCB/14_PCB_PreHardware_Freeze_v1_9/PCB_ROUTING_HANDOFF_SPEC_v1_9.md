# PCB Routing Handoff Spec v1.9

## Amac
Bu belge PCB tasarimcisina fotometri kartinin routing calismasina baslamasi icin net kurallari verir. Mevcut v1.8a kontrolunde komponentler yerlesmis ancak routing segmentleri bulunmamistir; bu nedenle kart uretime gonderilemez.

## Kritik analog bolge
- Fotodiyot ile TIA eksi girisi arasindaki hat 5 mm altinda tutulmali.
- Fotodiyot akim dugumu uzerinden baska sinyal gecmemeli.
- TIA eksi girisi etrafinda guard ring uygulanmali.
- Rf ve Cf opamp pinlerine en yakin noktaya yerlestirilmeli.
- TIA bolgesi temiz, kuru ve conformal coating uyumlu tasarlanmalidir.

## Guc bolgesi
- +12V giris sigorta/TVS/filtre bolgesinden gecmeli.
- 3V3_A ve 3V3_D ayrilmali.
- Analog ve dijital GND tek noktadan birlestirilmeli.
- Ferrite bead ve RC sase baglantisi opsiyonlari footprint olarak korunmali.

## Dijital bolge
- SWD, UART/RS485 ve HMI hatlari TIA bolgesinden uzak gecmeli.
- ADC hatlari kisa, korumali ve analog referansa yakin tutulmali.
- ADC RC filtreleri MCU pinlerine yakin olmalidir.

## HV ve ozon jeneratoru ortami
- HV trafo/kablo/korona bolgesinden fiziksel mesafe korunmali.
- Analog frontend HV kablo paralelinde uzun hat tasimamali.
- Jenerator sasesi ile kart GND baglantisi kontrollu/tek noktali olmalidir.

## Routing tamamlanma kriteri
- Unrouted net = 0
- DRC error = 0
- ERC error = 0 veya muhendis onayli waiver
- Gerber visual review tamam
- Drill dosyasinda gercek delik koordinatlari var
- Pick-place merkezleri BOM ve footprint ile uyumlu
