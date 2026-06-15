# POP16 Fotometri Modülü - Donanım Tasarım Dosyası v1.4

Bu dosya, v1.3c paketindeki donanım bilgisini genişletmek için hazırlanmıştır. Amaç, elektronik tasarımcı, PCB tasarımcı, mekanik tasarımcı ve ozon jeneratörü entegrasyon ekibinin aynı teknik referans üzerinden çalışmasıdır.

## 1. Donanım tasarım hedefi

Fotometri modülü, ozon jeneratörünün gaz hattından alınan numunedeki ozon konsantrasyonunu 254 nm UV absorbans yöntemiyle ölçer. Modül iki fotodiyot kanalı kullanır:

- REF kanalı: lamba şiddeti ve yaşlanma takibi için referans ışık kanalı.
- MEAS kanalı: optik gaz hücresinden geçen ışık kanalı.

Ana donanım hedefleri:

| Parametre | Hedef / öneri |
|---|---|
| Ölçüm yöntemi | 254 nm UV absorbans, Beer-Lambert / NIST kesit alanı ile hesap |
| Hedef aralık | EVT için 0-10 ppm; üretim hedefi müşteri gereksinimine göre netleşecek |
| Fotodiyot | Hamamatsu S12742-254 veya birebir onaylı muadil |
| Analog ön uç | İki kanallı TIA, düşük bias akımlı zero-drift opamp |
| MCU | STM32G431CBU6 veya aynı pin/periferik uyumlu STM32G4 |
| Besleme | J1 üzerinden +12 VDC; kart üzerinde ayrı analog/dijital 3.3 V |
| Haberleşme | UART 115200 8N1; alarm için open-drain ALARM_N |
| PCB sınıfı | 4 katman önerilir: TOP signal / GND plane / PWR plane / BOTTOM signal |
| Kritik çıktı | Şema, PCB layout, DRC/ERC, Gerber X2, drill, pick-place, assembly drawing, test pad haritası |

## 2. Donanım blok diyagramı

```text
Ozon jeneratörü ana kartı
        |
        | +12V, GND, UART, MOD_EN, CAL_IN, ALARM_N
        v
J1 MicroFit 8-pin
        |
        +-- F1 polyfuse -- D1 TVS -- L1 ferrite -- +12V_FILT
                                            |
                                            +--> U3 LT3042 --> +3V3_A --> TIA + ADC analog
                                            |
                                            +--> U4 AP2112 --> +3V3_D --> STM32 + OLED + IO

UV kaynak / optik düzenek
        |
        +--> beamsplitter --> REF S12742-254 --> TIA A --> RC --> ADC1_IN1
        |
        +--> gaz hücresi --> MEAS S12742-254 --> TIA B --> RC --> ADC1_IN2

STM32G431
        |
        +--> ADC DMA ölçüm
        +--> UART veri/komut
        +--> ALARM_N open-drain
        +--> SWD debug
        +--> opsiyonel OLED/HMI
```

## 3. Güç ağacı ve koruma

### 3.1 J1 giriş koruması

J1 pin-1 üzerinden gelen +12 V hattı önce resetlenebilir sigorta, ardından TVS ve ferrite filtreden geçmelidir. Bu sıra, ozon jeneratörü içindeki HV/korona sürücü kaynaklı transientlere karşı minimum korumadır.

Önerilen sıra:

```text
J1-1 +12V_IN -> F1 500 mA polyfuse -> D1 12 V TVS -> L1 ferrite -> +12V_FILT
J1-2 GND_PWR -> yıldız GND noktası
J1-8 CHASSIS -> RC/kapasitif veya tek nokta şase bağlantısı, EVT'de doğrulanacak
```

### 3.2 Analog ve dijital regülasyon

| Ray | Kaynak | Kullanıcı | Not |
|---|---|---|---|
| +12V_IN | Ana kart | Regülatör girişi | 10.8-13.2 V kabul; transient için TVS gerekli |
| +3V3_A | LT3042 | OPA/TIA, VDDA, ADC referansı | Gürültü kritik; GND dönüşü kısa tutulmalı |
| +3V3_D | AP2112K | STM32 VDD, OLED, dijital IO | Analog raydan ferrite/tek nokta ile ayrılmalı |
| CHASSIS | J1-8/kablo ekranı | Metal gövde | Şase-GND stratejisi EMC testinde doğrulanmalı |

