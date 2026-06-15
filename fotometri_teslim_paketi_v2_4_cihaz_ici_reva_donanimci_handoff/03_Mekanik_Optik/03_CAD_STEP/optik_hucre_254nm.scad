
// Optik Hücre — 254nm Ozon Fotometri Modülü
// OpenSCAD v2023 — "openscad -o optik_hucre.step optik_hucre.scad"
// Birimler: mm

$fn = 64;  // Silindir segmentleri

module optik_hucre() {
    difference() {
        // Ana gövde
        cube([150, 40, 40]);

        // Gaz kanalı / optik yol (Ø8mm, X ekseni boyunca)
        translate([0, 20, 20])
            rotate([0, 90, 0])
                cylinder(h=150, d=8);

        // Sol Quartz pencere yuvası (Ø24.1mm, d=3mm)
        translate([0, 20, 20])
            rotate([0, 90, 0])
                cylinder(h=3, d=24.1);

        // Sağ Quartz pencere yuvası
        translate([147, 20, 20])
            rotate([0, 90, 0])
                cylinder(h=3, d=24.1);

        // Sol O-ring kanalları (AS568-015: d=1.78mm, groove Ø=13.72mm)
        translate([3, 20, 20])
            rotate([0, 90, 0])
                difference() {
                    cylinder(h=1.8, d=27.0);  // dış
                    cylinder(h=1.8, d=24.1);  // iç (pencere çapı)
                }
        translate([6.5, 20, 20])
            rotate([0, 90, 0])
                difference() {
                    cylinder(h=1.8, d=27.0);
                    cylinder(h=1.8, d=24.1);
                }

        // Sağ O-ring kanalları
        translate([141, 20, 20])
            rotate([0, 90, 0])
                difference() {
                    cylinder(h=1.8, d=27.0);
                    cylinder(h=1.8, d=24.1);
                }
        translate([144.5, 20, 20])
            rotate([0, 90, 0])
                difference() {
                    cylinder(h=1.8, d=27.0);
                    cylinder(h=1.8, d=24.1);
                }

        // Gaz giriş portu (üstten, Ø3.5mm pilot + Ø7mm NPT saha)
        translate([40, 20, 40])
            cylinder(h=20, d=3.5);         // pilot delik
        translate([40, 20, 32])
            cylinder(h=9, d=7.0);          // 1/8" NPT saha deliği

        // Gaz çıkış portu
        translate([110, 20, 40])
            cylinder(h=20, d=3.5);
        translate([110, 20, 32])
            cylinder(h=9, d=7.0);

        // 4× M3 montaj deliği (köşelerden 5mm içeride)
        translate([5, 5, 0])   cylinder(h=40, d=3.2);
        translate([5, 35, 0])  cylinder(h=40, d=3.2);
        translate([145, 5, 0]) cylinder(h=40, d=3.2);
        translate([145, 35, 0])cylinder(h=40, d=3.2);
    }
}

optik_hucre();
