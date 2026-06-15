# EVT PCB Fab Handoff v2.1

## Hedef

i-mode icine girecek dahili fotometri modulunun ilk EVT kartlarini uretmek.

## Fab release oncesi zorunlu teknik kosullar

1. `fotometri_254nm.kicad_sch` ile PCB guncellenir.
2. Tum footprintler gercek MPN ve paketlerle eslestirilir.
3. TIA/fotodiyot bolgesi HV/korona/ana guc hatlarindan fiziksel olarak uzak yerlestirilir.
4. Guard ring ve temiz analog bolge uygulanir.
5. Kesintisiz GND plane ve analog/dijital donus akimlari kontrol edilir.
6. V1/V2/V3 solenoid suruculeri low-side NMOS + flyback/TVS ile eklenir.
7. MAINBOARD_IF konnektoru v2.1 interface contract ile uyumlu atanir.
8. DRC/ERC temiz raporu alinmadan Gerber fab release yapilmaz.

## EVT kart adedi

Ilk siparis icin 5 adet PCBA onerilir.

| Kart | Kullanim |
|---|---|
| EVT-01 | Elektronik bring-up |
| EVT-02 | Firmware entegrasyon |
| EVT-03 | i-mode mekanik/pnomatik montaj |
| EVT-04 | 8 saat drift ve HV/EMI test |
| EVT-05 | Yedek / ariza analizi |

## Ureticiye verilecek dosyalar

- Gerber zip
- Drill dosyasi
- IPC netlist veya KiCad netlist
- Pick-place
- BOM MPN ve alternatif listesi
- Assembly drawing
- Fab notes
- Assembly notes
- DRC/ERC raporu

## Fab notlari

- TIA bolgesi no-clean flux kullanilsa bile temizlenebilir kalmalidir.
- Fotodiyot ve UV optik parcalar ESD ve kirlenmeye karsi korunmalidir.
- 10 Mohm ve uzeri feedback direncleri nem/flux hassas bolge olarak isaretlenmelidir.
- Valf surucu test padleri ve MAINBOARD_IF pinleri fixture ile erisilebilir olmalidir.

