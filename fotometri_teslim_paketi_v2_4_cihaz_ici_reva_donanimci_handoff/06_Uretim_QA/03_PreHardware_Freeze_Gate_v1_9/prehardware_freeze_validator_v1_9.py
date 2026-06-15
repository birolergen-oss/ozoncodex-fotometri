#!/usr/bin/env python3
from pathlib import Path
import csv, sys
root = Path(__file__).resolve().parents[2]
required = [
'00_Dokumantasyon/v1_9_Donanim_Oncesi_Tamamlama/README_v1_9_DONANIM_ONCESI_TAMAMLAMA.md',
'01_PCB/14_PCB_PreHardware_Freeze_v1_9/PCB_ROUTING_HANDOFF_SPEC_v1_9.md',
'01_PCB/14_PCB_PreHardware_Freeze_v1_9/PCB_NETCLASS_AND_DRC_RULES_v1_9.md',
'01_PCB/14_PCB_PreHardware_Freeze_v1_9/BOM_PURCHASE_FREEZE_CHECKLIST_v1_9.csv',
'02_Firmware/09_Firmware_PreHardware_Freeze_v1_9/FIRMWARE_PRE_HARDWARE_BRINGUP_PLAN_v1_9.md',
'03_Mekanik_Optik/08_Mekanik_Optik_PreHardware_Freeze_v1_9/MEKANIK_OPTIK_PRE_FREEZE_REVIEW_v1_9.md',
'04_Entegrasyon_Ozon_Jeneratoru/03_Entegrasyon_PreHardware_Freeze_v1_9/OZON_JENERATORU_PRE_INTEGRATION_CHECK_v1_9.md',
'05_Test_Kalibrasyon/07_PreHardware_Test_Kalibrasyon_v1_9/KALIBRASYON_GAZ_HAZIRLIK_PLANI_v1_9.md',
'06_Uretim_QA/03_PreHardware_Freeze_Gate_v1_9/PRE_HARDWARE_FREEZE_MASTER_MATRIX_v1_9.csv',
'07_Risk_EMC_Guvenlik/02_PreHardware_Risk_Guvenlik_v1_9/PRE_HARDWARE_RISK_REVIEW_v1_9.md',
]
missing=[]
for rel in required:
    if not (root/rel).exists(): missing.append(rel)
if missing:
    print('FAIL missing files:')
    print('\n'.join(missing))
    sys.exit(2)
print('PASS: pre-hardware freeze documentation set exists.')
print('NOTE: PCB fabrication remains blocked until real KiCad routing + DRC/ERC + Gerber export.')
