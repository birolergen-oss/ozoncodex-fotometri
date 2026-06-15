# v1.4 Donanım Genişletme Raporu

Geri bildirim: Dosyada donanım bilgisi azdı. Bu nedenle pakete ayrı bir donanım tasarım dosyası ve destek tabloları eklendi.

## Eklenen ana klasör

`01_PCB/08_Donanim_Tasarim_Dosyasi_v1_4/`

## Eklenen içerik

- Donanım tasarım dosyası DOCX/MD
- Hardware requirements tablosu
- Test point map
- Power budget
- Analog frontend hesap özeti
- Detaylı konektör pinout
- PCB DRC/ERC/üretim çıkış checklist
- BOM/MPN düzeltme notları

## Kritik uyarılar

- U2 opamp MPN/footprint eşleşmesi üretim öncesi doğrulanmalıdır.
- TIA fotodiyot polaritesi ve bias stratejisi bench testte doğrulanmalıdır.
- Paket EVT/prototip seviyesindedir; üretim için Gerber/drill/pick-place/assembly drawing ve DRC/ERC çıktıları gereklidir.
