# Uzun Optik HÃ¼cre â€” CAD TaslaÄŸÄ± v2.7 (REV-B-002/009)

## Kapsam

UZUN_OPTIK_HUCRE_MEKANIK_OPTIK_SPEK_v2_7.md spekine gÃ¶re parametrik
OpenSCAD modeli. GÃ¶vde/cuvette gap ayrÄ±mÄ±nÄ± somutlaÅŸtÄ±rÄ±r.

## Dosyalar

- `CAD/uzun_optik_hucre_v2_7.scad` â€” parametrik kaynak (OpenSCAD)
- `CAD/uzun_optik_hucre_v2_7.stl` â€” 3D baskÄ±/CNC referans (2648 facet)
- `CAD/uzun_optik_hucre_v2_7_iso.png` â€” izometrik genel gÃ¶rÃ¼nÃ¼m

## Parametreler (SCAD dosyasÄ± baÅŸÄ±nda, kolayca deÄŸiÅŸtirilebilir)

| Parametre | DeÄŸer | Not |
|---|---:|---|
| govde_uzunluk | 300 mm | 250-350mm sÄ±nÄ±fÄ±, orta deÄŸer â€” parametrik |
| govde_genislik / yukseklik | 40 x 40 mm | Kare profil, montaj kolaylÄ±ÄŸÄ± |
| **cuvette_gap** | **0.6 mm** | **AKTÄ°F OPTÄ°K YOL â€” Gate A3 SABÄ°T, deÄŸiÅŸtirilmez** |
| sim_kalinlik | 0.6 mm | SS316 precision shim = cuvette_gap |
| pencere_cap | 10 mm | Quartz pencere Ã§apÄ± |
| pencere_kalinlik | 3 mm | |
| gaz_port_cap | 6 mm | GiriÅŸ/Ã§Ä±kÄ±ÅŸ port Ã§apÄ± |
| gaz_port_konum | 60 mm | UÃ§lardan port mesafesi â†’ 180mm port aralÄ±ÄŸÄ± |
| uv_yuva_cap/derinlik | 12 / 15 mm | UV kaynak yuvasÄ± |
| fotodiyot_yuva_cap/derinlik | 10 / 12 mm | D2/D3 + preamp kart yuvasÄ± |
| montaj_delik_cap | 4 mm | M4 montaj delikleri, 4 kÃ¶ÅŸe |
| preamp_konnektor_genislik/yukseklik | 15 / 10 mm | Preamp kablo Ã§Ä±kÄ±ÅŸ penceresi |

## YapÄ±sal DÃ¼zen (eksenel)

```
0mm                60mm        150mm (merkez)        240mm           300mm
 |                   |              |                    |               |
 |--montaj delik     |--gaz giriÅŸ   |--CUVETTE GAP        |--gaz Ã§Ä±kÄ±ÅŸ    |--montaj delik
 |                   |   portu      |  (0.6mm, merkez)    |   portu       |
 |                   |              |                     |               |
 |    [UV kaynak yuvasÄ±: 135-150mm] | [Fotodiyot yuvasÄ±: 150.6-162.6mm]   |
 |                                  |  + preamp konnektÃ¶r penceresi       |
```

UV kaynak yuvasÄ± (15mm derinlik) ve fotodiyot yuvasÄ± (12mm derinlik),
cuvette gap'in (merkez, 0.6mm) hemen iki yanÄ±nda â€” pencere kalÄ±nlÄ±ÄŸÄ±
(3mm) ile ayrÄ±lmÄ±ÅŸ. Toplam optik eksen uzunluÄŸu: 15+3+0.6+3+12=33.6mm,
300mm gÃ¶vdenin merkezinde.

## GÃ¶vde / Gap AyrÄ±mÄ±nÄ±n CAD'de GÃ¶sterimi

SCAD modelinde iki baÄŸÄ±msÄ±z parametre olarak tanÄ±mlandÄ±:
- `govde_uzunluk = 300` â†’ toplam mekanik paket boyu
- `cuvette_gap = 0.6` â†’ optik Ã¶lÃ§Ã¼m boÅŸluÄŸu

`govde_uzunluk` deÄŸiÅŸtirildiÄŸinde (Ã¶rn. 250 veya 350mm denemek iÃ§in)
`cuvette_gap` SABÄ°T 0.6mm kalÄ±r â€” sadece gaz port pozisyonlarÄ± ve
montaj delikleri orantÄ±lÄ± kayar. Bu, REV-B-009'un kabul kriteri olan
"gÃ¶vde uzunluÄŸu ve gap birbirinden baÄŸÄ±msÄ±z parametre" gereksinimini
karÅŸÄ±lar.

## Ãœretim NotlarÄ±

- GÃ¶vde malzemesi: Al 6061-T6, siyah anodize (UZUN_OPTIK_HUCRE_MEKANIK_OPTIK_SPEK_v2_7.md ile uyumlu)
- Cuvette gap: SS316 precision shim, Â±0.02mm tolerans (Gate A3'teki
  0.6mmÂ±20Âµm â†’ %3.3 Ã¶lÃ§Ã¼m hatasÄ± limiti)
- Pencereler: UV-grade fused silica (quartz), >90% geÃ§irgenlik @ 254nm
- Conta: FFKM (Kalrez) tercih

## AÃ§Ä±k Noktalar (sonraki iterasyon)

- O-ring kanallarÄ± henÃ¼z modele eklenmedi (pencere-gÃ¶vde arasÄ± sÄ±zdÄ±rmazlÄ±k)
- Preamp kart montaj vidalarÄ±/yuvasÄ± detaylandÄ±rÄ±lmadÄ±
- UV kaynak elektrik baÄŸlantÄ± geÃ§iÅŸi (gÃ¶vdeden dÄ±ÅŸarÄ±) tanÄ±mlanmadÄ±
- Gaz port dÄ±ÅŸ vida diÅŸi (fitting standardÄ± â€” M5 veya 10-32 UNF) seÃ§ilmedi

## Durum

REV-B-002/009: parametrik taslak HAZIR. DetaylandÄ±rma (O-ring,
fitting standardÄ±, preamp montaj) ile bench prototipe ilerletilebilir.


