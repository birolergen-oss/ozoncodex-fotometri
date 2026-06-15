# PCB/Elektronik Rev-B Etki Notu - Uzun Optik Hucre

## Ana Degisiklik

PCB ustu optik hucre mimarisinden ayrik uzun optik hucre mimarisine gecildigi icin PCB yeniden ele alinmalidir.

## PCB'de Kaldirilacak veya Opsiyonel Yapilacaklar

- PCB ustu alÃ¼minyum mini optik blok sabitleme alani
- 2 mm aktif yol varsayimina bagli sensor yerlesimi
- Optik hucreyle ayni PCB uzerindeki mekanik kisitlar

## PCB'ye Eklenecekler

- Uzun optik hucre konnektoru
- UV kaynak gucu icin ayrik konnektor
- Fotodiyot/preamp sinyali icin ekranli konnektor
- Hucre sicaklik sensoru girisi
- Basinc sensoru girisi zorunlu/ana opsiyon
- Debi sensoru veya FLOW_OK girisi
- Ozon leak/destructor safety interlock girisi

## Kritik Karar: TIA Nerede Olacak?

Iki secenek vardir:

### Secenek A - TIA ana PCB'de

Avantaj:

- Elektronik tek kartta kalir.
- Uretim ve servis kolay olabilir.

Risk:

- Fotodiyot akim sinyali kablodan tasinirsa gurultu ve kacak akim riski artar.

### Secenek B - TIA hucre ucunda kÃ¼Ã§Ã¼k preamp kartinda

Avantaj:

- Fotodiyot akimi cok kisa mesafede islenir.
- Hassas olcum icin daha dogru mimaridir.

Risk:

- Uzun hucre ucu icin ek kÃ¼Ã§Ã¼k PCB ve mekanik muhafaza gerekir.

Rev-B icin onerilen yol:

**TIA/preamp optik hucreye yakin kÃ¼Ã§Ã¼k kartta, ana PCB dijital/ADC/kontrol karti olarak tasarlansin.**

## PCB Release Durumu

Mevcut `fotometri_v2_4_gate_a3_fixed.kicad_pcb` dosyasi uzun hucre karari sonrasi final uretim PCB'si olarak kullanilmamalidir.

Yeni PCB tasarimi:

- Uzun hucre arayuzu ile yeniden yerlesim
- TIA/preamp mimarisi kararina gore iki kartli veya tek kartli tasarim
- DRC/ERC/Gerber kapanisi





