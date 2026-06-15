# Uzun Optik HÃ¼cre â€” CAD DetaylandÄ±rma v2.7 KONSOLIDE (REV-B-002/009)

## Kapsam

v2.7 taslaÄŸÄ±ndaki 4 aÃ§Ä±k nokta bu sÃ¼rÃ¼mde detaylandÄ±rÄ±ldÄ±:
1. O-ring kanallarÄ± (pencere-gÃ¶vde sÄ±zdÄ±rmazlÄ±k)
2. Preamp kart montaj yuvasÄ± ve vida delikleri
3. UV kaynak elektrik kablo geÃ§iÅŸ kanalÄ±
4. Gaz port fitting standardÄ± (10-32 UNF, 6mm tube)

**Aktif optik yol (cuvette gap) = 0.6mm â€” Gate A3, DEÄžÄ°ÅžMEDÄ°.**

## Dosyalar

- `CAD/uzun_optik_hucre_v2_7_konsolide.scad` â€” parametrik kaynak (OpenSCAD)
- `CAD/uzun_optik_hucre_v2_7_konsolide.stl` â€” 3D baskÄ±/CNC referans (430 facet)
- `CAD/uzun_optik_hucre_v2_7_konsolide_iso.png` â€” izometrik gÃ¶rÃ¼nÃ¼m

---

## 1. O-ring KanallarÄ±

Her quartz pencerenin gÃ¶vdeye bakan yÃ¼zÃ¼nde, pencereyi Ã§evreleyen
halka kanal:

| Parametre | DeÄŸer |
|---|---:|
| Kanal derinliÄŸi | 1.0 mm |
| Kanal geniÅŸliÄŸi | 1.5 mm |
| Kanal Ã§apÄ± (pencere etrafÄ±nda) | ~12 mm (pencere_cap + 2) |

**Malzeme:** FFKM (Kalrez) O-ring â€” UZUN_OPTIK_HUCRE_MEKANIK_OPTIK_SPEK_v2_7.md
ile uyumlu (ozon direnÃ§li, silikon/Viton YASAK).

**Not:** AS568 standart O-ring boyutlarÄ±ndan pencere Ã§apÄ±na (Ã˜10mm)
en yakÄ±n seri (Ã¶rn. AS568-010 sÄ±nÄ±fÄ±, IDâ‰ˆ9.25mm) Ã¼retim aÅŸamasÄ±nda
kesinleÅŸtirilecek â€” kanal boyutlarÄ± o seÃ§ime gÃ¶re ince ayar
gerektirebilir.

---

## 2. Preamp Kart Montaj YuvasÄ±

Fotodiyot yuvasÄ±nÄ±n (D2/D3) hemen Ã¼stÃ¼nde, gÃ¶vde Ã¼st yÃ¼zeyine
gÃ¶mÃ¼lÃ¼ dikdÃ¶rtgen cep:

| Parametre | DeÄŸer |
|---|---:|
| Cep boyutu | 35 x 25 mm |
| Cep derinliÄŸi | PCB kalÄ±nlÄ±ÄŸÄ± (1.6mm) + 1mm boÅŸluk |
| Montaj vidalarÄ± | 4x M2.5, kÃ¶ÅŸelerden 3mm |

Bu boyut TIA_KONUM_KARARI_v2_7.md'deki preamp kart bileÅŸen listesiyle
(D2/D3, U2/OPA2188, Rf/Cf, R1/R2, GNDA yÄ±ldÄ±z) uyumlu â€” 35x25mm,
SOIC-8 + 2x TO-5 fotodiyot soketi + pasif bileÅŸenler iÃ§in yeterli
alan saÄŸlar.

Preamp kart, fotodiyot yuvasÄ±nÄ±n (D2/D3 optik eksende) hemen Ã¼stÃ¼nde
konumlanarak fotodiyot-TIA mesafesini minimumda tutar
(TIA_KONUM_KARARI_v2_7.md gerekÃ§esiyle uyumlu: <10mm hedefi).

---

## 3. UV Kaynak Elektrik Kablo GeÃ§iÅŸ KanalÄ±

UV kaynak yuvasÄ±nÄ±n (gÃ¶vde iÃ§i) Ã¼stÃ¼nden gÃ¶vde Ã¼st yÃ¼zeyine Ã§Ä±kan
dikey kanal:

