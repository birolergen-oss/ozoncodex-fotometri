# PCB Degisim Speki v2.0 - Cihaz Ici Fotometri Modulu

## Amac
Harici analizor kartini, ozon terapi cihazi icinde ana karta baglanan kompakt fotometri modulune donusturmek.

## Kaldirilacak / opsiyonel olacak bloklar
- Harici kutu ekran surucusu: opsiyonel.
- Harici USB servis portu: opsiyonel, tercihen ana kart uzerinden servis.
- Harici alarm rolesi: opsiyonel, alarm karari ana cihazda.
- Harici 12 V panel girisi: cihaz ici 12 V veya 24 V bus'tan alinacak.

## Eklenecek bloklar
- V1_SAMPLE solenoid surucu cikisi.
- V2_ZERO solenoid surucu cikisi.
- V3_PURGE/VENT opsiyonel solenoid surucu cikisi.
- FLOW_OK dijital girisi veya analog debi sensoru girisi.
- PRESSURE_ADC opsiyonel basinc sensoru girisi.
- TEMP_CELL ADC girisi.
- UV_SOURCE_EN ve UV_SOURCE_MON giris/cikisi.
- MAINBOARD_IF konnektoru: guc, GND, UART/RS485/I2C/CAN seceneklerinden biri, fault, ready, interlock.

## Onerilen J1 dahili konnektor pinout

| Pin | Sinyal | Yon | Aciklama |
|---:|---|---|---|
| 1 | +12V_IN | Giris | Ana cihaz dahili guc bus |
| 2 | GND_PWR | - | Guc donusu |
| 3 | 3V3_LOGIC_OUT/IN | Opsiyonel | Ana kartla lojik seviye referansi |
| 4 | UART_TX / RS485_A | Cikis | Telemetri |
| 5 | UART_RX / RS485_B | Giris | Komut |
| 6 | FAULT_N | Cikis | Aktif dusuk hata |
| 7 | READY | Cikis | Olcume hazir |
| 8 | TREATMENT_ACTIVE | Giris | Ana cihazdan tedavi aktif bilgisi |
| 9 | ZERO_REQ | Giris | Ana cihazdan zero istegi |
| 10 | O3_ENABLE_SAFE | Cikis | Fotometri izinli ise ozon uretime izin |
| 11 | CHASSIS | - | Sase/ekran baglantisi |
| 12 | RESERVED | - | Gelecek sensor |

## Analog on uc
- Fotodiyot TIA bolgesi ana HV trafo/korona/ozon PSU hattindan fiziksel olarak uzak tutulacak.
- Guard ring zorunlu.
- ADC hatlari kisa, ekranli veya analog bolge icinde kalacak.
- TIA opamp ve Rf/Cf degerleri v1.9 hesaplari ile korunur; cihaz ici UV geometriye gore Rf opsiyonlari kart uzerinde secilebilir olmalidir.

## Valf suruculer
- Low-side NMOS + flyback diyot/TVS.
- Her valf icin test pad.
- Valf nominal gerilimi cihaz bus ile uyumlu secilecek.
- Valf arizasi durumunda fail-safe: sample hatti kapanir, zero/purge hattina gecilir veya ozon uretimi durur.

## PCB form factor
- Cihaz ici bracket uzerine 4 vida ile baglanacak kompakt kart.
- Optik hucreye yakin fotodiyot/TIA ara kart opsiyonu korunur.
- Ana kartla kablo uzunlugu azaltmak icin tek harness onerilir.
