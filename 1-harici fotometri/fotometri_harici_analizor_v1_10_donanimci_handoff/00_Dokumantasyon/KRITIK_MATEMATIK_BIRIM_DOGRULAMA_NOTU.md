# Kritik Matematik / Birim Doğrulama Notu

## Bulgu
Kılavuz örneğinde V0=3300 mV ve V=2640 mV için absorbans A≈0.0969 veriliyor. Dokümanda bu örneğin yaklaşık 1.79 ppm olduğu belirtilmiş.

Ancak aynı dokümandaki formül doğrudan uygulanırsa:

- c = A / (epsilon x L)
- epsilon = 130 M^-1 cm^-1
- L = 10 cm
- c = 0.0969 / 1300 = 7.45e-5 mol/L
- ppm = c x Vm x 1e6
- Vm ≈ 24.04 L/mol
- ppm ≈ 1793 ppm

Yani dokümandaki sayısal örnek ile formül arasında yaklaşık 1000x fark vardır.

## Etki
Bu fark çözülmeden firmware kalibrasyonu, ekran değeri, 0-10V analog çıkış ölçeği ve alarm eşikleri güvenilir kabul edilmemelidir.

## Olası nedenler
1. epsilon birimi yanlış kullanılmış olabilir.
2. ppm dönüşümünde mol/L, mol/m3 veya hacimsel mol fraksiyonu karışmış olabilir.
3. Örnek ppm değerleri 1000 katsayısı eksik/yanlış yazılmış olabilir.
4. Kullanılan absorpsiyon katsayısı molar absorptivite yerine farklı bir ozon katsayısına ait olabilir.

## Önerilen aksiyon
- Beer-Lambert katsayısı ve birim sistemi tek bir doğrulanmış kaynakla yeniden tanımlanmalı.
- Firmware `photo_calc()` fonksiyonu bu doğrulanmış birime göre güncellenmeli.
- 1 ppm sertifikalı O3 gazıyla ölçülen absorbans üzerinden span katsayısı hesaplanmalı.
- Tüm örnek tablolar ve host unit testleri bu düzeltmeden sonra yeniden üretilmeli.
