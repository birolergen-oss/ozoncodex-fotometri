#!/usr/bin/env python3
import csv, sys
from pathlib import Path

REQUIRED = ['serial','fw_version','pcb_rev','test_name','timestamp','temp_C','adc_ref','adc_meas','ppm','status']

def main(path):
    p = Path(path)
    with p.open(newline='', encoding='utf-8') as f:
        r = csv.DictReader(f)
        missing = [c for c in REQUIRED if c not in r.fieldnames]
        if missing:
            print('FAIL missing columns:', ','.join(missing))
            return 1
        rows = list(r)
    if not rows:
        print('FAIL no rows')
        return 1
    bad = [i+2 for i,row in enumerate(rows) if not row.get('serial') or not row.get('test_name')]
    if bad:
        print('FAIL incomplete rows:', bad[:20])
        return 1
    print(f'PASS rows={len(rows)} file={p.name}')
    return 0

if __name__ == '__main__':
    if len(sys.argv) != 2:
        print('usage: test_report_validator_v1_7.py LOG.csv')
        sys.exit(2)
    sys.exit(main(sys.argv[1]))
