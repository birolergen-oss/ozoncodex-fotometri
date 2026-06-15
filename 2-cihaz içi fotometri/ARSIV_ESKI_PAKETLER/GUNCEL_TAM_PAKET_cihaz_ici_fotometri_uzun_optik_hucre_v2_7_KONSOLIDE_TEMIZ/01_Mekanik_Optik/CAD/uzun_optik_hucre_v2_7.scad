// ============================================================
// Uzun Optik HÃ¼cre â€” Rev-B v2.7
// Aktif optik yol (cuvette gap): 0.6 mm (Gate A3, sabit)
// Fiziksel gÃ¶vde boyu: 300 mm (250-350mm sÄ±nÄ±fÄ±, orta deÄŸer)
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

gaz_port_cap    = 6;     // mm â€” gaz giriÅŸ/Ã§Ä±kÄ±ÅŸ port Ã§apÄ±
gaz_port_konum  = 60;    // mm â€” gÃ¶vde uÃ§larÄ±ndan gaz portuna mesafe

uv_yuva_cap     = 12;     // mm â€” UV kaynak yuvasÄ±
uv_yuva_derinlik= 15;    // mm

fotodiyot_yuva_cap = 10; // mm â€” D2/D3 fotodiyot yuvasÄ±
fotodiyot_yuva_derinlik = 12;

montaj_delik_cap = 4;    // mm â€” M4 montaj
montaj_delik_kenar = 8;  // mm â€” kenardan mesafe

preamp_konnektor_genislik = 15; // mm â€” preamp kart Ã§Ä±kÄ±ÅŸ penceresi
preamp_konnektor_yukseklik = 10;

// Merkez referans â€” cuvette gap gÃ¶vde ortasÄ±nda
merkez_x = govde_uzunluk / 2;

// â”€â”€ RENKLER (gÃ¶rsel ayrÄ±m iÃ§in) â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€
renk_govde   = [0.15, 0.15, 0.17];      // siyah anodize alÃ¼minyum
renk_pencere = [0.7, 0.9, 1.0, 0.4];    // quartz, yarÄ± ÅŸeffaf
renk_sim     = [0.8, 0.8, 0.85];        // SS316 shim
renk_gaz     = [0.3, 0.6, 0.9, 0.6];    // gaz yolu (gÃ¶sterim)
renk_uv      = [1.0, 0.6, 0.0];         // UV kaynak yuvasÄ±
renk_foto    = [0.2, 0.8, 0.4];         // fotodiyot yuvasÄ±

// ============================================================
// ANA GÃ–VDE â€” dÄ±ÅŸtan gÃ¶rÃ¼nÃ¼m, ortasÄ± kesitli (cuvette bÃ¶lgesi)
// ============================================================
module govde_disi() {
    color(renk_govde)
    difference() {
        // Ana blok
        translate([0, -govde_genislik/2, -govde_yukseklik/2])
            cube([govde_uzunluk, govde_genislik, govde_yukseklik]);

        // Ä°Ã§ gaz/optik kanal (boydan boya, merkez eksende)
        translate([-1, 0, 0])
        rotate([0, 90, 0])
            cylinder(h=govde_uzunluk+2, d=gaz_port_cap+2, $fn=32);
    }
}

// ============================================================
// CUVETTE GAP â€” 0.6mm aktif optik yol
// Ä°ki quartz pencere arasÄ±ndaki dar boÅŸluk
// ============================================================
module cuvette_gap_montaji() {
    // Sol pencere (UV kaynak tarafÄ±)
    translate([merkez_x - cuvette_gap/2 - pencere_kalinlik, 0, 0])
    rotate([0, 90, 0])
    color(renk_pencere)
        cylinder(h=pencere_kalinlik, d=pencere_cap, $fn=48);

    // SS316 precision shim â€” cuvette gap'i tanÄ±mlar
    translate([merkez_x - cuvette_gap/2, 0, 0])
    rotate([0, 90, 0])
    color(renk_sim)
        difference() {
            cylinder(h=cuvette_gap, d=pencere_cap+2, $fn=48);
            cylinder(h=cuvette_gap, d=gaz_port_cap, $fn=48); // gaz geÃ§iÅŸi
        }

