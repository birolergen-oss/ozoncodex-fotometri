from pathlib import Path
import csv
import hashlib
import sys

ROOT = Path(__file__).resolve().parent
MANIFEST = ROOT / "MANIFEST_v2_1.csv"

def sha256(path: Path) -> str:
    h = hashlib.sha256()
    with path.open("rb") as f:
        for chunk in iter(lambda: f.read(1024 * 1024), b""):
            h.update(chunk)
    return h.hexdigest()

def main() -> int:
    if not MANIFEST.exists():
        print("FAIL: MANIFEST_v2_1.csv not found")
        return 2

    checked = 0
    with MANIFEST.open(newline="", encoding="utf-8") as f:
        for row in csv.DictReader(f):
            rel = row["path"]
            path = ROOT / rel
            if not path.exists():
                print(f"FAIL missing: {rel}")
                return 2
            size = int(row["size_bytes"])
            digest = row["sha256"]
            if path.stat().st_size != size:
                print(f"FAIL size: {rel}")
                return 2
            if sha256(path) != digest:
                print(f"FAIL sha256: {rel}")
                return 2
            checked += 1

    print(f"PASS manifest v2.1 rows={checked}")
    return 0

if __name__ == "__main__":
    sys.exit(main())

