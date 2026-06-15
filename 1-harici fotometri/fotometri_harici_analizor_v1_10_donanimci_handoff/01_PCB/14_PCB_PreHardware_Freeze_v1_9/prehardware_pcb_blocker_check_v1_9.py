#!/usr/bin/env python3
from pathlib import Path
import re, sys, csv
root = Path(__file__).resolve().parents[2]
pcb_dir = root/'01_PCB'/'06_PCB_Layout'
files = list(pcb_dir.glob('*.kicad_pcb'))
if not files:
    print('FAIL: kicad_pcb not found')
    sys.exit(2)
latest = sorted(files)[-1]
text = latest.read_text(errors='ignore')
segments = len(re.findall(r'\(segment\s', text))
vias = len(re.findall(r'\(via\s', text))
zones = len(re.findall(r'\(zone\s', text))
footprints = len(re.findall(r'\(footprint\s', text))
print(f'PCB_FILE={latest.name}')
print(f'FOOTPRINTS={footprints}')
print(f'SEGMENTS={segments}')
print(f'VIAS={vias}')
print(f'ZONES={zones}')
if segments == 0 and vias == 0:
    print('BLOCKED: PCB has no real routing; do not release Gerbers for fabrication.')
    sys.exit(1)
print('OK: routing primitives detected; still run KiCad DRC/ERC manually.')
