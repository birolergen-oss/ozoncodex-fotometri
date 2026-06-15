# Fotometri Uretim Paketi Kontrol Raporu - 2026-06-13

Kontrol edilen ana klasor:

`C:\Users\birol\OneDrive\Documents\ozoncodex\Fotometri\2-cihaz iÃ§i fotometri`

Kontrol edilen referanslar:

- `TN1_OzoneHandbook.pdf`
- `OzoneLab Ozonation Equipment for Ultra Pure Applications ocr.pdf`
- `Ozonosan Photonik Operator's Manual ocr.pdf`
- `Ozonosan Boardcase Operator's Manual ocr.pdf`
- `Ozonosan Alpha Plus Operator's Manual ocr.pdf`
- `965BT, Datasheet (Nov 2022).pdf` ve `965ST, Datasheet (Nov 2022).pdf` dosyalari AES korumali oldugu icin mevcut lokal PDF okuyucu ile metin cikarilamadi; manuel/ek arac ile ayrica okunmali.

## Sonuc

Mevcut calisma, donanimci ve PCB tasarimcisina verilecek teknik baslangic paketi olarak degerlidir. Ancak PCB ureticisine veya seri uretime dogrudan gonderilecek final uretim paketi degildir.

## Referanslardan Cikan Kritik Gereksinimler

1. UV fotometri 254 nm dar bant olcum prensibine dayanir.
2. Optik yol uzunlugu olcum araligini ve hassasiyeti dogrudan belirler.
3. Yuksek konsantrasyon olcumlerinde kisa optik yol gerekir; `TN1_OzoneHandbook` icinde 200 g/m3 icin yaklasik 0.8 mm, 400 g/m3 icin yaklasik 0.4 mm ornekleri veriliyor.
4. Fotometre sadece numune hacmindeki ozonu gorur; analizor seviyesinde sonuc icin sicaklik ve basinc kompanzasyonu gerekir.
5. Flow, temiz gaz yolu, kirlenme kontrolu ve olcum sonrasi ozon destruksiyonu kritik guvenlik maddeleridir.
6. Ozonosan operator dokumanlari ozon solunmamasi, oksijenle calisma guvenligi, kullanilmis ozon geri donus/destruktor ve servis prosedurlerinin kritik oldugunu destekliyor.

## Pakette Dogru Olanlar

- 254 nm UV fotometri prensibi dokumanlarda ve KiCad netlist aciklamalarinda islenmis.
- Referans ve olcum fotodiyot kanali ayrimi var.
- Auto-zero, servis span, purge/zero akisi ve i-mode arayuzu tanimlanmis.
- Flow fault, valve matrix ve ozon uretimini guvenli durdurma mantigi dokumante edilmis.
- Optik yol karari ayrica dokumante edilmis: Rev-A ana aktif optik yol 2 mm, opsiyonel 10 mm rezerv.
- Paket kendi icinde PCB routing/DRC/ERC/Gerber islerinin acik oldugunu dogru sekilde belirtiyor.

## Bulunan Hatalar / Uretime Engel Noktalar

### 1. PCB hala uretim release seviyesinde degil

`fotometri_v2_4_gate_a3_pcb_duzeltme\fotometri_v2_4_gate_a3_fixed.kicad_pcb` kontrolunde:

- segment: 0
- via: 0
- copper zone: 0
- footprint: 50
- pad: 189

Bu dosya temiz baslangic/yerlesim dosyasidir; route edilmis uretim PCB'si degildir.

### 2. DRC kritik kisa devreler temizlenmis ama rapor sifir degil

Mevcut DRC raporunda kalanlar:

- 50 adet `lib_footprint_issues`
- 23 adet `solder_mask_bridge`
- 6 adet `silk_over_copper`
- 1 adet `silk_edge_clearance`
- 140 adet unconnected item

Kisa devre/clearance/track crossing gibi kritik hatalar temizlenmis gorunuyor; ancak unconnected sayisi routing yapilmadigini net gosteriyor.

### 3. Optik yol hedefi referanslarla tekrar dogrulanmali

Paket Rev-A icin 2 mm optik yolu kilitlemis. Bu, tibbi ozon konsantrasyonlari icin makul bir baslangic olabilir; fakat `TN1_OzoneHandbook` yuksek konsantrasyonlarda 0.4-0.8 mm gibi daha kisa yollarin gerekebilecegini gosteriyor.

Bu nedenle hedef olcum araligi net tabloya baglanmali:

- ug/ml veya g/Nm3 hedef aralik
- beklenen maksimum konsantrasyon
- secilen optik yol
- fotodiyot/TIA doyum limiti
- kalibrasyon gaz referansi

### 4. Sicaklik/basinc kompanzasyonu gereksinimi yeterince sert kapatilmis degil

Pakette pressure input opsiyonel olarak geciyor. Referansa gore analizor seviyesinde g/Nm3 veya normalize sonuc isteniyorsa sicaklik ve basinc kompanzasyonu opsiyonel degil, zorunlu kabul edilmeli.

### 5. 965BT/965ST datasheet teknik hedefleri henuz entegre edilmedi

Bu iki datasheet mevcut lokal okuyucu ile metne acilamadi. Bu belgelerde olcum araligi, dogruluk, cozunurluk, flow ve basinc degerleri varsa hedef teknik tabloya eklenmeli.

## Duzeltilmesi Gerekenler

1. PCB tasarimcisi `fotometri_v2_4_gate_a3_fixed.kicad_pcb` dosyasindan baslayarak tum netleri manuel route etmeli.
2. U1, D2/D3, R3/R4 icin yapilan geometri duzeltmeleri tasarimci tarafindan KiCad footprint seviyesinde kalici hale getirilmeli.
3. DRC/ERC sifir kritik hata raporu alinmali.
4. Unconnected item sayisi 0 olmali veya bilincli NC olarak isaretlenmeli.
5. Final Gerber, drill, BOM, pick-place ve assembly drawing sadece route edilmis final dosyadan alinmali.
6. 2 mm optik yol icin hesap/bench dogrulama eklenmeli; gerekirse 0.8 mm / 1 mm / 2 mm alternatif hucre varyantlari test planina eklenmeli.
7. Sicaklik ve basinc sensorleri normalize olcum cikisi icin zorunlu kabul edilmeli.
8. Ozon destructor/tahliye yolu, flow fault ve kacak testi uretim test matrisi icinde PASS/FAIL kriterleriyle sertlestirilmeli.
9. 965BT/965ST datasheet degerleri manuel olarak okunup teknik hedef matrisi guncellenmeli.

## Guncel Karar

Donanimciya verilebilir: Evet.

PCB tasarimcisine verilebilir: Evet.

PCB ureticisine Gerber olarak verilebilir: Hayir.

Prototip uretime baslanabilir: Sadece PCB tasarimcisi routing, DRC/ERC ve final Gerber setini kapattiktan sonra.





