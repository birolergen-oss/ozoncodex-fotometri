# Cihaz Ici Rev-A Donanimci Teslim Notu v2.4

## Amac

Bu paket, 0.1-80 arasi olcum hedefli cihaz ici UV fotometrik ozon modulunun Rev-A donanim, PCB ve mekanik tasarim islerini baslatmak icin hazirlanmistir.

## Teslim kapsami

| Ekip | Teslim edilen ana icerik |
|---|---|
| Donanimci | Sistem mimarisi, i-mode arayuzu, valf/flow/UV kaynak gereksinimleri |
| PCB tasarimci | Net atanmis routing draft, DRC raporu, closure plan, unassigned pad listesi |
| Mekanik modelci | Ic hacim referansi, bracket/hortum/egzoz brief'i, Rev-A blok yerlesim SVG |
| Test/QA | EVT acceptance matrix, gate matrix, acil aksiyon listesi |

## PCB tasarimci icin durum

Baslangic dosyasi:

`01_PCB/18_Routing_Draft_v2_2/fotometri_254nm_v2_2_net_assigned_routing_draft.kicad_pcb`

Durum:

- 50 footprint
- 100 pad
- 83 net atanmis pad
- 17 net atanmamis pad
- 0 track
- 0 via
- 0 copper zone

Bu dosya uretim dosyasi degil, routing baslangic dosyasidir.

## Mekanik modelci icin durum

Rev-A karar dosyalari:

- `03_Mekanik_Optik/10_Cihaz_Ici_RevA/CIHAZ_ICI_OLCU_REFERANSI_REVA.md`
- `03_Mekanik_Optik/10_Cihaz_Ici_RevA/BRACKET_HORTUM_EGZOZ_YERLESIM_REVA.md`
- `03_Mekanik_Optik/10_Cihaz_Ici_RevA/CIHAZ_ICI_BLOK_YERLESIM_REVA.svg`

Mekanik blok model baslatilabilir. Gercek kalip/parca uretimi icin CAD detaylari, toleranslar ve parca secimleri kapanmalidir.

## Kapanmadan ureticiye gidilmeyecek maddeler

1. Unassigned pad listesi sifirlanacak.
2. Schematic ERC temizlenecek.
3. PCB DRC temizlenecek.
4. Gercek routing, via ve copper zone tamamlanacak.
5. Analog fotometri bolgesi guard ring/shielding ile korunacak.
6. Gerber/drill/BOM/pick-place ciktilari yeni revizyondan alinacak.
7. Rev-A mekanik blok CAD gozden gecirilecek.

## Son karar

Paket donanimci/PCB tasarimci/mekanik modelciye gonderime hazirdir. PCB ureticisine dogrudan gonderilmemelidir.

