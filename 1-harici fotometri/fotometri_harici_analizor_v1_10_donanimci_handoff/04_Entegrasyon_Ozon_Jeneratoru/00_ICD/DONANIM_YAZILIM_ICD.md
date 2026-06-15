# Donanım/Yazılım Arayüz Dokümanı ICD

## Güç arayüzü

- Fotometri modülü ana ozon jeneratöründen +12 VDC alır.
- Modül kendi üzerinde analog ve dijital 3.3 V regülasyon yapar.
- Ana kart, `MOD_EN` hattı ile ölçümü aktif/pasif yapabilir.

## Veri arayüzü

- UART 115200 8N1.
- Ana kart ölçüm değerini periyodik CSV log veya `GET,MEAS` komutu ile alır.
- Alarm durumunda `ALARM_N` aktif düşük olur.

## Ana kart karar mantığı

| Durum | Ana kart aksiyonu |
|---|---|
| ppm normal | Ozon üretimi normal çalışır |
| ppm yüksek alarm | Ozon üretimi kesilir, fan/purge devreye girer |
| lamba uyarısı | Kullanıcıya servis uyarısı verilir |
| lamba değişim | Ölçüm güvenilmez; üretim kilitlenebilir |
| kalibrasyon süresi doldu | Servis menüsünde uyarı |
| fotometri fault | Güvenli moda geçilir |

## Güvenli mod önerisi

Fotometri modülü hata verdiğinde ozon üretiminin devam etmesi risklidir. Ana kart, hata tipine göre en azından alarm vermeli; yüksek ppm veya ölçüm kaybı durumunda ozon üretimini kesmelidir.
