#!/usr/bin/env python3
"""BOM / PickPlace / PCB reference cross-check helper.

Usage:
  python BOM_PNP_REFERANS_KONTROL_v1_6.py --bom BOM.csv --pnp pickplace.csv --pcb fotometri_254nm.kicad_pcb

This script is intentionally tolerant because assembler CSV formats vary.
It reports reference mismatches; it does not replace KiCad DRC/ERC.
"""
import argparse, csv, re
from pathlib import Path

def refs_from_bom(path):
    refs=set()
    with open(path, newline='', encoding='utf-8-sig') as f:
        rows=list(csv.DictReader(f))
    for row in rows:
        text=' '.join(str(v) for v in row.values() if v)
        for r in re.findall(r'\b[A-Z]+\d+\b', text):
            refs.add(r)
    return refs

def refs_from_pnp(path):
    refs=set()
    with open(path, newline='', encoding='utf-8-sig') as f:
        rows=list(csv.DictReader(f))
    for row in rows:
        for key in row:
            if key and key.lower() in {'ref','reference','designator','refdes'}:
                if row[key]: refs.add(row[key].strip())
    return refs

def refs_from_pcb(path):
    s=Path(path).read_text(encoding='utf-8', errors='ignore')
    return set(re.findall(r'\(property\s+"Reference"\s+"([A-Z]+\d+)"', s))

def main():
    ap=argparse.ArgumentParser()
    ap.add_argument('--bom', required=True)
    ap.add_argument('--pnp')
    ap.add_argument('--pcb', required=True)
    a=ap.parse_args()
    bom=refs_from_bom(a.bom)
    pcb=refs_from_pcb(a.pcb)
    pnp=refs_from_pnp(a.pnp) if a.pnp else set()
    print(f'BOM refs: {len(bom)}')
    print(f'PCB refs: {len(pcb)}')
    if a.pnp: print(f'PnP refs: {len(pnp)}')
    for name, missing in [('BOM_not_in_PCB', bom-pcb), ('PCB_not_in_BOM', pcb-bom)]:
        print(name + ': ' + (', '.join(sorted(missing)) if missing else 'OK'))
    if a.pnp:
        print('BOM_not_in_PnP: ' + (', '.join(sorted(bom-pnp)) if bom-pnp else 'OK'))
        print('PnP_not_in_BOM: ' + (', '.join(sorted(pnp-bom)) if pnp-bom else 'OK'))
if __name__=='__main__': main()
