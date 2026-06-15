# Harici Analizor Routing Draft Notu v1.10

## Yapilan islem

`01_PCB/00_KiCad_Kaynak/fotometri_254nm.net` dosyasindaki komponent pin-net bilgileri okunarak mevcut PCB taslagina net atamasi yapildi.

## Sayisal durum

| Olcu | Once | v1.10 draft |
|---|---:|---:|
| Footprint | 50 | 50 |
| Pad | 100 | 100 |
| Net atanmis pad | 0 | 83 |
| Net atanmamis pad | 100 | 17 |
| Track/segment | 0 | 0 |
| Via | 0 | 0 |
| Copper zone | 0 | 0 |

## Uyarilar

Bu dosya uretime gonderilecek PCB degildir. Donanimci/PCB tasarimci icin routing baslangic dosyasidir.

## Kalan isler

- `UNASSIGNED_PADS_v1_10.csv` icindeki 17 pad kontrol edilecek.
- TIA bolgesi pA/nA seviyesindeki sinyaller icin temiz, kisa, guard ringli ve yikanabilir tasarlanacak.
- Referans ve olcum fotodiyot optik hizalamasi mekanik hucreyle birlikte kontrol edilecek.
- Harici analizor kutusundaki guc, ekran, servis ve alarm portlari konumlandirilacak.
- DRC/ERC temizlenmeden Gerber cikisi kullanilmayacak.

