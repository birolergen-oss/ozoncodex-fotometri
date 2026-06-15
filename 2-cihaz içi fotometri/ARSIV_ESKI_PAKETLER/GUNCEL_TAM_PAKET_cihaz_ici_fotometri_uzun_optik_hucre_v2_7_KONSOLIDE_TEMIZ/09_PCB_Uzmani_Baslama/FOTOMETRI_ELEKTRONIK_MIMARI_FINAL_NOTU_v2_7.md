# Fotometri Elektronik Mimari Final Notu

Proje: Ozon terapi cihazi ici otomatik zero/purge/self-check destekli UV fotometri modulu
Surum: v2.7 - PCB uzmani ise baslama paketi

## 1. Temel hedef

Bu PCB, ozon terapi cihazi icinde O2/O3 gaz karisimindaki ozon konsantrasyonunu UV fotometri prensibiyle olcmek icin tasarlanacaktir. Ana birim ug/ml O3 olacaktir. Fotometri olcumu, O2 flush ile auto-zero yaptiktan sonra ozon uretimi sirasinda surekli izleme icin kullanilacaktir.


## 1.1 Olcum hedefi ve optik yol karari

- Aktif optik yol / cuvette gap: 0.6 mm Gate A3.
- Olcum araligi: 1-120 ug/mL O3.
- Fiziksel optik hucre govdesi 250-350 mm sinifi olabilir.
- Fiziksel govde boyu ile aktif optik yol ayni sey degildir; PCB ve optik tasarimda bu iki deger karistirilmamalidir.
- 0.4 / 0.6 / 0.8 mm aktif yol shimleri dogrulama icin kullanilabilir; 1.0 mm sadece doyum siniri kontrolu icindir.

## 2. UV kaynak surucusu

PCB uzerinde UV kaynak surucusu bulunacaktir.

- UV LED kullanilirsa: 1 adet UV LED constant-current driver.
- UV lamba kullanilirsa: LED driver degil, secilecek UV lambaya uygun lamba surucusu.
- Nihai secim optik hucre, UV kaynak dalga boyu ve tedarik durumuna gore yapilacaktir.
- Tercih edilen mimari: 254 nm civari UV kaynak, PWM/enable kontrolu ve hata izleme opsiyonu.

PCB'de LED/lamba surucu bolgesi opsiyonel olacak sekilde ayrilmalidir. UV kaynak surucusu analog fotodiyot olcum bolgesinden uzak tutulmalidir.

## 3. UV fotodiyot hassas analog olcum kanali

Fotodiyot tek basina ana PCB'ye uzun hatla tasinmayacaktir. Fotodiyot olcum zinciri su sekilde dusunulmelidir:

Fotodiyot -> TIA/preamp -> filtre -> ADC veya dusuk empedansli analog cikis

Tercih:

- TIA/preamp optik hucreye yakin kucuk kartta veya ana PCB'nin optik hucreye en yakin analog bolgesinde olmalidir.
- Fotodiyot - TIA girisi arasi hat mumkun oldugunca kisa tutulmalidir.
- Guard ring ve temiz analog GND uygulanmalidir.
- Ana PCB'ye uzun mesafe tasinacaksa dusuk empedansli analog sinyal veya dijitallestirilmis veri tasinmalidir.

## 4. Haberlesme opsiyonlari

RS485, CAN ve UART'in ucu birden zorunlu degildir. i-mode ana kart entegrasyonuna gore nihai arayuz secilecektir.

PCB'de opsiyonel footprint olarak birakilmasi onerilir:

- UART TTL: gelistirme ve servis icin
- RS485: endustriyel kablo mesafesi icin
- CAN: ana kart mimarisi CAN tabanliysa

Nihai uretimde kullanilmayan transceiver BOM'dan dusurulebilir.

## 5. Valf suruculeri

PCB'de 3 adet solenoid valf surucusu bulunacaktir:

- V_SAMPLE: numune/ozon bypass hatti
- V_ZERO: O2 flush / zero hatti
- V_PURGE: bypass, tahliye veya purge hatti

Suruculer secilecek solenoid valf akimina uygun tasarlanmalidir. Her surucude minimum su korumalar dusunulmelidir:

- MOSFET low-side driver veya uygun high-side mimari
- Flyback diyot veya TVS/snubber
- Ayrik valf besleme ve logic izolasyon/filtreleme
- Valf durumunun firmware tarafindan izlenebilmesi icin opsiyonel diagnostic input

## 6. Sensor girisleri

PCB'de asagidaki girisler bulunmalidir:

- BasinÃ§ sensoru girisi: analog veya I2C/SPI opsiyonlu
- Sicaklik sensoru girisi: optik hucre / gaz sicakligi icin
- Debi sensoru veya FLOW_OK dijital girisi: akisin varligini dogrulamak icin
- Ozon destructor / tahliye / guvenlik interlock girisi: destructor hazir degilse ozon uretimi kilitlenecek

## 7. Guvenlik ve interlock mantigi

Asagidaki hata durumlari ana karta bildirilmeli ve gerekirse ozon uretimi durdurulmalidir:

- UV kaynak hatasi
- Fotodiyot/TIA saturasyon veya kopukluk
- Auto-zero basarisiz
- FLOW_OK yok
- BasinÃ§ limiti disi
- Sicaklik limiti disi
- Destructor/tahliye interlock hatasi
- Valf surucu hatasi

## 8. PCB bolgelendirme

Onerilen bolgeler:

1. Optik/TIA analog bolge
2. UV surucu bolgesi
3. MCU/ADC/dijital islem bolgesi
4. Haberlesme transceiver bolgesi
5. Valf/power driver bolgesi
6. Konnektor ve harness bolgesi

Analog bolge; valf suruculeri, DC/DC, UV driver ve dijital haberlesme hatlarindan uzak tutulmalidir.

## 9. Baslanabilirlik durumu

Bu dosya mimari baslangic dokumanidir. Bu bilgilerle sematik tasarima baslanabilir. Final uretim icin su ciktilar ayrica tamamlanacaktir:

- Net parca secimi
- MPN'li BOM
- KiCad sematik
- KiCad PCB layout
- ERC/DRC
- Gerber
- Drill
- Pick-place
- Uretim test proseduru