### 3.3 Güç bütçesi

| Blok | Tahmini akım | Not |
|---|---:|---|
| STM32G431 | 30-60 mA | Saat ve periferik kullanımına bağlı |
| OPA2188/TIA | < 2 mA | İki kanal toplam düşük akım |
| OLED opsiyonel | 10-25 mA | Display parlaklığına bağlı |
| LDO kayıpları | 20-70 mA eşdeğer | Termal tasarımda kontrol edilmeli |
| Toplam EVT hedefi | < 150 mA @ 12 V | Kablo ve sigorta seçimi için yeterli pay |

## 4. Analog ön uç - TIA tasarımı

### 4.1 Fotodiyot çalışma modu

S12742-254 254 nm merkez dalga boylu dar bant UV fotodiyottur. REF ve MEAS kanallarında aynı dedektör ailesi kullanılmalıdır. İki dedektör mümkünse aynı lot olmalı ve optik olarak eşleştirilmelidir.

Kritik karar: fotodiyot TIA polaritesi ve bias noktası EVT'de osiloskop + ADC ile doğrulanmalıdır. Tek beslemeli 3.3 V opamp ile çıkışın pozitif yönde hareket etmesi zorunludur. Eğer fotodiyot yönü veya opamp giriş referansı nedeniyle çıkış negatif gitmeye çalışırsa ADC 0'a yapışır ve ölçüm yapılamaz.

Önerilen iki seçenek:

| Seçenek | Açıklama | Avantaj | Risk |
|---|---|---|---|
| A - Fotovoltaik, non-inverting giriş GND/AGND | En basit TIA | Düşük dark current | Çıkış polaritesi ve sıfır raya yakın çalışma hassas |
| B - Küçük analog offset/bias, ör. 100-200 mV | TIA çıkışı offset etrafında çalışır | ADC sıfır raya yapışmaz | Hesapta offset kalibrasyonu gerekir |

EVT önerisi: PCB v0.2 üzerinde Rf/Cf için paralel footprint, fotodiyot yönü için test jumper alanı ve TIA non-inverting girişine 0R ile AGND veya VBIAS_A seçimi bırakılmalıdır.

### 4.2 TIA geri besleme seçimi

TIA çıkışı yaklaşık şu ilişkiyle belirlenir:

```text
Vout = Iph * Rf + Voffset
```

Başlangıç değerleri:

| Işık seviyesi varsayımı | Fotoakım tahmini | Rf | Beklenen çıkış | Değerlendirme |
|---|---:|---:|---:|---|
| Çok düşük | 0.1 nA | 100 Mohm | 10 mV | Gürültü yüksek olabilir |
| Orta | 1 nA | 10 Mohm | 10 mV | Başlangıç için güvenli |
| Yüksek | 10 nA | 10 Mohm | 100 mV | ADC için iyi |
| Çok yüksek | 100 nA | 1 Mohm | 100 mV | Doyumu önler |

Not: Mevcut BOM'da Rf=10 Mohm başlangıç değeri doğru bir EVT seçimidir; fakat üretim değeri optik güç ve hücre kaybı ölçüldükten sonra kesinleşmelidir. PCB'de Rf1/Rf2 için 1206 footprint korunmalı, yüksek değer dirençte leakage azaltmak için guard ring ve temizlik şarttır.

### 4.3 Cf kararlılık seçimi

Cf, TIA'nın osilasyonunu önler. Başlangıç değeri 10 pF C0G uygundur. Test sırasında çıkışta salınım görülürse 22 pF veya 47 pF denenmelidir.

| Rf | Cf | Yaklaşık bant genişliği | Kullanım |
|---:|---:|---:|---|
| 10 Mohm | 10 pF | ~1.6 kHz | Başlangıç |
| 10 Mohm | 22 pF | ~723 Hz | Daha stabil |
| 10 Mohm | 47 pF | ~339 Hz | Gürültülü ortam |
| 100 Mohm | 10 pF | ~159 Hz | Düşük ışık, yavaş ölçüm |

### 4.4 ADC giriş filtresi

