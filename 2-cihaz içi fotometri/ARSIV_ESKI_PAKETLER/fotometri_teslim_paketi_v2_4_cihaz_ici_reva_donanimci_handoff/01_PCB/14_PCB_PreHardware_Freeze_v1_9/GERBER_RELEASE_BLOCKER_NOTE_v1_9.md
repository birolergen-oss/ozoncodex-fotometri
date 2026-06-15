# Gerber Release Blocker Note v1.9

Mevcut v1.8a paketinde Gerber dosyalari bulunur; ancak PCB layout icinde routing segmenti, via ve copper zone olmadigi icin bu Gerberler fab release olarak kullanilmamalidir.

## Kart ureticisine gondermeden once zorunlu adimlar
1. KiCad PCB editorunde tum netleri route et.
2. Analog ve dijital GND/power zone'larini ekle.
3. DRC/ERC raporlarini temizle.
4. Gerber, drill ve pick-place dosyalarini yeniden export et.
5. Gerber viewer ile katmanlari gozden gecir.
6. Fab/assembly notes dosyalarina revizyon, tarih ve onay kisilerini yaz.

Bu adimlar tamamlanmadan kart uretim siparisi verilmemelidir.
