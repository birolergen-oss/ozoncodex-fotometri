# PCB Layout Tamamlama Aksiyonlari v1.7

## Zorunlu aksiyonlar
1. KiCad sematikten PCB'ye tum komponentleri guncelle.
2. BOM referanslari ile PCB referanslarini eslestir.
3. Fotodiyot - TIA giris hatti 5 mm hedefini koru.
4. TIA girisi etrafinda guard ring uygula.
5. Analog GND ve digital GND ayrimini tek nokta birlesim ile uygula.
6. HV ozon jeneratörü kablolarindan analog frontend'i fiziksel olarak uzak tut.
7. ADC giris filtrelerini MCU pinlerine yakin yerlestir.
8. SWD, UART/RS485, kalibrasyon ve test noktalarini erisilebilir yap.
9. DRC temizlenmeden Gerber export yapma.
10. ERC/DRC raporlarini release klasorune koy.

## Kritik analog bolge notu
Fotodiyot akimlari pA-nA mertebesindedir. Nem, flux kalintisi, uzun iz ve guard ring eksikligi olcum hatasina dogrudan yansir. TIA bolgesi temizlenebilir, kaplanabilir ve dijital bolgeden uzak tutulabilir sekilde tasarlanmalidir.
