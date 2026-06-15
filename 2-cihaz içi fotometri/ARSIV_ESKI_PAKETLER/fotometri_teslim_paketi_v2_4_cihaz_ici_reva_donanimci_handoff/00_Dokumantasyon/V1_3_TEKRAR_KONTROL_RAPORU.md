# v1.3 Tekrar Kontrol Raporu ve v1.3a Düzeltmeleri

**Tarih:** 2026-05-16  
**Kontrol edilen paket:** `fotometri_teslim_paketi_v1_3.zip`  
**Çıktı:** `fotometri_teslim_paketi_v1_3a_kontrol_edilmis.zip`

## Özet karar

v1.3 paketi önceki v1.2'ye göre belirgin şekilde daha iyi: Beer-Lambert hesabı `ln(I0/I)` ve `ALPHA_O3` tabanlı yönteme geçirilmiş, hatalı v1.2 kaynakları arşive ayrılmış ve yeni host testi eklenmiş. Ancak ilk v1.3 paketi doğrudan firmware derleme/EVT için hazır değildi. Bu kontrolde aşağıdaki hatalar bulundu ve v1.3a içinde düzeltildi.

## Bulunan kritik sorunlar

### 1. Manifest/checksum uyumsuzluğu

`MANIFEST.csv` içinde 47 kayıt vardı; tüm dosyalar mevcuttu ancak 3 dosyanın SHA256 değeri dosya içeriğiyle uyuşmuyordu:

- `02_Firmware/00_Kaynak_Kod_POP16/fotometri.c`
- `02_Firmware/00_Kaynak_Kod_POP16/fotometri.h`
- `README.md`

Ayrıca 4 dosya manifestte listelenmemişti:

- `00_Dokumantasyon/MATEMATIK_DUZELTME_v1_3.md`
- `02_Firmware/01_Kaynak_Kod_v1_2_Arsiv_HATALI_FORMUL/fotometri_HATALI.h`
- `02_Firmware/01_Kaynak_Kod_v1_2_Arsiv_HATALI_FORMUL/fotometri_HATALI_c_mol_formul.c`
- `02_Firmware/03_Birim_Test/test_photo_calc_v1_3.py`

**v1.3a durumu:** Manifest yeniden üretildi.

### 2. C kaynak/header uyumsuzluğu

`fotometri.c` içinde şu alanlar kullanılıyordu fakat `fotometri.h` veri yapılarında yoktu:

- `PhotoResult_t.absorbans`
- `PhotoCal_t.path_len_cm`

Bu durum STM32CubeIDE derlemesinde hata üretirdi.

**v1.3a düzeltmesi:**

- `PhotoResult_t` içine `absorbans` alanı geri uyumluluk için eklendi.
- `PhotoCal_t` içine `path_len_cm` alanı izlenebilirlik için eklendi.

### 3. `mg/m³` dönüşümünde 1000x hata

İlk v1.3 kodunda:

```c
r.mg_m3 = r.ppm * MW_O3 / 22.414f / 1000.0f * 1.0e6f;
```

Bu ifade 1 ppm ozon için yaklaşık **2141 mg/m³** üretir. Doğru değer STP civarında yaklaşık **2.14 mg/m³** olmalıdır.

**v1.3a düzeltmesi:**

```c
r.mg_m3 = r.ppm * MW_O3 / 22.414f;
```

Host testine `mg/m³` kontrolü de eklendi.

### 4. Üretim dosyaları hâlâ eksik

Paket içinde KiCad proje/şema/netlist var. Ancak üretim için gereken şu dosyalar hâlâ yok:

- `.kicad_pcb` PCB layout
- Gerber çıktıları
- Drill dosyası
- Pick-place/centroid dosyası
- Tam MPN'li üretim BOM
- STM32CubeMX `.ioc` dosyası
- Mekanik CAD/STEP/DXF

**Karar:** Paket EVT hazırlığı için yararlı; doğrudan PCB üretim paketi değildir.

## Test sonucu

`test_photo_calc_v1_3.py` v1.3a içinde çalıştırıldı. Sonuç:

- 7 PASS / 0 FAIL
- Beer-Lambert ppm hesabı geçti
- `mg/m³` dönüşüm sanity testi geçti
- NIST kesit alanı çapraz doğrulaması geçti

## Son karar

**v1.3 ilk hali:** Kısmen doğru ama derleme ve birim dönüşümü açısından riskli.  
**v1.3a düzeltilmiş hali:** Firmware çekirdeği açısından daha güvenli; yine de gerçek STM32CubeIDE derlemesi, HAL bağımlılıkları ve donanım üzerinde EVT testi yapılmadan üretime geçilmemeli.
