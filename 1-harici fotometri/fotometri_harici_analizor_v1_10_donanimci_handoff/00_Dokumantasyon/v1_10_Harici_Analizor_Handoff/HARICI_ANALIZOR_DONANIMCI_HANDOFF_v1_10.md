# Harici Analizor Donanimci Handoff v1.10

## Amac

v1.9 paketini, harici UV fotometrik ozon analizoru gelistirecek donanimci/PCB tasarimci icin uygulanabilir baslangic paketine donusturmek.

## Sistem kapsami

Harici analizor asagidaki bloklari icerir:

1. 254/255 nm UV kaynak
2. Referans fotodiyot
3. Olcum fotodiyodu
4. OPA2188 tabanli TIA analog on uc
5. MCU/ADC hesaplama ve UART/servis arayuzu
6. Harici guc girisi ve koruma
7. Gaz giris-cikis, ozon scrubber, sample/zero olcum dongusu
8. Ekran/servis butonlari veya USB/UART servis arayuzu
9. Alarm/ready/fault cikislari

## Donanimciya giden ana dosya

`01_PCB/15_Harici_Analizor_Routing_Draft_v1_10/fotometri_harici_analizor_v1_10_net_assigned_routing_draft.kicad_pcb`

Bu dosyada netlistten 83 pad'e net atamasi yapilmistir. 17 pad halen tasarimci kontrolu bekler.

## Tasarimcinin kapatacagi zorunlu maddeler

1. 17 net atanmamis pad kontrol edilir.
2. Footprint library mismatch uyarilari temizlenir veya bilincli local override olarak imzalanir.
3. Schematic ERC ve netlist export KiCad GUI'de dogrulanir.
4. TIA/fotodiyot bolgesi guard ring ile tasarlanir.
5. UV LED/reference/measurement optik geometri mekanikle uyumlu yerlestirilir.
6. Harici guc girisi, ESD/TVS ve alarm/servis portlari izole edilir.
7. Tum netler route edilir.
8. GND/power copper zone'lari olusturulur.
9. DRC/ERC temiz raporu alinip Gerber/drill/PnP export edilir.

## Ureticiye gonderim karari

Bu paket donanimciya gonderilebilir. PCB ureticisine dogrudan gonderilmemelidir.

