# Routing Draft Notu v2.2

## Amac

Bu klasor, tasarimcinin bos PCB dosyasindan baslamamasi icin hazirlanan net atanmis routing taslagini icerir.

## Uretilen dosyalar

- `fotometri_254nm_v2_2_net_assigned_routing_draft.kicad_pcb`
- `DRC_net_assigned_routing_draft_v2_2.rpt`
- `UNASSIGNED_PADS_v2_2.csv`

## Yapilan islem

`01_PCB/00_KiCad_Kaynak/fotometri_254nm.net` dosyasindaki komponent pin-net bilgileri okunarak `fotometri_254nm_v1_8_complete.kicad_pcb` dosyasindaki footprint padlerine net atamasi yapildi.

## Sayisal durum

| Olcu | Once | v2.2 routing draft |
|---|---:|---:|
| Footprint | 50 | 50 |
| Pad | 100 | 100 |
| Net atanmis pad | 0 | 83 |
| Net atanmamis pad | 100 | 17 |
| Track/segment | 0 | 0 |
| Via | 0 | 0 |
| Copper zone | 0 | 0 |

## Kalan tasarim isi

Bu dosya uretime gonderilecek PCB degildir. Tasarimcinin KiCad GUI'de yapmasi gerekenler:

1. `UNASSIGNED_PADS_v2_2.csv` icindeki 17 padin neden net alamadigini kontrol etmek.
2. Footprint library mismatch uyarilarini temizlemek veya bilincli local override olarak imzalamak.
3. TIA/fotodiyot bolgesi yerlesimini mekanik optik hucreye gore netlestirmek.
4. Tum netleri manuel/kuralli route etmek.
5. GND ve power copper zone'lari olusturmak.
6. Guard ring ve analog kacagi azaltan temizlenebilir bolgeyi tasarlamak.
7. DRC/ERC temiz raporu almak.
8. Gerber, drill, pick-place ve assembly ciktilarini yeni dosyadan almak.

## Uretim karari

Bu v2.2 dosyasi, tasarimci incelemesi ve routing icin baslangic dosyasidir. PCB ureticisine dogrudan gonderilmemelidir.

