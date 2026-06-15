# Fotometri Teslim Paketi v1.7 - Uretim Ciktilari Tamamlama

Bu surum v1.6 uretime hazirlik paketinin uzerine kurulmustur. Amaç, kalan eksikleri uretim ekibinin kullanabilecegi dosya iskeletleri, export komutlari, sign-off formlari, test jig dokumanlari ve mekanik release kontrol dosyalari ile kapatmaktir.

## Gerceklik siniri
Bu paket, fiziksel olarak tamamlanmis PCB layout, KiCad DRC/ERC sonucu, Gerber, drill, pick-place, STEP/DXF ve gercek bench test sonuclarini otomatik olarak uretmez. Bu dosyalar ancak KiCad/FreeCAD/OpenSCAD ortaminda ve gercek donanim uzerinde uretilebilir. v1.7 bu ciktilari uretmek ve imzalamak icin gerekli klasorleri, talimatlari, sablonlari ve kontrol scriptlerini ekler.

## Yeni ana klasorler
- `00_Dokumantasyon/v1_7_Uretim_Ciktilari_Tamamlama`
- `01_PCB/11_PCB_Release_v1_7`
- `02_Firmware/07_Firmware_Release_v1_7`
- `03_Mekanik_Optik/05_Mekanik_Release_v1_7`
- `04_Entegrasyon_Ozon_Jeneratoru/02_Entegrasyon_Release_v1_7`
- `05_Test_Kalibrasyon/06_Uretim_Test_ve_Kalibrasyon_v1_7`
- `06_Uretim_QA/02_Final_Release_Gate_v1_7`

## Kullanilacak siralama
1. PCB layout tamamla, ERC/DRC temizle.
2. Gerber/drill/pick-place uret ve `01_PCB/11_PCB_Release_v1_7/GERBER_RELEASE` altina koy.
3. Mekanik STEP/DXF/PDF teknik resimleri uret ve `03_Mekanik_Optik/05_Mekanik_Release_v1_7/MECHANICAL_RELEASE` altina koy.
4. STM32CubeIDE tam build al, `.bin/.hex/.elf` ve build log dosyalarini release klasorune koy.
5. EVT/uretim test jig sonuclarini doldur.
6. Release gate formunu imzala.
