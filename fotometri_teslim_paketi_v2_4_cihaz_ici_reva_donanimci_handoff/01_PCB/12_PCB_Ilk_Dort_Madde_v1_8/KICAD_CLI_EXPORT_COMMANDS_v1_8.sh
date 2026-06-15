#!/usr/bin/env bash
set -euo pipefail
PROJECT_DIR="${1:-.}"
PCB="$PROJECT_DIR/01_PCB/06_PCB_Layout/fotometri_254nm.kicad_pcb"
SCH="$PROJECT_DIR/01_PCB/00_KiCad_Kaynak/fotometri_254nm.kicad_sch"
OUT="$PROJECT_DIR/01_PCB/12_PCB_Ilk_Dort_Madde_v1_8/GERBER_DRILL_PNP_REAL_OUTPUT"
mkdir -p "$OUT"
if ! command -v kicad-cli >/dev/null 2>&1; then
  echo "ERROR: kicad-cli bulunamadı. KiCad 7/8 kurulu makinede çalıştırın." >&2
  exit 2
fi
kicad-cli sch erc "$SCH" --output "$OUT/ERC_REPORT.rpt"
kicad-cli pcb drc "$PCB" --output "$OUT/DRC_REPORT.rpt" --format report
kicad-cli pcb export gerbers "$PCB" --output "$OUT/gerbers" --layers F.Cu,In1.Cu,In2.Cu,B.Cu,F.Paste,B.Paste,F.Silkscreen,B.Silkscreen,F.Mask,B.Mask,Edge.Cuts
kicad-cli pcb export drill "$PCB" --output "$OUT/drill" --format excellon --excellon-zeros-format decimal
kicad-cli pcb export pos "$PCB" --output "$OUT/pick_place.csv" --format csv --units mm --side both
echo "Gerçek üretim çıktıları oluşturuldu: $OUT"
