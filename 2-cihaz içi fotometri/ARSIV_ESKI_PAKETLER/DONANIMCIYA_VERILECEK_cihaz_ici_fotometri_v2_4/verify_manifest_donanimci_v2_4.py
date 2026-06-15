from pathlib import Path
import csv
import hashlib
import sys

ROOT = Path(__file__).resolve().parent
MANIFEST = ROOT / "MANIFEST_DONANIMCI_v2_4.csv"

def sha256(path: Path) -> str:
    h = hashlib.sha256()
    with path.open("rb") as f:
        for chunk in iter(lambda: f.read(1024 * 1024), b""):
            h.update(chunk)
    return h.hexdigest()

def main() -> int:
    if not MANIFEST.exists():
        print("FAIL: manifest missing")
        return 2
    count = 0
    with MANIFEST.open(newline="", encoding="utf-8") as f:
        for row in csv.DictReader(f):
            p = ROOT / row["path"]
            if not p.exists():
                print(f"FAIL missing: {row['path']}")
                return 2
            if p.stat().st_size != int(row["size_bytes"]):
                print(f"FAIL size: {row['path']}")
                return 2
            if sha256(p) != row["sha256"]:
                print(f"FAIL sha256: {row['path']}")
                return 2
            count += 1
    print(f"PASS donanimci manifest rows={count}")
    return 0

if __name__ == "__main__":
    sys.exit(main())

