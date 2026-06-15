# Pre-Hardware Risk Review v1.9

## Ana riskler
1. PCB routing eksikligi: kart uretimini bloke eder.
2. TIA leakage/gurultu: pA-nA seviyesinde olcum hatasi yaratir.
3. Ozon malzeme uyumsuzlugu: conta/hortum bozulmasi ve kacak.
4. UV-C kacak riski: servis ve kullanici guvenligi.
5. HV kaynakli EMI: ADC saturasyonu veya ppm sapmasi.
6. Kalibrasyon gaz izlenebilirligi: ppm dogrulugunu belirler.

## Donanim baslamadan once alinmis onlemler
- Guard ring ve analog layout kurallari yazildi.
- Ozon uyumlu malzeme listesi verildi.
- HV ortam testi ve ADC noise protokolleri hazirlandi.
- Zero/span proseduru ve kayit formati netlendi.
- Release gate matrisleri hazirlandi.