TIA çıkışından ADC'ye giden hatta 1 k seri direnç + 100 nF AGND filtresi önerilir. Bu filtre ADC örnekleme kapasitörünün TIA çıkışını bozmasını azaltır.

```text
TIA_OUT_REF -> R3 1k -> ADC_REF node -> PA0 / ADC1_IN1
                         |
                         C5 100nF
                         |
                        AGND
```

Aynı yapı MEAS kanalı için de uygulanmalıdır.

## 5. MCU ve pin eşleme

| Fonksiyon | STM32 pini | Periferik | Donanım notu |
|---|---|---|---|
| REF_ADC | PA0 | ADC1_IN1 | RC filtreden sonra, analog guard bölgesinden gelsin |
| MEAS_ADC | PA1 | ADC1_IN2 | RC filtreden sonra, REF ile simetrik routing |
| TEMP_ADC | PA2 | ADC1_IN3 | NTC veya analog sıcaklık sensörü |
| UVC_ADC | PA3 | ADC1_IN4 | Opsiyonel UV-C doz dedektörü |
| UART_TX | PA9 veya USART seçimi | USART | J1'e seri 33-100 ohm direnç önerilir |
| UART_RX | PA10 veya USART seçimi | USART | ESD ve seri direnç önerilir |
| ALARM_N | PBx | GPIO open-drain | Harici pull-up seviyesi ana kartla uyumlu olmalı |
| MOD_EN | PBx | GPIO input | 100 k pull-down/pull-up karar verilecek |
| CAL_IN | PBx | GPIO input | ESD + debouncing önerilir |
| SWDIO/SWCLK | PA13/PA14 | SWD | J2 debug header |

## 6. Konektör ve kablolama

### 6.1 J1 ana konektör

| Pin | Sinyal | Yön | Seviye | Kablo notu |
|---:|---|---|---|---|
| 1 | +12V_IN | Giriş | 12 VDC | Güç çifti, GND ile burmalı önerilir |
| 2 | GND_PWR | - | 0 V | Dönüş akımı bu pinden akmalı |
| 3 | UART_TX | Çıkış | 3.3 V TTL | HV kablolarından ayrı güzergah |
| 4 | UART_RX | Giriş | 3.3 V TTL | ESD koruma önerilir |
| 5 | ALARM_N | Çıkış | Open-drain | Ana kart pull-up ile okunmalı |
| 6 | MOD_EN | Giriş | 3.3 V TTL | Cihaz açıkken modül enable kontrolü |
| 7 | CAL_IN | Giriş | 3.3 V TTL | Servis/kalibrasyon tetik |
| 8 | CHASSIS | - | Şase | Kablo ekranı / metal gövde bağlantısı |

### 6.2 Test noktaları

Kart üzerinde minimum şu test pad'leri bulunmalıdır:

| TP | Net | Ölçüm | Kabul / hedef |
|---|---|---|---|
| TP1 | +12V_IN | Giriş voltajı | 10.8-13.2 V |
| TP2 | +3V3_A | Analog besleme | 3.25-3.35 V, düşük ripple |
| TP3 | +3V3_D | Dijital besleme | 3.25-3.35 V |
| TP4 | TIA_REF_OUT | REF TIA çıkışı | Karanlıkta < birkaç mV/offset; ışıkta ADC aralığında |
| TP5 | TIA_MEAS_OUT | MEAS TIA çıkışı | REF ile ozonsuz fark < %1 hedef |
| TP6 | ADC_REF | ADC pin önü | RC filtre sonrası temiz sinyal |
| TP7 | ADC_MEAS | ADC pin önü | RC filtre sonrası temiz sinyal |
| TP8 | UART_TX | Haberleşme | 115200 8N1 |
| TP9 | ALARM_N | Alarm | Normal high-Z, alarmda low |
| TP10 | AGND_STAR | Toprak referansı | Osiloskop referans noktası |

## 7. PCB layout kuralları

### 7.1 Katman önerisi

4 katman önerisi:

