# Ozon Jeneratörüne Entegrasyon Senaryoları

## Senaryo A - Bağımsız fotometri modülü

Fotometri modülü kendi STM32 kartı ile çalışır, ana ozon jeneratörü ile UART üzerinden haberleşir. İlk prototip için en güvenli yaklaşımdır.

## Senaryo B - Mevcut ana karta analog ek kart

Fotodiyot ve TIA kartı ayrı olur, ADC ve hesap mevcut ana kartta yapılır. Mevcut ana kart ADC kalitesi ve yazılım mimarisi uygunsa seçilebilir.

## Senaryo C - Tam entegre yeni ana kart

Ozon jeneratörü ana kartı yeniden tasarlanır ve fotometri doğrudan karta eklenir. Seri üretimde maliyet avantajı sağlar, ancak EVT için risklidir.

## Öneri

EVT ve DVT için Senaryo A, PVT/seri üretim optimizasyonu için Senaryo C değerlendirilmelidir.
