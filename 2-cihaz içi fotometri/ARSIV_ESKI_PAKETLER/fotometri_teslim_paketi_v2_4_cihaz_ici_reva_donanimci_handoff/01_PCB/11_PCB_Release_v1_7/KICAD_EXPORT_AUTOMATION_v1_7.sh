#!/usr/bin/env bash
set -euo pipefail

# Bu script KiCad 7/8 CLI kurulu bir bilgisayarda calistirilmalidir.
# Kullanim:
#   cd 01_PCB/00_KiCad_Kaynak
#   bash ../11_PCB_Release_v1_7/KICAD_EXPORT_AUTOMATION_v1_7.sh

PROJECT="fotometri_254nm"
PCB="../06_PCB_Layout/${PROJECT}.kicad_pcb"
OUT="../11_PCB_Release_v1_7/GERBER_RELEASE"
mkdir -p "$OUT/gerber" "$OUT/drill" "$OUT/assembly" "$OUT/reports"

if ! command -v kicad-cli >/dev/null 2>&1; then
  echo "HATA: kicad-cli bulunamadi. KiCad 7/8 kurulu olmali." >&2
  exit 1
fi

if [ ! -f "$PCB" ]; then
  echo "HATA: PCB dosyasi bulunamadi: $PCB" >&2
  exit 1
fi

kicad-cli pcb drc "$PCB" --output "$OUT/reports/DRC_REPORT.rpt" || true
kicad-cli sch erc "${PROJECT}.kicad_sch" --output "$OUT/reports/ERC_REPORT.rpt" || true

kicad-cli pcb export gerbers "$PCB" --output "$OUT/gerber" --layers F.Cu,B.Cu,F.Paste,B.Paste,F.Silkscreen,B.Silkscreen,F.Mask,B.Mask,Edge.Cuts
kicad-cli pcb export drill "$PCB" --output "$OUT/drill" --format excellon
kicad-cli pcb export pos "$PCB" --output "$OUT/assembly/${PROJECT}_pick_place.csv" --format csv --units mm --side both
kicad-cli pcb export pdf "$PCB" --output "$OUT/assembly/${PROJECT}_assembly_drawing.pdf" --layers F.Fab,F.Silkscreen,Edge.Cuts

echo "[OK] KiCad export tamamlandi: $OUT"
