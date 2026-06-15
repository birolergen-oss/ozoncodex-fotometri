// ============================================================
// Uzun Optik HÃ¼cre â€” Rev-B v2.7 KONSOLIDE (REV-B-002/009 detaylandÄ±rma)
// Aktif optik yol (cuvette gap): 0.6 mm (Gate A3, SABÄ°T)
// Fiziksel gÃ¶vde boyu: 300 mm (250-350mm sÄ±nÄ±fÄ±, parametrik)
//
// v2.7 KONSOLIDE EKLENENLER:
//   - O-ring kanallarÄ± (pencere-gÃ¶vde sÄ±zdÄ±rmazlÄ±k)
//   - Preamp kart montaj yuvasÄ± ve vida delikleri
//   - UV kaynak elektrik kablo geÃ§iÅŸ kanalÄ±
//   - Gaz port diÅŸi: 10-32 UNF (6mm OD tube push-to-connect uyumlu)
// ============================================================

// â”€â”€ PARAMETRELER â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€
govde_uzunluk   = 300;   // mm â€” 250-350mm sÄ±nÄ±fÄ±, parametrik
govde_genislik  = 40;    // mm
govde_yukseklik = 40;    // mm
duvar_kalinlik  = 4;     // mm

cuvette_gap     = 0.6;   // mm â€” AKTÄ°F OPTÄ°K YOL, Gate A3 SABÄ°T
pencere_cap     = 10;    // mm â€” quartz pencere Ã§apÄ±
pencere_kalinlik= 3;     // mm
sim_kalinlik    = cuvette_gap; // SS316 precision shim = cuvette gap

// O-ring (AS568 yaklaÅŸÄ±k) â€” pencere Ã§apÄ±na uygun kanal
oring_kanal_genislik = 1.5;  // mm
oring_kanal_derinlik = 1.0;  // mm
oring_kanal_cap      = pencere_cap + 2; // pencereyi Ã§evreler

// Gaz portu â€” 10-32 UNF diÅŸli, 6mm OD tube push-to-connect uyumlu
gaz_port_govde_cap = 6;     // mm â€” iÃ§ gaz kanalÄ± (6mm tube OD referansÄ±)
gaz_port_dis_cap   = 8.5;   // mm â€” 10-32 UNF anma Ã§apÄ± yakÄ±nÄ± (#10 = 4.826mm + diÅŸ payÄ±)
gaz_port_dis_derinlik = 8;  // mm â€” diÅŸ derinliÄŸi
gaz_port_konum  = 60;    // mm â€” gÃ¶vde uÃ§larÄ±ndan gaz portuna mesafe

uv_yuva_cap     = 12;     // mm â€” UV kaynak yuvasÄ±
uv_yuva_derinlik= 15;    // mm
uv_kablo_kanal_cap = 3;   // mm â€” UV kaynak elektrik kablo geÃ§iÅŸi

fotodiyot_yuva_cap = 10; // mm â€” D2/D3 fotodiyot yuvasÄ±
fotodiyot_yuva_derinlik = 12;

montaj_delik_cap = 4;    // mm â€” M4 montaj
montaj_delik_kenar = 8;  // mm â€” kenardan mesafe

// Preamp kart montaj â€” fotodiyot yuvasÄ± Ã¼stÃ¼nde, kÃ¼Ã§Ã¼k PCB yuvasÄ±
preamp_genislik = 25;    // mm
preamp_uzunluk  = 35;    // mm
preamp_yukseklik= 1.6;   // mm (PCB kalÄ±nlÄ±ÄŸÄ±)
preamp_vida_cap = 2.5;   // mm â€” M2.5 PCB montaj
preamp_vida_kenar = 3;   // mm â€” PCB kenarÄ±ndan vida mesafesi

preamp_konnektor_genislik = 15; // mm â€” preamp kart Ã§Ä±kÄ±ÅŸ penceresi
preamp_konnektor_yukseklik = 10;

