# PCB Routing + DRC/ERC Closure Plan - v2.3

## Durum

Mevcut v2.2 dosyasi routing draft olarak kabul edilmektedir. Uretime gonderilmeyecektir.

## Kapanis hedefi

PCB fab release icin asagidaki kosullar kapanmadan uretim baslatilmayacaktir:

1. Tum unassigned pad/net sorunlari kapatilacak.
2. ERC temizlenecek.
3. DRC temizlenecek.
4. Gercek routing yapilacak.
5. GND/power plane duzeni tamamlanacak.
6. Analog fotometri bolgesi parazitten korunacak.
7. Yeni Gerber/drill/BOM/pick-place ciktilari alinacak.

## Kritik routing prensipleri

| Bolge | Karar |
|---|---|
| Fotodiyot/ADC | Fotometri hucresine en yakin konumda, kisa hat |
| UV kaynak surucu | Hucreye yakin ama dedektor hattindan izole |
| Ana MCU | Orta bolge |
| Guc bolumu | Arka/sag uzak bolge |
| Valf suruculer | Gaz/valf bolgesine yakin |
| HV/ozon jeneratör hatti | Analog olcumden minimum 80 mm uzak tercih edilir |
| Analog ground | Dijital/power ground ile kontrollu baglanacak |

## DRC/ERC kapanis kontrol listesi

- [ ] Unassigned pad listesi sifirlandi.
- [ ] ERC critical error yok.
- [ ] DRC critical error yok.
- [ ] Tum netler bagli.
- [ ] Fotodiyot hattinda guard ring/shielding uygulandi.
- [ ] ADC referans ve analog ground donus yollari kontrol edildi.
- [ ] UV surucu akim yollari dedektor hattindan uzak tutuldu.
- [ ] Valf/fan/guc anahtarlama hatlari analog bolgeden uzak tutuldu.
- [ ] GND plane ve power plane gozden gecirildi.
- [ ] Gerber/drill cikti seti alindi.
- [ ] BOM ve pick-place ciktilari guncellendi.
- [ ] Revizyon notu eklendi.

## Teslim ciktilari

- Temiz DRC raporu
- Temiz ERC raporu
- Guncel schematic PDF
- Guncel PCB layout PDF
- Gerber dosyalari
- Drill dosyalari
- BOM
- Pick-place dosyasi
- Revizyon notu

## Not

Bu dokuman bir kapanis plani ve tasarim brief'idir. PCB routing isleminin kendisi KiCad uzerinde elektronik/PCB tasarimci tarafindan tamamlanmalidir.
