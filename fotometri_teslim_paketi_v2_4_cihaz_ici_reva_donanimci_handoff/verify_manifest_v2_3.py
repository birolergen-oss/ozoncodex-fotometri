#!/usr/bin/env python3
import csv
import hashlib
from pathlib import Path

root = Path(__file__).resolve().parent
manifest = root / 'MANIFEST_v2_3.csv'
errors = []
rows = []
with manifest.open('r', encoding='utf-8', newline='') as f:
    for row in csv.DictReader(f):
        rows.append(row)
        p = root / row['path']
        if not p.is_file():
            errors.append(f"MISSING: {row['path']}")
            continue
        data = p.read_bytes()
        sha = hashlib.sha256(data).hexdigest()
        if sha != row['sha256']:
            errors.append(f"SHA256 MISMATCH: {row['path']}")
        if str(len(data)) != row['bytes']:
            errors.append(f"SIZE MISMATCH: {row['path']}")

if errors:
    print('FAIL manifest v2.3')
    for e in errors:
        print(e)
    raise SystemExit(1)
print(f'PASS manifest v2.3 rows={len(rows)}')