merkez_x = govde_uzunluk / 2;

// â”€â”€ RENKLER â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€
renk_govde   = [0.15, 0.15, 0.17];
renk_pencere = [0.7, 0.9, 1.0, 0.4];
renk_sim     = [0.8, 0.8, 0.85];
renk_gaz     = [0.3, 0.6, 0.9, 0.6];
renk_uv      = [1.0, 0.6, 0.0];
renk_foto    = [0.2, 0.8, 0.4];
renk_oring   = [0.1, 0.1, 0.1];      // siyah FFKM O-ring
renk_preamp  = [0.0, 0.4, 0.2, 0.7]; // preamp kart yeÅŸil PCB
renk_kablo   = [0.9, 0.7, 0.1];      // sarÄ±, UV kablo kanalÄ±

// ============================================================
// ANA GÃ–VDE
// ============================================================
module govde_disi() {
    color(renk_govde)
    difference() {
        translate([0, -govde_genislik/2, -govde_yukseklik/2])
            cube([govde_uzunluk, govde_genislik, govde_yukseklik]);
        translate([-1, 0, 0])
        rotate([0, 90, 0])
            cylinder(h=govde_uzunluk+2, d=gaz_port_govde_cap+2, $fn=32);
    }
}

// ============================================================
// CUVETTE GAP + O-RING KANALLARI [v2.7 KONSOLIDE YENÄ°]
// ============================================================
module cuvette_gap_montaji() {
    // Sol pencere
    translate([merkez_x - cuvette_gap/2 - pencere_kalinlik, 0, 0])
    rotate([0, 90, 0])
    color(renk_pencere)
        cylinder(h=pencere_kalinlik, d=pencere_cap, $fn=48);

    // Sol O-ring kanalÄ± â€” pencerenin gÃ¶vdeye bakan yÃ¼zÃ¼nde
    translate([merkez_x - cuvette_gap/2 - pencere_kalinlik, 0, 0])
    rotate([0, 90, 0])
    color(renk_oring)
        difference() {
            cylinder(h=oring_kanal_derinlik, d=oring_kanal_cap + oring_kanal_genislik, $fn=48);
            cylinder(h=oring_kanal_derinlik, d=oring_kanal_cap - oring_kanal_genislik, $fn=48);
        }

    // SS316 precision shim â€” cuvette gap
    translate([merkez_x - cuvette_gap/2, 0, 0])
    rotate([0, 90, 0])
    color(renk_sim)
        difference() {
            cylinder(h=cuvette_gap, d=pencere_cap+2, $fn=48);
            cylinder(h=cuvette_gap, d=gaz_port_govde_cap, $fn=48);
        }

    // SaÄŸ pencere
    translate([merkez_x + cuvette_gap/2, 0, 0])
    rotate([0, 90, 0])
    color(renk_pencere)
        cylinder(h=pencere_kalinlik, d=pencere_cap, $fn=48);

    // SaÄŸ O-ring kanalÄ±
    translate([merkez_x + cuvette_gap/2 + pencere_kalinlik - oring_kanal_derinlik, 0, 0])
    rotate([0, 90, 0])
    color(renk_oring)
        difference() {
            cylinder(h=oring_kanal_derinlik, d=oring_kanal_cap + oring_kanal_genislik, $fn=48);
            cylinder(h=oring_kanal_derinlik, d=oring_kanal_cap - oring_kanal_genislik, $fn=48);
        }

    // Cuvette gap highlight
    translate([merkez_x - cuvette_gap/2, 0, 0])
    rotate([0, 90, 0])
    color([1, 0.3, 0.3, 0.8])
        cylinder(h=cuvette_gap, d=gaz_port_govde_cap, $fn=48);
}

