# v2.1 - i-mode Fotometri Uretime Baslama Raporu

## Amac

v2.0 paketi cihaz ici otomatik zero mimarisini tanimladi. v2.1'in amaci, bu mimariyi i-mode icinde EVT/prototip uretimine baslanabilir bir is paketine donusturmektir.

## Kapsam

Modul, i-mode ana cihaza bagli dahili bir UV fotometrik ozon olcum moduludur. Modul ayri ekranli analizor degildir. Ana karttan tedavi durumu, zero istegi ve servis span istegi alir; ana karta READY, FAULT, O3_ENABLE_SAFE, ppm ve durum bilgisi verir.

## Kalibrasyon karari

Sistemde surekli otomatik span kalibrasyonu hedeflenmez. Cihaz icinde referans ozon gazi veya sertifikali referans analizor yoksa span otomatik dogrulanamaz. Uretime baslama hedefi:

- her acilista auto-zero,
- tedavi oncesi auto-zero,
- tedavi sirasinda planli periodic zero veya tedaviler arasi zero,
- tedavi sonu post purge,
- UV kaynak/fotodiyot/akis/drift self-check,
- servis modunda referans cihaz veya bilinen gazla span kalibrasyonudur.

## Uretime baslama icin kapatilmis kararlar

| Alan | Karar |
|---|---|
| Sistem mimarisi | i-mode icine gomulu modul |
| Gaz akisi | sample bypass + zero/destroyer + purge/vent |
| Valf sayisi | V1 sample, V2 zero, V3 purge/vent opsiyonel ama EVT icin onerilir |
| Haberlesme | Varsayilan UART TTL; kart revizyonunda RS485/CAN opsiyonu korunur |
| Guvenlik | O3_ENABLE_SAFE aktif degilse ozon uretimi izinli sayilmaz |
| Kalibrasyon | Auto-zero otomatik; span servis modunda |
| EVT uretim adedi | Ilk build icin 5 kart onerilir: 2 bring-up, 1 mekanik entegrasyon, 1 uzun test, 1 yedek |

## Uretime baslama karari

EVT/prototip uretimi kosullu baslatilabilir. Kosul, PCB'nin KiCad uzerinde gercek routing ile tamamlanmasi, DRC/ERC raporunun temizlenmesi ve v2.1 handoff dosyalarindaki i-mode arayuz kararlarinin elektronik/mekanik ekip tarafindan imzalanmasidir.

Seri uretime gecis bu paketle onaylanmaz. Seri uretim icin EVT test loglari, DVT/PVT sonuclari, kalibrasyon fixture sonuclari, EMC on uyumluluk ve final sign-off gereklidir.

