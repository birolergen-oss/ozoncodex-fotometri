from pathlib import Path
import csv
import sys

ROOT = Path(__file__).resolve().parents[2]
MATRIX = ROOT / "06_Uretim_QA" / "07_Donanimci_Handoff_Gate_v2_4" / "DONANIMCI_HANDOFF_GATE_v2_4.csv"

def main() -> int:
    missing = []
    open_blockers = []
    with MATRIX.open(newline="", encoding="utf-8") as f:
        for row in csv.DictReader(f):
            evidence = row["evidence"].strip()
            if evidence and not evidence.lower().endswith("isi"):
                if not (ROOT / evidence).exists():
                    missing.append((row["gate"], evidence))
            if row["durum"].strip().upper() == "OPEN" and row["bloklayici"].strip().lower() == "yes":
                open_blockers.append((row["gate"], row["alan"], row["kontrol"]))
    if missing:
        print("FAIL: missing handoff evidence")
        for gate, evidence in missing:
            print(f"  gate {gate}: {evidence}")
        return 2
    print("PASS: v2.4 donanimci handoff evidence exists.")
    if open_blockers:
        print("NOTE: PCB manufacturer release remains blocked:")
        for gate, alan, kontrol in open_blockers:
            print(f"  gate {gate} [{alan}]: {kontrol}")
    return 0

if __name__ == "__main__":
    sys.exit(main())

