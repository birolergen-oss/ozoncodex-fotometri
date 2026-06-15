# Uretime Baslama Karar Formu v2.1

## Karar

- [x] EVT/prototip uretim hazirligi baslatilabilir.
- [ ] Seri uretim baslatilabilir.

## Zorunlu kosullar

| Kosul | Durum | Not |
|---|---|---|
| i-mode arayuz sozlesmesi tanimli | PASS | Varsayilan UART TTL, guc ve guvenlik sinyalleri tanimli |
| Auto-zero ve fault-safe akisi tanimli | PASS | V1/V2/V3 valf matrisi ve state-machine mevcut |
| EVT test matrisi tanimli | PASS | Bring-up, zero, flow, fault ve span servis testleri tanimli |
| BOM satin alma freeze listesi var | PASS | Kritik kalemler ve alternatif ihtiyaci ayrildi |
| PCB gercek routing | BLOCKED | KiCad uzerinde tamamlanacak |
| DRC/ERC temiz raporu | BLOCKED | Routing sonrasi alinacak |
| Cihaz ici mekanik olcu | BLOCKED | i-mode ic olculeri ve bracket karari gerekli |
| Prototip test loglari | BLOCKED | EVT uretiminden sonra doldurulacak |

## Imza alanlari

| Rol | Ad/Soyad | Karar | Tarih | Imza |
|---|---|---|---|---|
| Proje sahibi |  |  |  |  |
| Elektronik/PCB |  |  |  |  |
| Firmware |  |  |  |  |
| Mekanik/Pnomatik |  |  |  |  |
| Test/Kalibrasyon |  |  |  |  |
| QA/Guv. |  |  |  |  |

