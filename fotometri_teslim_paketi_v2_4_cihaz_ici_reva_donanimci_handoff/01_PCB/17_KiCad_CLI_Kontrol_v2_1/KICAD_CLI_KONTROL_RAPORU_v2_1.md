# KiCad CLI Kontrol Raporu v2.1

Tarih: 2026-05-17
KiCad CLI: 10.0.3

## Kontrol edilen dosyalar

| Dosya | Durum |
|---|---|
| `01_PCB/00_KiCad_Kaynak/fotometri_254nm.kicad_sch` | ERC/netlist export CLI ile rapor uretmedi |
| `01_PCB/06_PCB_Layout/fotometri_254nm_v1_8_complete.kicad_pcb` | DRC raporu uretildi |

## PCB sayisal durum

| Olcu | Deger |
|---|---:|
| Net tanimi | 19 |
| Footprint | 50 |
| Pad | 100 |
| Net bagli pad | 0 |
| Segment/track | 0 |
| Via | 0 |
| Zone | 0 |
| Edge.Cuts cizgisi | 4 |

## DRC sonucu

`DRC_fotometri_254nm_v1_8_complete_v2_1.rpt` dosyasi uretildi.

Ozet:

- 51 DRC ihlali/uyarisi bulundu.
- Uyarilarin ana nedeni footprint/library mismatch veya eksik footprint library kayitlari.
- KiCad DRC raporu `0 unconnected pads` diyor; ancak bu yanıltıcıdır, cunku padlerin net atamasi yoktur.
- PCB dosyasi su haliyle elektriksel routing tasimaz.

## ERC/netlist sonucu

`kicad-cli sch erc` ve `kicad-cli sch export netlist` komutlari cikis kodu `1` ile sonlandi ve rapor/netlist dosyasi uretmedi. Bu nedenle mevcut schematic dosyasi uretim netlist kaynagi olarak CLI ile dogrulanmis kabul edilmez.

## Uretim karari

Bu KiCad kontrolunden sonra karar degismemistir:

- EVT/prototip uretim sureci baslatilabilir.
- PCB fab release baslatilamaz.
- Mevcut Gerberler veya yeni exportlar uretime gonderilmemelidir.

## Fab release icin zorunlu kapanis

1. Schematic KiCad GUI'de acilip ERC calistirilacak.
2. Eksik/uyumsuz sembol ve footprint kutuphaneleri temizlenecek.
3. PCB, schematic'ten guncellenecek ve pad netleri atanacak.
4. Tum kritik komponentler gercek footprintleriyle yerlestirilecek.
5. TIA/fotodiyot bolgesi guard ring, analog izolasyon ve temizlenebilirlik kurallarina gore route edilecek.
6. Tum netler route edilecek, GND/power zone'lari doldurulacak.
7. DRC/ERC temiz raporu alinacak.
8. Yeni Gerber, drill, pick-place, BOM ve assembly drawing export edilecek.