    // SaÄŸ pencere (fotodetektÃ¶r tarafÄ±)
    translate([merkez_x + cuvette_gap/2, 0, 0])
    rotate([0, 90, 0])
    color(renk_pencere)
        cylinder(h=pencere_kalinlik, d=pencere_cap, $fn=48);

    // Cuvette gap'in kendisi â€” vurgulamak iÃ§in ince highlight
    translate([merkez_x - cuvette_gap/2, 0, 0])
    rotate([0, 90, 0])
    color([1, 0.3, 0.3, 0.8])
        cylinder(h=cuvette_gap, d=gaz_port_cap, $fn=48);
}

// ============================================================
// UV KAYNAK YUVASI â€” gÃ¶vdenin bir ucunda
// ============================================================
module uv_kaynak_yuvasi() {
    translate([merkez_x - cuvette_gap/2 - pencere_kalinlik - uv_yuva_derinlik, 0, 0])
    rotate([0, 90, 0])
    color(renk_uv)
        cylinder(h=uv_yuva_derinlik, d=uv_yuva_cap, $fn=32);
}

// ============================================================
// FOTODÄ°YOT YUVASI (D2/D3 â€” preamp kart tarafÄ±)
// ============================================================
module fotodiyot_yuvasi() {
    translate([merkez_x + cuvette_gap/2 + pencere_kalinlik, 0, 0])
    rotate([0, 90, 0])
    color(renk_foto)
        cylinder(h=fotodiyot_yuva_derinlik, d=fotodiyot_yuva_cap, $fn=32);
}

// ============================================================
// PREAMP KART Ã‡IKIÅž PENCERESÄ° â€” gÃ¶vde Ã¼st yÃ¼zeyinde
// Fotodiyot yuvasÄ±nÄ±n Ã¼stÃ¼nde, ekranlÄ± kablo iÃ§in kesit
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
// GAZ PORTLARI â€” giriÅŸ/Ã§Ä±kÄ±ÅŸ, gÃ¶vde uÃ§larÄ±na yakÄ±n
// ============================================================
module gaz_portlari() {
    // GiriÅŸ portu (UV kaynak tarafÄ± ucundan)
    translate([gaz_port_konum, 0, govde_yukseklik/2 - 5])
    color(renk_gaz)
        cylinder(h=10, d=gaz_port_cap, $fn=24);

    // Ã‡Ä±kÄ±ÅŸ portu (fotodiyot tarafÄ± ucundan)
    translate([govde_uzunluk - gaz_port_konum, 0, govde_yukseklik/2 - 5])
    color(renk_gaz)
        cylinder(h=10, d=gaz_port_cap, $fn=24);
}

// ============================================================
// MONTAJ DELÄ°KLERÄ° â€” 4 kÃ¶ÅŸe, titreÅŸimsiz sabitleme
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
        // Yuvalar ve portlar gÃ¶vdeden Ã§Ä±karÄ±lÄ±r (kesim/oyuk)
        uv_kaynak_yuvasi();
        fotodiyot_yuvasi();
        preamp_konnektor_penceresi();
        montaj_delikleri();
    }
    cuvette_gap_montaji();
    gaz_portlari();
}

// â”€â”€ RENDER â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€
uzun_optik_hucre();

// â”€â”€ ETÄ°KETLER (yorum olarak boyut Ã¶zeti) â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€â”€
echo("=== UZUN OPTIK HÃœCRE v2.7 BOYUT Ã–ZETÄ° ===");
echo(str("GÃ¶vde uzunluk: ", govde_uzunluk, " mm (250-350mm sÄ±nÄ±fÄ±)"));
echo(str("Aktif optik yol (cuvette gap): ", cuvette_gap, " mm â€” Gate A3 SABÄ°T"));
echo(str("Precision shim kalÄ±nlÄ±k: ", sim_kalinlik, " mm (SS316)"));
echo(str("Gaz port aralÄ±ÄŸÄ±: ", govde_uzunluk - 2*gaz_port_konum, " mm"));


