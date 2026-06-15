from pathlib import Path
import csv
import sys

ROOT = Path(__file__).resolve().parents[2]
MATRIX = ROOT / "06_Uretim_QA" / "05_EVT_Start_Gate_v2_1" / "EVT_START_GATE_MATRIX_v2_1.csv"

def main() -> int:
    missing = []
    blocked = []
    with MATRIX.open(newline="", encoding="utf-8") as f:
        for row in csv.DictReader(f):
            evidence = row["evidence"].strip()
            status = row["status"].strip().upper()
            if evidence and not evidence.lower().startswith(("to be", "physical")):
                if not (ROOT / evidence).exists():
                    missing.append((row["gate"], evidence))
            if status == "BLOCKED" and row["blocking_for_evt_start"].strip().upper() == "YES":
                blocked.append((row["gate"], row["area"], row["item"]))

    if missing:
        print("FAIL: missing evidence files")
        for gate, evidence in missing:
            print(f"  gate {gate}: {evidence}")
        return 2

    print("PASS: v2.1 evidence file set exists.")
    if blocked:
        print("CONDITIONAL: EVT start still requires physical/EDA closure:")
        for gate, area, item in blocked:
            print(f"  gate {gate} [{area}]: {item}")
        return 1

    print("PASS: EVT start gate fully clear.")
    return 0

if __name__ == "__main__":
    sys.exit(main())

