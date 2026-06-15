# BOM / MPN Düzeltme Notları v1.4

1. U2 için BOM'da görülen `OPA2188AIDBVR` ifadesi risklidir. OPA2188 çift opamp seçilecekse SO-8/MSOP-8 gibi gerçek paket ve footprint eşleşmesi üretim öncesi doğrulanmalıdır. Uygun aday: `OPA2188AIDR` / SOIC-8 veya KiCad footprint ile eşleşen onaylı paket.
2. D2/D3 S12742-254 tedariki ve TO-5 mekanik pencere hizası optik hücre CAD'i ile eşleştirilmelidir.
3. Rf için tek değer dondurulmamalı; EVT kartında 1M, 10M, 100M varyantları denenmelidir.
4. Cf için 10 pF, 22 pF, 47 pF C0G varyantları BOM'a opsiyon olarak eklenmelidir.
5. UART ve harici IO hatları için ESD diyot ve seri direnç footprintleri eklenmelidir.
6. LT3042 devresinin çıkış ayar dirençleri/stabilite kapasitörleri üretici datasheetine göre tekrar kontrol edilmelidir.
