#!/usr/bin/env python3
from pathlib import Path
import csv, hashlib, sys
root=Path(__file__).resolve().parent
m=root/'MANIFEST.csv'
errors=[]; n=0
with m.open(newline='',encoding='utf-8') as f:
    for row in csv.DictReader(f):
        n+=1
        if row['sha256']=='SELF': continue
        p=root/row['path']
        if not p.exists():
            errors.append(f'MISSING {row["path"]}')
            continue
        h=hashlib.sha256(p.read_bytes()).hexdigest()
        if h!=row['sha256']:
            errors.append(f'HASH {row["path"]}')
if errors:
    print('FAIL')
    print('\n'.join(errors[:50]))
    sys.exit(1)
print(f'PASS manifest rows={n}')