| Katman | İşlev | Not |
|---|---|---|
| L1 TOP | Kritik analog + kısa sinyaller | Fotodiyot, TIA, Rf/Cf mümkün olduğunca aynı yüzde |
| L2 GND | Kesintisiz GND düzlemi | TIA altında sakin analog GND; dijital dönüşler ayrılmalı |
| L3 PWR | +3V3_A, +3V3_D, +12V_FILT | Güç adaları, ferrite sonrası ayrım |
| L4 BOTTOM | Dijital ve düşük kritik sinyaller | UART, buton, OLED, debug |

2 katman yapılacaksa analog performans düşebilir. Bu durumda TIA bölgesi küçük ve izole tutulmalı; GND döngüleri özellikle kontrol edilmelidir.

### 7.2 TIA bölgesi özel kuralları

- Fotodiyot katodu/anodu ile opamp eksi girişi arasındaki net 5 mm altında kalmalı.
- Bu netin altından/üstünden dijital sinyal geçmemeli.
- Rf ve Cf opamp pinlerine en yakın konulmalı.
- Rf çevresinde solder mask ve flux kalıntısı leakage yaratabilir; temizlik prosedürü zorunlu.
- Guard ring, summing junction ile aynı potansiyele yakın node ile çevrelenmeli.
- TIA giriş node'u için test pad konulmamalı; test pad leakage ve kapasitans artırır.
- Fotodiyotlar mekanik hizalamaya izin verecek şekilde board edge veya optik hücreye paralel konumlandırılmalı.

### 7.3 EMC/ozon jeneratörü ortamı

- HV trafo/korona sürücü kablolarından analog bölge en az 30 mm uzak tutulmalı; mümkünse metal perdeleme kullanılmalı.
- J1 kablo demeti HV kablolarıyla paralel uzun koşmamalı.
- UART/MOD_EN/CAL_IN/ALARM_N hatlarına seri 33-100 ohm direnç ve düşük kapasitans ESD diyot footprint'i eklenmeli.
- Şase bağlantısı tek noktadan yapılmalı; EVT'de doğrudan, 1 nF/1 Mohm paralel, veya ferrite seçenekleri denenmeli.

## 8. BOM ve MPN düzeltme notları

Mevcut BOM kullanılabilir bir başlangıçtır; ancak üretim öncesi şu kontroller yapılmalıdır:

| Kalem | Kontrol | Gerekçe |
|---|---|---|
| U2 OPA2188 | MPN/footprint eşleşmesi doğrulanacak | OPA2188 dual opamp için SO-8/MSOP-8 gibi paket seçimi; BOM'daki DBVR ifadesi riskli görünüyor |
| D2/D3 S12742-254 | Tedarik ve pin/mechanical outline doğrulanacak | TO-5 pencere hizası mekanik tasarımla eşleşmeli |
| U3 LT3042 | Set dirençleri/kapasitörleri şemada netleşecek | LT3042 çıkış voltajı ve stabilite external komponentlere bağlı |
| J1 MicroFit | Erkek/dişi parça ve kablo karşılığı netleşecek | Saha montajında ters pinleme riski var |
| Rf1/Rf2 | 1M/10M/100M varyantları BOM'a eklenecek | Optik güç netleşmeden tek değer riskli |
| Cf1/Cf2 | 10/22/47 pF varyantları BOM'a eklenecek | Stabilite bench testte seçilecek |
| ESD elemanları | UART ve IO için footprint eklenecek | Jeneratör içi transient ortamı nedeniyle |

## 9. Üretim çıkış dosyaları - yapılacaklar

Bu paket EVT için anlamlıdır; ancak üretim için şu dosyalar olmadan PCB siparişi verilmemelidir:

| Dosya | Durum | Aksiyon |
|---|---|---|
| KiCad şema | Var | ERC çalıştır, MPN/footprint kontrol et |
| KiCad PCB | Var, ama üretim seviyesi belirsiz | Placement, routing, DRC, copper pours tamamlanacak |
| Gerber X2 | Yok | KiCad Plot ile üretilecek |
| NC Drill | Yok | KiCad fabrication output |
| Pick-place | Yok | Assembly için zorunlu |
| Assembly drawing | Yok | RefDes ve polarite gösterilecek |
| Test point map | Bu dosyada tanımlandı | PCB üzerinde fiziksel pad'lerle eşleştirilecek |
| Tam BOM | Var ama kontrol gerekli | MPN/footprint/tedarik revizyonu yapılacak |
| STEP/DXF | Kısmi kaynak var | Mekanik CAD'de nihai hale getirilecek |

