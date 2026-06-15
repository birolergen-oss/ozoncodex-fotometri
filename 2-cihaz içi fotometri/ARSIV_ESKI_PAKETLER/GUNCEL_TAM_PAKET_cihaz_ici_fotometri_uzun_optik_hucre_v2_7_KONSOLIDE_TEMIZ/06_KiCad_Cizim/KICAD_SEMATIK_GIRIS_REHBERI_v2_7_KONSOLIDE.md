# KiCad Åžematik GiriÅŸ Rehberi â€” Kontrol PCB v2.7 KONSOLIDE (REV-B-005)

## Kapsam

PCB_ELEKTRONIK_MIMARI_BLOK_DIYAGRAMI_v2_7.md'deki 6 bÃ¶lgeyi,
SATIN_ALMA_LISTESI_ON_BOM_v2_7.csv'deki seÃ§ilmiÅŸ/aday parÃ§alarÄ± ve
v27_konsolide_netlist (bu dosyada tablo halinde) temel alan KiCad ÅŸematik
giriÅŸ planÄ±. PCB tasarÄ±mcÄ± bu rehberi KiCad Schematic Editor'da
sÄ±fÄ±rdan proje aÃ§arken kullanÄ±r.

**Not:** Bu paket henÃ¼z Ã§izilmiÅŸ .kicad_sch iÃ§ermez â€” sembol
kÃ¼tÃ¼phanesi referanslarÄ± gerÃ§ek KiCad kurulumuna baÄŸlÄ± olduÄŸu iÃ§in
sentetik ÅŸematik dosyasÄ± Ã¼retmek hataya aÃ§Ä±ktÄ±r. Bu rehber, doÄŸru
sembolleri ve baÄŸlantÄ±larÄ± PCB tasarÄ±mcÄ±nÄ±n kendi KiCad'Ä±nda hÄ±zlÄ±ca
girmesi iÃ§in referanstÄ±r.

---

## Proje Kurulumu

1. **File â†’ New â†’ Project** â†’ `fotometri_kontrol_pcb_v2_7_konsolide`
2. Åžematik kaÄŸÄ±t boyutu: A3 (6 bÃ¶lge iÃ§in yeterli alan)
3. Sayfa baÅŸlÄ±ÄŸÄ±na not: "Rev-B v2.7 KONSOLIDE â€” 6 bÃ¶lgeli mimari, REV-B-005"

---

## BÃ¶lge 1 â€” Optik/TIA Analog

| BileÅŸen | KiCad sembolÃ¼ | DeÄŸer | Not |
|---|---|---|---|
| J_PREAMP | `Connector_Generic:Conn_01x05` | Preamp_kablo_5pin | TIA_REF_OUT, TIA_MEAS_OUT, GNDA, +3V3_A, SHIELD â€” PREAMP_KABLO_KONNEKTOR_PINOUT_v2_7.md |
| C_FILT_REF | `Device:C` | 100nF | TIA_REF_OUT â†’ ADC_REF_PA0 filtre |
| C_FILT_MEAS | `Device:C` | 100nF | TIA_MEAS_OUT â†’ ADC_MEAS_PA1 filtre |

**Not:** D2/D3 (S12742-254) ve U2 (OPA2188AIDR) bu ÅŸematikte YOK â€”
preamp kart Ã¼zerinde, ayrÄ± bir alt-ÅŸematik/proje olarak Ã§izilecek
(TIA_KONUM_KARARI_v2_7.md). Bu bÃ¶lge sadece preamp'ten gelen
sinyalin ADC'ye giriÅŸ filtresini iÃ§erir.

**YerleÅŸim notu:** Bu bÃ¶lge, GNDA pour ile Ã§evrili, BÃ¶lge 2/4/5'ten
fiziksel uzak.

---

## BÃ¶lge 2 â€” UV SÃ¼rÃ¼cÃ¼

| BileÅŸen | KiCad sembolÃ¼ | DeÄŸer | Not |
|---|---|---|---|
| J_UVCABLE | `Connector_Generic:Conn_01x02` | UV_kaynak_kablo | UV_LED_OUT, GND â€” gÃ¶vdedeki kablo kanalÄ±na gider (UZUN_OPTIK_HUCRE_CAD_TASLAGI_v2_7_konsolide.md madde 3) |
| U_UVDRV | Aday: `Driver_LED:` ailesi veya basit constant-current devresi | UV_LED_CC_Driver | Vishay VLMU35CM (BOM aday) sÃ¼rÃ¼cÃ¼sÃ¼ â€” final IC seÃ§imi aÃ§Ä±k |
| Q_UV | `Transistor_FET:BSS138` | BSS138 | UV_EN enable switch |