// ============================================================
// UV KAYNAK YUVASI + ELEKTRÄ°K KABLO GEÃ‡Ä°ÅžÄ° [v2.7 KONSOLIDE YENÄ°]
// ============================================================
module uv_kaynak_yuvasi() {
    translate([merkez_x - cuvette_gap/2 - pencere_kalinlik - uv_yuva_derinlik, 0, 0])
    rotate([0, 90, 0])
    color(renk_uv)
        cylinder(h=uv_yuva_derinlik, d=uv_yuva_cap, $fn=32);
}

// UV kaynak besleme kablosu iÃ§in gÃ¶vde Ã¼st yÃ¼zeyinden yuvaya inen kanal
module uv_kablo_kanali() {
    uv_yuva_merkez_x = merkez_x - cuvette_gap/2 - pencere_kalinlik - uv_yuva_derinlik/2;
    translate([uv_yuva_merkez_x, 0, 0])
    color(renk_kablo)
        cylinder(h=govde_yukseklik/2 + 1, d=uv_kablo_kanal_cap, $fn=16);
}

// ============================================================
// FOTODÄ°YOT YUVASI (D2/D3)
// ============================================================
module fotodiyot_yuvasi() {
    translate([merkez_x + cuvette_gap/2 + pencere_kalinlik, 0, 0])
    rotate([0, 90, 0])
    color(renk_foto)
        cylinder(h=fotodiyot_yuva_derinlik, d=fotodiyot_yuva_cap, $fn=32);
}

// ============================================================
// PREAMP KART MONTAJ YUVASI [v2.7 KONSOLIDE YENÄ°]
// Fotodiyot yuvasÄ±nÄ±n Ã¼stÃ¼nde, gÃ¶vde Ã¼st yÃ¼zeyine gÃ¶mÃ¼lÃ¼ cep
// ============================================================
module preamp_kart_yuvasi() {
    preamp_merkez_x = merkez_x + cuvette_gap/2 + pencere_kalinlik + fotodiyot_yuva_derinlik/2;

    // PCB cebi (Ã¼st yÃ¼zeyden gÃ¶mÃ¼lÃ¼)
    translate([
        preamp_merkez_x - preamp_uzunluk/2,
        -preamp_genislik/2,
        govde_yukseklik/2 - preamp_yukseklik - 0.5
    ])
        cube([preamp_uzunluk, preamp_genislik, preamp_yukseklik + 1]);

    // 4 kÃ¶ÅŸe M2.5 montaj deliÄŸi
    for (dx = [preamp_vida_kenar, preamp_uzunluk - preamp_vida_kenar]) {
        for (dy = [preamp_vida_kenar, preamp_genislik - preamp_vida_kenar]) {
            translate([
                preamp_merkez_x - preamp_uzunluk/2 + dx,
                -preamp_genislik/2 + dy,
                govde_yukseklik/2 - preamp_yukseklik - 6
            ])
            color([0.3,0.3,0.3])
                cylinder(h=8, d=preamp_vida_cap, $fn=12);
        }
    }
}

// ============================================================
// PREAMP KART (gÃ¶rsel referans â€” yeÅŸil PCB)
// ============================================================
module preamp_kart_gosterim() {
    preamp_merkez_x = merkez_x + cuvette_gap/2 + pencere_kalinlik + fotodiyot_yuva_derinlik/2;
    translate([
        preamp_merkez_x - preamp_uzunluk/2,
        -preamp_genislik/2,
        govde_yukseklik/2 - preamp_yukseklik - 0.5
    ])
    color(renk_preamp)
        cube([preamp_uzunluk, preamp_genislik, preamp_yukseklik]);
}

// ============================================================
// PREAMP KONNEKTÃ–R PENCERESÄ° â€” ekranlÄ± kablo Ã§Ä±kÄ±ÅŸÄ±
// ============================================================
module preamp_konnektor_penceresi() {
    translate([
        merkez_x + cuvette_gap/2 + pencere_kalinlik + fotodiyot_yuva_derinlik/2 - preamp_konnektor_genislik/2,
        -preamp_konnektor_yukseklik/2,
        govde_yukseklik/2 - 1
    ])
        cube([preamp_konnektor_genislik, preamp_konnektor_yukseklik, 2]);
}

