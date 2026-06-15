# ONCE BUNU OKU - Cihaz Ici Fotometri Rev-B v2.7

Bu teslim paketi, cihaz ici UV fotometrik ozon olcum modulunun guncel ana mimarisidir.

## Ana karar

PCB ustu 2 mm mini optik hucre ana uretim yolu olmaktan cikarildi.

Yeni ana uretim yolu:

- Ayrik uzun optik hucre
- Ayrik kontrol/olcum PCB'si
- Optik hucreye yakin TIA/preamp
- Hucre ile PCB arasinda kisa ve ekranli kablo/konnektor
- Sicaklik, basinc, debi ve guvenlik interlock girisleri

## Hedef boyut

- Fiziksel optik hucre: 250-350 mm sinifi
- Ilk aktif optik yol hedefi: 0.6 mm Gate A3
- Dogrulama araligi: 0.4-0.8 mm; 1 mm ve uzeri 120 ug/mL seviyesinde doyum riski tasir

Not: Fiziksel hucre boyu ile aktif optik yol ayni sey degildir. Aktif yol, UV isiginin gaz icinden olcum yaptigi net mesafedir.

## Eski kompakt PCB dosyalari

v2.4/v2.5 kompakt PCB ve mini hucre dosyalari arsiv/referans niteligindedir.

Bu dosyalar:

- PCB ureticisine final Gerber olarak gonderilmemelidir.
- Uzun optik hucre Rev-B mimarisinin final PCB'si sayilmamalidir.
- Sadece elektronik bloklar, net isimleri ve onceki kararlar icin referans olarak kullanilmalidir.

## Donanimci icin beklenen cikti

Donanimci/PCB tasarimci asagidaki kararlarla yeni Rev-B tasarimi kapatmalidir:

- Uzun optik hucre mekanigi
- UV kaynak ve fotodetektor yerlesimi
- TIA/preamp'in hucre ucu kucuk kartta mi, ana PCB uzerinde mi olacagi
- Ekranli kablo ve konnektor pinout'u
- Sinyal, guc ve gaz/UV guvenlik ayrimi
- ERC/DRC temiz yeni KiCad tasarimi
- Final Gerber, drill, BOM, pick-place ve assembly ciktilari

## Uretim durumu

Bu paket donanimciya, PCB tasarimciya ve mekanik modelciye verilebilir.

PCB ureticisine dogrudan verilecek final Gerber paketi degildir.





