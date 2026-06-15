# 2 - Cihaz Ici Fotometri

Bu klasor, i-mode / WellOzone tipi ana cihaz icine entegre edilecek UV fotometrik ozon olcum modulunun calismasidir.

## Guncel ana teslim

| Paket | Durum | Not |
|---|---|---|
| `DONANIMCIYA_VERILECEK_UZUN_OPTIK_HUCRE_REV_B_cihaz_ici_fotometri_v2_7.zip` | Guncel ana teslim | Donanimci, PCB tasarimci ve mekanik modelciye verilecek uzun optik hucre Rev-B paketi |
| `UZUN_OPTIK_HUCRE_REV_B_cihaz_ici_fotometri_v2_7/` | Guncel ana calisma klasoru | PCB ustu mini hucre yerine ayrik uzun optik hucre + ayrik kontrol PCB karari |
| `UZUN_OPTIK_HUCRE_REV_B_cihaz_ici_fotometri_v2_7.zip` | Guncel kaynak paket | Rev-B kaynak/arsiv ZIP'i |

## Arsiv / eski paketler

| Paket | Durum | Not |
|---|---|---|
| `fotometri_teslim_paketi_v2_0_cihaz_ici_autocal.zip` | Arsiv / kaynak | Cihaz ici auto-zero/autocal mimari baslangici |
| `fotometri_teslim_paketi_v2_1_uretime_baslama.zip` | Arsiv / ara surum | Eski uretime baslama karar katmani |
| `fotometri_teslim_paketi_v2_2_routing_draft.zip` | Arsiv / ara surum | Eski kompakt PCB routing draft katmani |
| `fotometri_teslim_paketi_v2_4_cihaz_ici_reva_donanimci_handoff.zip` | Arsiv / superseded | Kompakt/mini hucre donanimci paketi; Rev-B sonrasi ana teslim degil |
| `DONANIMCIYA_VERILECEK_cihaz_ici_fotometri_v2_4.zip` | Arsiv / superseded | Rev-B uzun hucre karari sonrasi ana teslim degil |
| `fotometri_v2_4_gate_a3_pcb_duzeltme/` | Arsiv / referans | Kompakt PCB duzeltme calismasi; final uzun hucre PCB'si degil |
| `PCB_URETICI_RELEASE_HAZIRLIK_cihaz_ici_fotometri_v2_5/` | Arsiv / release sablonu | Kompakt hucre uzerinden hazirlanmis sablon; Rev-B sonrasi PCB uretici paketi degil |

## Mimari karari

13.06.2026 itibariyla ana uretim yonu degistirildi:

- Eski ana yol: PCB ustu 2 mm mini optik hucre.
- Yeni ana yol: ayrik uzun optik hucre + ayrik kontrol/olcum PCB'si.

2 mm mini hucre artik ana uretim yolu degildir; sadece kompakt/deneysel alternatif olarak tutulur.

Rev-B hedefi BMT/Ozonosan tarzina yakin uzun analizor hucre mimarisidir:

- Fiziksel hucre: 250-350 mm sinifi.
- Ilk aktif optik yol hedefi: 0.6 mm Gate A3.
- Dogrulama araligi: 0.4-0.8 mm; 1 mm ve uzeri 120 ug/mL seviyesinde doyum riski tasir.
- TIA/preamp'in optik hucreye yakin kucuk kartta olmasi onerilir.

## Gonderim karari

- Donanimciya gonderim: hazir
- PCB tasarimciya gonderim: hazir
- Mekanik modelciye gonderim: hazir
- PCB ureticisine gonderim: hazir degil

PCB ureticisine gonderim icin yeni uzun optik hucre mimarisine gore routing, temiz ERC/DRC, Gerber, drill, BOM ve pick-place ciktilari tamamlanmalidir.