## 10. Donanım bring-up prosedürü

### 10.1 Güç testi

1. Kartı MCU takılı/boş durumuna göre akım limitli besle: 12 V, limit 100 mA.
2. Kısa devre olmadığını kontrol et.
3. +3V3_D ve +3V3_A ölç.
4. Analog ray ripple ölç: hedef < 1-2 mVpp, tercihen daha düşük.
5. LDO sıcaklığını 10 dakika izle.

### 10.2 TIA karanlık testi

1. UV kaynak kapalı, fotodiyotlar kapalı/ışık almayacak şekilde.
2. TIA_REF_OUT ve TIA_MEAS_OUT ölç.
3. Çıkışlar raya yapışmamalı; beklenen küçük offsettir.
4. Çıkış negatif veya 0'a yapışıyorsa fotodiyot polaritesi/bias stratejisi gözden geçirilmeli.

### 10.3 UV açık, ozonsuz hava testi

1. UV açık, hücrede temiz kuru hava/N2.
2. REF ve MEAS kanalları kararlı hale gelene kadar bekle.
3. REF/MEAS oranı not edilir; ozonsuz durumda absorbans yaklaşık 0 olmalı.
4. Kanallar arası fark optik kayıplar nedeniyle %1 üstündeyse zero kalibrasyon gerekecek; fark çok büyükse hizalama kontrol edilmeli.

### 10.4 Ozon span testi

1. Sertifikalı 1 ppm veya uygun aralıkta ozon referansı bağlanır.
2. Gaz akışı sabitlenir, 3 dakika beklenir.
3. 60 saniye ortalama alınır.
4. Firmware ppm sonucu ve referans cihaz karşılaştırılır.
5. Sapma yüksekse önce hesap sabitleri, sonra optik kaçak/stray light, sonra Rf/Cf ve kalibrasyon kontrol edilir.

## 11. Açık donanım kararları

| ID | Karar | Öneri |
|---|---|---|
| HW-01 | TIA fotodiyot polaritesi ve bias | EVT'de iki yön/bias seçeneği ile doğrula |
| HW-02 | Ölçüm aralığı | Müşteri/sistem hedefi 0-2, 0-10 veya 0-50 ppm olarak dondurulmalı |
| HW-03 | Optik yol uzunluğu | EVT için 10 cm; hedef aralığa göre revize |
| HW-04 | U2 gerçek MPN | Dual opamp package kesinleştirilmeli |
| HW-05 | Gerber seviyesi PCB | DRC/ERC + layout tamamlandıktan sonra üretim çıkışı alınmalı |
| HW-06 | Şase-GND bağlantısı | EMC testte seçenekli doğrula |
| HW-07 | Kablo/konnektör kilitleme | Jeneratör titreşim/servis koşullarına göre seç |
| HW-08 | Conformal coating | TIA yüksek empedans bölgesi için temizlik ve coating prosesi belirle |

## 12. Donanım kabul kriterleri

| Test | Kabul |
|---|---|
| Güç | 12 V girişte +3V3_A/+3V3_D tolerans içinde, aşırı ısınma yok |
| TIA karanlık | Çıkışlar raya yapışmıyor, offset kayıt altına alındı |
| UV ozonsuz | A < 0.005 hedef; zero cal ile düzeltilebilir |
| ADC gürültü | 64 örnek ortalamasında kararlı; ppm jitter hedefi belirlenmeli |
| Span | 1 ppm referansta ilk hedef +/-10%, DVT hedefi +/-5% |
| EMC ön test | HV sürücü açıkken ölçüm kaybı/alarm false trigger yok |
| Güvenli mod | ALARM_N ana kart tarafından doğru algılanıyor |

## 13. Sonuç

v1.3c paketi firmware ve matematik açısından toparlanmıştı; donanım tarafı ise eksik kalıyordu. v1.4 ekleriyle tasarım artık donanım geliştirme için daha okunabilir hale geldi. Buna rağmen üretim öncesi en kritik adım, KiCad içinde gerçek DRC/ERC, şema-layout senkronizasyonu, MPN/footprint doğrulaması ve bench bring-up sonuçlarının pakete eklenmesidir.
