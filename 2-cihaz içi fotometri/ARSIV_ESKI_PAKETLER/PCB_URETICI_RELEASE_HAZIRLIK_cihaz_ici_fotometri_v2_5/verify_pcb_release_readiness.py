from pathlib import Path
import re
import sys

root = Path(__file__).resolve().parent
pcb = root / "01_KiCad_Kaynak" / "fotometri_v2_4_gate_a3_fixed.kicad_pcb"

if not pcb.exists():
    print("FAIL pcb file missing:", pcb)
    sys.exit(1)

text = pcb.read_text(encoding="ascii", errors="ignore")
stats = {
    "segments": len(re.findall(r"\(segment\s", text)),
    "vias": len(re.findall(r"\(via\s", text)),
    "zones": len(re.findall(r"\(zone\s", text)),
    "footprints": len(re.findall(r"\(footprint\s", text)),
    "pads": len(re.findall(r"\(pad\s", text)),
}

for key, value in stats.items():
    print(f"{key}={value}")

if stats["segments"] == 0 or stats["vias"] == 0 or stats["zones"] == 0:
    print("FAIL not ready for PCB manufacturer: routing/vias/zones are not complete.")
    sys.exit(2)

required = [
    root / "03_Uretici_Cikti_Sablonu" / "Gerber",
    root / "03_Uretici_Cikti_Sablonu" / "Drill",
    root / "03_Uretici_Cikti_Sablonu" / "BOM",
    root / "03_Uretici_Cikti_Sablonu" / "PickPlace",
    root / "03_Uretici_Cikti_Sablonu" / "Assembly",
    root / "03_Uretici_Cikti_Sablonu" / "Reports",
]

missing = [p for p in required if not p.exists()]
if missing:
    print("FAIL missing release folders:")
    for p in missing:
        print(" -", p)
    sys.exit(3)

print("PASS structure exists; still verify KiCad DRC/ERC before release.")

