from pathlib import Path
import csv
import sys

ROOT = Path(__file__).resolve().parents[2]
MATRIX = ROOT / "06_Uretim_QA" / "04_Harici_Analizor_Handoff_Gate_v1_10" / "HARICI_ANALIZOR_HANDOFF_GATE_v1_10.csv"

def main() -> int:
    missing = []
    with MATRIX.open(newline="", encoding="utf-8") as f:
        for row in csv.DictReader(f):
            evidence = row["evidence"].strip()
            if evidence and not evidence.lower().startswith("designer"):
                if not (ROOT / evidence).exists():
                    missing.append((row["gate"], evidence))
    if missing:
        print("FAIL: missing handoff evidence")
        for gate, evidence in missing:
            print(f"  gate {gate}: {evidence}")
        return 2
    print("PASS: external analyzer handoff evidence exists.")
    print("NOTE: PCB manufacturer release remains blocked until designer completes routing and DRC/ERC.")
    return 0

if __name__ == "__main__":
    sys.exit(main())

