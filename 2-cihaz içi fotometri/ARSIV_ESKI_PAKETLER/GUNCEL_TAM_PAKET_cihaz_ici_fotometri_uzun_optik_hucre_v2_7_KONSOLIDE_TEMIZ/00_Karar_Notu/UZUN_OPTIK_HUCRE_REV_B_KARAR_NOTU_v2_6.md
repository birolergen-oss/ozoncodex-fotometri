# Uzun Optik Hucre Rev-B Karar Notu - Cihaz Ici Fotometri v2.7

## Karar

Cihaz ici fotometri calismasinda ana mimari degistirildi:

Eski ana yol:

- PCB ustu mini/kompakt optik hucre
- 2 mm aktif optik yol
- Optik hucre ve elektronik ayni PCB uzerinde

Yeni ana yol:

- AyrÄ± uzun optik hucre
- AyrÄ± kontrol/olcum PCB'si
- UV kaynak ve fotodetektorler optik hucre uclarinda
- Hucre ile PCB arasinda kisa, ekranli kablo/konnektor

Bu karar BMT/Ozonosan tip uzun analizor hucre referansi dikkate alinarak verilmistir.

## Neden Degisiklik Yapildi

Referans gorseldeki BMT 592 sinifi ozon analizor yapisi, uzun fiziksel optik govde ve ayrik elektronik kart mimarisi kullanmaktadir. Bu yapi:

- Dusuk konsantrasyon hassasiyetini artirir.
- Medikal ozon araliginda daha kararlÄ± fotometrik olcum saglar.
- Optik hucreyi gaz/UV/kirlenme bolgesi olarak elektronik karttan ayirir.
- Servis, temizlik ve optik hizalama icin daha gercekci bir mimari sunar.

## Rev-B Hedef Optik Yol

Ilk Rev-B hedefi:

- Fiziksel optik govde: yaklasik 250-350 mm sinifi
- Aktif optik yol: 0.6 mm Gate A3 hedefi
- Kontrol araligi: 0.4-0.8 mm; 1 mm ve uzeri 120 ug/mL seviyesinde doyum riski tasir

Not: Fiziksel hucre boyu ile aktif optik yol ayni sey degildir. Fiziksel govde 250-350 mm olabilir; aktif olcum boslugu 0.6 mm kalir.

## 2 mm Mini Hucre Statusu

2 mm PCB ustu mini hucre artik ana uretim yolu degildir.

Yeni status:

- Kompakt alternatif / deneysel varyant
- Yuksek konsantrasyon veya alan kisiti olan uygulama icin saklanabilir
- Rev-B uzun hucre kapanmadan uretim ana yolu olarak kullanilmayacak

## Yeni Sistem Mimarisi

1. Uzun optik hucre
   - Siyah anodize alÃ¼minyum veya ozona uyumlu opak govde
   - UV gecirgen pencere/quartz arayuzler
   - Gaz giris/cikis portlari
   - Optik eksen boyunca UV kaynak ve olcum dedektoru

2. Kontrol/olcum PCB'si
   - UV kaynak surucu
   - Referans/olcum fotodiyot TIA devresi
   - ADC, STM32 kontrol, sicaklik/basinc/debi girisleri
   - i-mode ana kart arayuzu

3. Kablo/konnektor
   - Fotodiyot/TIA sinyalleri icin kisa ve ekranli baglanti
   - Tercihen TIA optik hucreye yakin konumlandirilir
   - UV kaynak gucu ve sensor sinyali ayrik kablo gruplariyla tasinir

## Uretim Etkisi

PCB uretici release hazirlik dosyasi bu karar sonrasi final sayilamaz. PCB yeniden mimariye gore ele alinmalidir:

- PCB ustu optik blok yerlesimi kaldirilacak veya opsiyonel olacak.
- Uzun hucre konnektorleri ve ekranli kablo cikislari eklenecek.
- Fotodiyot TIA kart uzerinde mi, hucre ucu kÃ¼Ã§Ã¼k preamp kartinda mi olacak karar verilecek.
- Mekanik CAD uzun hucre icin bastan hazirlanacak.

## Karar Ozeti

Ana uretim yolu:

**Uzun optik hucre + ayrÄ± kontrol PCB**

Ana referans:

**BMT/Ozonosan tarzÄ± uzun analizor hucre mimarisi**






