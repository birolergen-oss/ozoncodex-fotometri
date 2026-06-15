# PCB Assembly Notes v1.7

## Montaj kritik notlari
- Fotodiyot ve TIA bolgesi ESD kontrollu ortamda monte edilmeli.
- TIA feedback direnc/kapasitor degerleri varyant olarak islenmeli: Rf 1M/10M/100M, Cf 10p/47p/100p opsiyonlari.
- U2 opamp footprint/MPN eslesmesi montaj oncesi tekrar kontrol edilmeli.
- Analog bolgede no-clean flux dahi olsa temizlik onerilir.
- Fotodiyot optik pencere kirlenmeye karsi kapali kutuda saklanmali.

## Ilk montaj varyanti
- Rf: 10 Mohm
- Cf: 10 pF
- ADC RC: 1 kohm + 100 nF
- TIA bias jumper: default unbiased/photovoltaic veya dokumanin secili varyantina gore
