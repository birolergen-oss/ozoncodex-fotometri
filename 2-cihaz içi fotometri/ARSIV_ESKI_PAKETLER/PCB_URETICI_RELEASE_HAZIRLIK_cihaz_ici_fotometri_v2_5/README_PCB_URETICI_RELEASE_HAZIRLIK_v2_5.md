# PCB Uretici Release Hazirlik Paketi - Cihaz Ici Fotometri v2.5

Bu klasor PCB ureticisine gonderilecek final Gerber paketini hazirlamak icin olusturulmustur.

## Net Durum

Bu paket su anda **ureticinin dogrudan basabilecegi Gerber release paketi degildir**.

Bu paket, PCB tasarimcisinin KiCad uzerinde son isi tamamlamasi icin hazirlanmis kaynak ve kontrol paketidir.

## Kullanilacak Ana KiCad Dosyasi

`01_KiCad_Kaynak/fotometri_v2_4_gate_a3_fixed.kicad_pcb`

Bu dosyada:

- U1 QFN pad geometrisi duzeltildi.
- D2/D3 TO-5 pad araligi duzeltildi.
- R3/R4 cakismasi giderildi.
- Kritik kisa devre / track crossing / clearance hatalari temizlendi.

Ancak:

- Segment sayisi: 0
- Via sayisi: 0
- Copper zone sayisi: 0
- Unconnected item sayisi: 140

Yani routing henuz tamamlanmamistir.

## PCB Ureticisine Gondermeden Once Zorunlu Kapanis

- Tum netler route edilecek.
- Bilincli NC disinda unconnected item kalmayacak.
- Analog TIA/fotodiyot hatlari kisa, guard/shield mantigiyla tasarlanacak.
- GND/GNDA ayrimi ve tek nokta baglanti karari donanimci tarafindan onaylanacak.
- DRC kritik hata: 0.
- ERC kritik hata: 0.
- Gerber, drill, BOM, pick-place ve assembly drawing final KiCad dosyasindan alinacak.
- Gerber viewer ile katman/delik/outline/solder mask/silk kontrolu yapilacak.

## Bu Klasordeki Dosyalar

- `01_KiCad_Kaynak/`: Duzeltilmis KiCad PCB/schematic/project kaynaklari.
- `02_Raporlar/`: Mevcut DRC ve uretim paketi kontrol raporlari.
- `03_Uretici_Cikti_Sablonu/`: Finalde ureticiye gidecek dosya yapisi.
- `04_Tasarimci_Is_Emri/`: PCB tasarimcisinin kapatacagi is listesi.