**Pin baÄŸlantÄ±larÄ±:**
- U1.PB1 (UV_EN) â†’ Q_UV.G
- U1.PA8 (UV_PWM) â†’ U_UVDRV.PWM giriÅŸ
- U1.PB2 (UV_FAULT, giriÅŸ) â† U_UVDRV.FAULT
- U_UVDRV.OUT â†’ J_UVCABLE.1 (UV_LED_OUT)

**AÃ§Ä±k:** U_UVDRV iÃ§in kesin IC seÃ§imi yok â€” Vishay VLMU35CM'in
forward akÄ±mÄ±na uygun (datasheet'e gÃ¶re tipik 20-100mA aralÄ±ÄŸÄ±)
sabit akÄ±m sÃ¼rÃ¼cÃ¼ veya basit MOSFET+direnÃ§ regÃ¼lasyonu seÃ§ilecek.
Bu, BOM_PARCA_SECIM_KRITERLERI_v2_7.md madde 1'deki aÃ§Ä±k noktayla
baÄŸlantÄ±lÄ±.

---

## BÃ¶lge 3 â€” MCU/ADC/Dijital Ä°ÅŸlem

| BileÅŸen | KiCad sembolÃ¼ | DeÄŸer | Not |
|---|---|---|---|
| U1 | `MCU_ST_STM32G4:STM32G431CBUx` | STM32G431CBU6 | v2.4'ten korunan MCU |
| X1 | `Device:Crystal` | 8MHz | + 2x yÃ¼k kapasitÃ¶rÃ¼ (v2.4 C13/C14 ile aynÄ±) |
| U_BMP390 | `Sensor_Pressure:BMP390` (KiCad 7+ kÃ¼tÃ¼phanesinde mevcut; yoksa BMP388 sembolÃ¼nÃ¼ BMP390 olarak yeniden adlandÄ±r â€” pinout uyumlu) | BMP390 | I2C, REV-B-006 Gate B1 â€” BMP388 YERÄ°NE |
| DSP1 | `Display:` SSD1306 modÃ¼lÃ¼ (v2.4'teki ile aynÄ±) | SSD1306_OLED | I2C, aynÄ± hat BMP390 ile paylaÅŸÄ±lÄ±r (farklÄ± adres) |
| SW1/SW2/SW3 | `Switch:SW_Push` | ZERO_CAL/SPAN_CAL/PARAM_MENU | v2.4 ile aynÄ± |
| J_SENSOR | `Connector_Generic:Conn_01x04` | Sensor_konnektoru | FLOW_OK, FLOW_ANALOG, GND, +3V3 |
| J_SWD | `Connector_Generic:Conn_01x04` | SWD_programlama | SWDIO, SWCLK, GND, +3V3 |

**Pin baÄŸlantÄ±larÄ± (BMP390/I2C):**
- U1.PB6 (I2C1_SCL) â†’ U_BMP390.SCL, DSP1.SCL (paylaÅŸÄ±lan hat)
- U1.PB7 (I2C1_SDA) â†’ U_BMP390.SDA, DSP1.SDA (paylaÅŸÄ±lan hat)
- U_BMP390 dahili sÄ±caklÄ±k â†’ firmware `AdcPkt_t.temp_c` (BOM kriterleri madde 6)

**Pin baÄŸlantÄ±larÄ± (sensÃ¶r/debi):**
- U1.PC0 â†’ J_SENSOR.1 (FLOW_OK, dijital giriÅŸ)
- U1.PA2 â†’ J_SENSOR.2 (FLOW_ANALOG, ADC giriÅŸi â€” opsiyonel kullanÄ±m)

**Pin baÄŸlantÄ±larÄ± (ADC â€” BÃ¶lge 1'den gelen):**
- U1.PA0 (ADC_REF_PA0) â† C_FILT_REF.2
- U1.PA1 (ADC_MEAS_PA1) â† C_FILT_MEAS.2

**Pin baÄŸlantÄ±larÄ± (DAC/Alarm â€” v2.4 ile aynÄ±):**
- U1.PA4 â†’ DAC_OUT â†’ J_MAIN (ana kart 0-10V Ã§Ä±kÄ±ÅŸ)
- U1.PB0 â†’ ALARM_N â†’ J_MAIN

---

## BÃ¶lge 4 â€” HaberleÅŸme Transceiver (opsiyonel footprint)

| BileÅŸen | KiCad sembolÃ¼ | DeÄŸer | Not |
|---|---|---|---|
| U_RS485 | `Interface_UART:MAX485` | MAX485_opsiyonel | DNP (do-not-populate) varsayÄ±lan |
| U_CAN | `Interface_CAN_LIN:TCAN1042` | TCAN1042_opsiyonel | DNP varsayÄ±lan |
| J_COMM | `Connector_Generic:Conn_01x06` | Haberlesme_opsiyonel | UART_TX/RX (her zaman), RS485_A/B, CAN_H/L (opsiyonel) |

**Pin baÄŸlantÄ±larÄ±:**
- U1.PA9 (UART_TX) â†’ J_COMM.1, U_RS485.DI (opsiyonel)
- U1.PA10 (UART_RX) â†’ J_COMM.2, U_RS485.RO (opsiyonel)
- U_RS485.A/B â†’ J_COMM.3/4 (footprint var, IC montajÄ± opsiyonel)
- U_CAN.H/L â†’ J_COMM.5/6 (footprint var, IC montajÄ± opsiyonel)

**Ãœretim notu:** Ä°lk prototipte UART_TX/RX her zaman baÄŸlanÄ±r.
RS485/CAN IC'leri ve ilgili pasif bileÅŸenler (termination direnÃ§leri
vb.) i-mode ana kart kararÄ±na gÃ¶re monte edilir veya BOM'dan dÃ¼ÅŸÃ¼lÃ¼r
(FOTOMETRI_ELEKTRONIK_MIMARI_FINAL_NOTU_v2_7.md madde 4 ile uyumlu).

---

## BÃ¶lge 5 â€” Valf/Power Driver

| BileÅŸen | KiCad sembolÃ¼ | DeÄŸer | Not |
|---|---|---|---|
| Q_VSAMPLE, Q_VZERO, Q_VPURGE | `Transistor_FET:IRLZ44N` | IRLZ44N | Low-side N-MOSFET, logic-level gate |
| D_FB1, D_FB2, D_FB3 | `Diode:1N5819` | 1N5819 | Schottky flyback, her valf bobini iÃ§in paralel |
| J_VALF | `Connector_Generic:Conn_01x04` | Valf_kablo_demeti | V_SAMPLE/ZERO/PURGE Ã§Ä±kÄ±ÅŸlarÄ± + +12V_VALF |
| J_SAFETY | `Connector_Generic:Conn_01x02` | Destructor_interlock | DESTRUCTOR_OK + GND |

**Pin baÄŸlantÄ±larÄ± (her valf iÃ§in aynÄ± topoloji, Ã¶rnek V_ZERO):**
- U1.PC5 (V_ZERO) â†’ Q_VZERO.G (gate, seri direnÃ§ ile, Ã¶rn. 100Î©-1kÎ©)
- Q_VZERO.D â†’ J_VALF.2 (valf bobini -), D_FB2 anot
- Q_VZERO.S â†’ GND
- D_FB2 katot â†’ +12V_VALF (flyback koruma)

**Pin baÄŸlantÄ±larÄ± (gÃ¼venlik):**
- U1.PC7 (DESTRUCTOR_OK, giriÅŸ, pull-up) â† J_SAFETY.1

**Firmware entegrasyonu:** V_ZERO, auto-zero state machine'inin
(ST_AUTO_ZERO, v2.1'den beri mevcut) donanÄ±m Ã§Ä±kÄ±ÅŸÄ± olur.
DESTRUCTOR_OK=0 â†’ firmware UV_EN ve V_SAMPLE'Ä± kilitler
(FOTOMETRI_ELEKTRONIK_MIMARI_FINAL_NOTU_v2_7.md madde 7).

---

## BÃ¶lge 6 â€” KonnektÃ¶r/Harness + GÃ¼Ã§ RegÃ¼lasyonu

| BileÅŸen | KiCad sembolÃ¼ | DeÄŸer | Not |
|---|---|---|---|
| J_MAIN | `Connector_Generic:Conn_01x06` | i-mode_ana_kart | +12V_IN, GND, +3V3 (opsiyonel Ã§Ä±kÄ±ÅŸ), DAC_OUT, ALARM_N, spare |
| U_LDO5 | `Regulator_Linear:AP2112K-5.0` | AP2112K-5.0 | 12Vâ†’5V logic (gerekirse ara kademe) |
| U_LDO33D | `Regulator_Linear:AP2112K-3.3` | AP2112K-3.3 | â†’3V3 dijital â€” v2.4 U4 ile aynÄ± |
| U_LDO33A | `Regulator_Linear:LT3042` | LT3042 | â†’3V3 analog (preamp besleme) â€” v2.4 U3 ile aynÄ± |

**Pin baÄŸlantÄ±larÄ±:**
- J_MAIN.1 (+12V_IN) â†’ U_LDO5.IN (veya doÄŸrudan U_LDO33D/A.IN, 12V
  toleranslÄ±ysa â€” LT3042/AP2112K giriÅŸ aralÄ±ÄŸÄ± kontrol edilmeli)
- U_LDO33A.OUT â†’ +3V3_A â†’ J_PREAMP.4 (preamp besleme)
- U_LDO33D.OUT â†’ +3V3_D â†’ U1.VDD, DSP1.VCC, U_BMP390.VDD

**v2.4'ten korunan:** LT3042 (analog LDO) ve AP2112K-3.3 (dijital
LDO) seÃ§imleri â€” sadece preamp besleme hattÄ± artÄ±k J_PREAMP
konnektÃ¶rÃ¼ Ã¼zerinden gidiyor (eskiden doÄŸrudan PCB Ã¼zerindeydi).

---

## Genel GND/GNDA AyrÄ±mÄ±

v2.4'teki star-grounding prensibi korunur:
- GNDA: J_PREAMP.3 Ã¼zerinden preamp karttan gelir, ana PCB'de TEK
  noktada GND'ye baÄŸlanÄ±r (PREAMP_KABLO_KONNEKTOR_PINOUT_v2_7.md)
- GND: J_MAIN, valf sÃ¼rÃ¼cÃ¼ler, dijital bÃ¶lge â€” genel referans
- BÃ¶lge 1 (analog) fiziksel olarak BÃ¶lge 2/4/5'ten ayrÄ±k

---

## Net Listesi Ã–zeti (tam tablo)

| Net | BaÄŸlÄ± pinler |
|---|---|
| +12V_IN | J_MAIN.1 |
| +12V_VALF | J_MAIN.1 |
| +3V3_A | U_LDO33A.OUT, J_PREAMP.4 |
| +3V3_D | U_LDO33D.OUT |
| +5V | U_LDO5.OUT |
| ADC_MEAS_PA1 | C_FILT_MEAS.2, U1.PA1 |
| ADC_REF_PA0 | C_FILT_REF.2, U1.PA0 |
| ALARM_N | U1.PB0, J_MAIN.6 |
| CAN_H | U_CAN.H, J_COMM.5 |
| CAN_L | U_CAN.L, J_COMM.6 |
| DAC_OUT | U1.PA4, J_MAIN.5 |
| DESTRUCTOR_OK | U1.PC7, J_SAFETY.1 |
| FLOW_ANALOG | U1.PA2, J_SENSOR.2 |
| FLOW_OK | U1.PC0, J_SENSOR.1 |
| GND | J_MAIN.2 |
| GNDA | J_PREAMP.3 |
| OLED_SCL | U1.PB6 |
| OLED_SDA | U1.PB7 |
| PRESSURE_SCL | U1.PB6, U_BMP390.SCL |
| PRESSURE_SDA | U1.PB7, U_BMP390.SDA |
| RS485_A | U_RS485.A, J_COMM.3 |
| RS485_B | U_RS485.B, J_COMM.4 |
| SWCLK | U1.PA14, J_SWD.4 |
| SWDIO | U1.PA13, J_SWD.2 |
| SW_PARAM | U1.PC3, SW3.1 |
| SW_SPAN | U1.PC2, SW2.1 |
| SW_ZERO | U1.PC1, SW1.1 |
| TEMP_C | U_BMP390.TEMP_INT |
| TIA_MEAS_OUT | J_PREAMP.2, C_FILT_MEAS.1 |
| TIA_REF_OUT | J_PREAMP.1, C_FILT_REF.1 |
| UART_RX | U1.PA10, J_COMM.2 |
| UART_TX | U1.PA9, J_COMM.1 |
| UV_EN | U1.PB1, Q_UV.G |
| UV_FAULT | U1.PB2, U_UVDRV.FAULT |
| UV_LED_OUT | U_UVDRV.OUT, J_UVCABLE.1 |
| UV_PWM | U1.PA8, U_UVDRV.PWM |
| VALF_PURGE_OUT | Q_VPURGE.D, J_VALF.3 |
| VALF_SAMPLE_OUT | Q_VSAMPLE.D, J_VALF.1 |
| VALF_ZERO_OUT | Q_VZERO.D, J_VALF.2 |
| V_PURGE | U1.PC6, Q_VPURGE.G |
| V_SAMPLE | U1.PC4, Q_VSAMPLE.G |
| V_ZERO | U1.PC5, Q_VZERO.G |

---

## Sonraki AdÄ±mlar

1. PCB tasarÄ±mcÄ± yukarÄ±daki tabloyu kullanarak KiCad Schematic Editor'da
   bileÅŸenleri yerleÅŸtirir ve net etiketleriyle (Place Global Label) baÄŸlar
2. ERC (Electrical Rules Check) Ã§alÄ±ÅŸtÄ±rÄ±lÄ±r â€” 0 hata hedeflenir
3. PCB layout: 6 bÃ¶lge fiziksel yerleÅŸimi PCB_ELEKTRONIK_MIMARI_BLOK_DIYAGRAMI_v2_7.md
   ile uyumlu olacak
4. DRC, Gerber, Drill, Pick-place, Assembly Ã§Ä±ktÄ±larÄ± (REV-B-005 kabul kriteri)