| Parametre | DeÄŸer |
|---|---:|
| Kanal Ã§apÄ± | 3 mm |
| Konum | UV kaynak yuvasÄ±nÄ±n merkezi Ã¼stÃ¼ |

Bu kanal, UV_EN/UV_PWM besleme kablosunun gÃ¶vde dÄ±ÅŸÄ±na (ana PCB'nin
BÃ¶lge 2 â€” UV sÃ¼rÃ¼cÃ¼ bÃ¶lgesine, PCB_ELEKTRONIK_MIMARI_BLOK_DIYAGRAMI_v2_7.md)
Ã§Ä±kÄ±ÅŸÄ±nÄ± saÄŸlar. Kablo geÃ§iÅŸinde IP-rated kablo rakoru (gland)
kullanÄ±lmasÄ± Ã¶nerilir â€” ozon/nem sÄ±zÄ±ntÄ±sÄ±nÄ± Ã¶nlemek iÃ§in.

---

## 4. Gaz Port Fitting StandardÄ±

| Parametre | DeÄŸer |
|---|---:|
| Ä°Ã§ kanal Ã§apÄ± | 6 mm (6mm OD tube referansÄ±) |
| DiÅŸ standardÄ± | 10-32 UNF |
| DiÅŸ derinliÄŸi | 8 mm |

**Aday fitting:** 6mm tube Ã— 10-32 UNF push-to-connect (PA/PTFE
gÃ¶vde) â€” piyasada yaygÄ±n, ozon direnÃ§li PTFE/PA malzeme seÃ§enekleri
mevcut. Modelde diÅŸ profili basitleÅŸtirilmiÅŸ (anma Ã§apÄ± gÃ¶sterimi);
gerÃ§ek diÅŸ CNC takÄ±m yolunda standart 10-32 UNF tap ile iÅŸlenecek.

**Uyumluluk:** SATIN_ALMA_LISTESI_ON_BOM_v2_7.csv'deki "EkranlÄ±
kablo + KonnektÃ¶r seti" kalemiyle birlikte, gaz hattÄ± konnektÃ¶rleri
iÃ§in bu standart BOM'a eklenmeli.

---

## GÃ¶vde / Gap AyrÄ±mÄ± â€” DoÄŸrulama (REV-B-009)

v2.7 KONSOLIDE'de eklenen tÃ¼m detaylar (O-ring, preamp yuvasÄ±, kablo kanalÄ±,
gaz port diÅŸi) `govde_uzunluk` parametresine gÃ¶re konumlanÄ±r;
`cuvette_gap=0.6mm` bu detaylardan etkilenmez ve sabit kalÄ±r.
GÃ¶vde uzunluÄŸu 250-350mm aralÄ±ÄŸÄ±nda deÄŸiÅŸtirildiÄŸinde:
- Gaz port pozisyonlarÄ± ve montaj delikleri orantÄ±lÄ± kayar
- Preamp yuvasÄ± ve UV kablo kanalÄ±, optik eksene gÃ¶re (cuvette gap
  merkez alÄ±narak) sabit kalÄ±r
- Cuvette gap = 0.6mm DEÄžÄ°ÅžMEZ

REV-B-009 kabul kriteri karÅŸÄ±landÄ±.

---

## HÃ¢lÃ¢ AÃ§Ä±k (sonraki iterasyon â€” prototip/bench Ã¶ncesi)

- O-ring gerÃ§ek AS568 seri numarasÄ± ve tedarik (madde 1 notu)
- IP-rated kablo rakoru seÃ§imi (UV kablo kanalÄ± iÃ§in)
- Preamp kart ÅŸematik/layout (REV-B-005 ile birlikte) â€” bu yuva
  preamp PCB boyutunu (35x25mm) sÄ±nÄ±rlÄ±yor, PCB tasarÄ±mcÄ± bu
  sÄ±nÄ±rla Ã§alÄ±ÅŸmalÄ±
- Gaz port diÅŸ toleransÄ± ve sÄ±zdÄ±rmazlÄ±k testi (conta + diÅŸ
  birlikte test edilmeli)

## Durum

REV-B-002/009: **4 aÃ§Ä±k nokta detaylandÄ±rÄ±ldÄ±.** Model bench
prototip iÃ§in CNC/3D baskÄ±ya hazÄ±r; O-ring/kablo rakoru tedarik
kararlarÄ± ile birlikte Ã¼retim Ã§izimine geÃ§ilebilir.


