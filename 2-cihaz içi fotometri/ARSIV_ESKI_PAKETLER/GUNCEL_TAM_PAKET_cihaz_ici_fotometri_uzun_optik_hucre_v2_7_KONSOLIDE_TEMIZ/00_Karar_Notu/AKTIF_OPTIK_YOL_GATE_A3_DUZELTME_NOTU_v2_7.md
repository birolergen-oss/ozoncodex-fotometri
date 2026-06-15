# Aktif Optik Yol Gate A3 Duzeltme Notu - v2.7a

## Karar

Uzun optik hucre Rev-B mimarisi korunur, ancak aktif optik yol 100 mm degildir.

Guncel karar:

- Fiziksel optik hucre/govde boyu: 250-350 mm sinifi olabilir.
- Aktif optik yol / cuvette gap: 0.6 mm Gate A3 hedefi olarak korunur.
- Dogrulama araligi: 0.4-0.8 mm.
- 1 mm ve uzeri aktif yol, 120 ug/mL seviyesinde doyum riski tasir.

## Ayrim

Fiziksel hucre boyu; gaz giris/cikis portlari, montaj kulaklari, pencere tutuculari, conta yuvalari, UV kaynak ve dedektor mekaniklerini kapsayan toplam mekanik pakettir.

Aktif optik yol ise UV isiginin ozonlu gaz icinden gectigi net olcum boslugudur. Bu parametre Beer-Lambert olcum hassasiyetini ve doyum davranisini belirler.

Bu nedenle Rev-B uzun hucre mimarisi su sekilde devam eder:

- Ayrik uzun mekanik hucre
- Ayrik kontrol/olcum PCB'si
- Ekranli kablo/konnektor
- Optik hucre icinde 0.6 mm aktif olcum boslugu

## TIA karari icin etkisi

0.6 mm aktif yol korundugu icin fotodiyot sinyal seviyesi uzun yol varsayimina gore daha yuksek kalir. TIA kazanci ve ADC araligi 1-120 ug/mL araliginda doyuma girmeyecek sekilde secilmelidir.

TIA/preamp konumu icin ana tercih hala optik hucreye yakin kucuk preamp kartidir. Bu karar kablo kapasitansi, EMI ve dusuk seviyeli fotodiyot akimi nedeniyle avantajlidir.