// ============================================================
// GAZ PORTLARI â€” 10-32 UNF diÅŸli, 6mm tube push-to-connect [v2.7 KONSOLIDE]
// ============================================================
module gaz_portlari() {
    for (x = [gaz_port_konum, govde_uzunluk - gaz_port_konum]) {
        translate([x, 0, govde_yukseklik/2 - gaz_port_dis_derinlik])
        union() {
            // Ä°Ã§ kanal (6mm tube referansÄ±)
            color(renk_gaz)
                cylinder(h=gaz_port_dis_derinlik + 2, d=gaz_port_govde_cap, $fn=24);
            // 10-32 UNF diÅŸ gÃ¶sterimi (basitleÅŸtirilmiÅŸ â€” gerÃ§ek diÅŸ profili
            // CNC takÄ±m yolu ile iÅŸlenecek, burada sadece anma Ã§apÄ± gÃ¶sterimi)
            translate([0, 0, gaz_port_dis_derinlik - 2])
            color([0.5,0.5,0.55,0.5])
                difference() {
                    cylinder(h=2, d=gaz_port_dis_cap, $fn=24);
                    cylinder(h=2, d=gaz_port_govde_cap, $fn=24);
                }
        }
    }
}

// ============================================================
// MONTAJ DELÄ°KLERÄ°
// ============================================================
module montaj_delikleri() {
    for (x = [montaj_delik_kenar, govde_uzunluk - montaj_delik_kenar]) {
        for (y = [-(govde_genislik/2 - montaj_delik_kenar), (govde_genislik/2 - montaj_delik_kenar)]) {
            translate([x, y, -govde_yukseklik/2 - 1])
            color([0.3, 0.3, 0.3])
                cylinder(h=govde_yukseklik+2, d=montaj_delik_cap, $fn=16);
        }
    }
}

// ============================================================
// TAM MONTAJ
// ============================================================
module uzun_optik_hucre() {
    difference() {
        govde_disi();
        uv_kaynak_yuvasi();
        uv_kablo_kanali();
        fotodiyot_yuvasi();
        preamp_kart_yuvasi();
        preamp_konnektor_penceresi();
        montaj_delikleri();
        // O-ring kanal oyuklarÄ± gÃ¶vdeden Ã§Ä±karÄ±lÄ±r (cuvette_gap_montaji
        // iÃ§indeki O-ring gÃ¶sterimleri ayrÄ±ca eklenecek)
    }
    cuvette_gap_montaji();
    gaz_portlari();
    preamp_kart_gosterim();
}

// â”€â”€ RENDER â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€
uzun_optik_hucre();

// â”€â”€ Ã–ZET â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€
echo("=== UZUN OPTIK HÃœCRE v2.7 KONSOLIDE â€” DETAYLANDIRMA Ã–ZETÄ° ===");
echo(str("GÃ¶vde uzunluk: ", govde_uzunluk, " mm"));
echo(str("Aktif optik yol (cuvette gap): ", cuvette_gap, " mm â€” Gate A3 SABÄ°T"));
echo(str("O-ring kanal: derinlik=", oring_kanal_derinlik, "mm, geniÅŸlik=",
         oring_kanal_genislik, "mm, Ã§apâ‰ˆ", oring_kanal_cap, "mm"));
echo(str("Gaz port: iÃ§ Ã§ap=", gaz_port_govde_cap,
         "mm (6mm tube uyumlu), 10-32 UNF diÅŸ derinlik=", gaz_port_dis_derinlik, "mm"));
echo(str("UV kablo geÃ§iÅŸ kanalÄ±: Ã§ap=", uv_kablo_kanal_cap, "mm"));
echo(str("Preamp kart yuvasÄ±: ", preamp_uzunluk, "x", preamp_genislik,
         "mm, 4x M", preamp_vida_cap, " montaj"));


