# KiCad Cizim Dosyalari - Cihaz Ici Fotometri v2.7

## Durum

Bu klasor, uzun optik hucre mimarisine gore hazirlanacak yeni PCB cizimi icin ayrilmistir.

Mevcut karar nedeniyle eski kompakt PCB cizimi final kabul edilmez:

- Eski kompakt PCB: PCB ustu mini optik hucre varsayimina goreydi.
- Yeni mimari: ayrik uzun mekanik hucre + 0.6 mm aktif optik yol + ayrik kontrol/olcum PCB.

## Yeni KiCad tasariminda bulunacak bloklar

- UV kaynak surucu
- Referans/olcum fotodiyot arayuzu
- TIA/preamp arayuzu
- ADC/MCU veya ana cihaz arayuzu
- Sicaklik sensor girisi
- Basinc sensor girisi
- Debi/FLOW_OK girisi
- Ozon destructor/tahliye guvenlik interlock girisi
- i-mode ana kart haberlesme/guc konnektoru

## Cikti beklentisi

PCB tasarimcisi asagidaki dosyalari bu klasore koymalidir:

- `.kicad_pro`
- `.kicad_sch`
- `.kicad_pcb`
- ERC raporu
- DRC raporu
- Gerber klasoru
- Drill dosyalari
- Pick-place dosyasi
- Assembly drawing

## Uyari

Bu paket henuz PCB ureticisine verilecek final Gerber paketi degildir. KiCad routing, ERC/DRC ve uretim ciktilari tamamlanmadan PCB ureticisine gonderilmemelidir.


