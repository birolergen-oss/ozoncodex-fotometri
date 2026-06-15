#!/usr/bin/env python3
"""Factory test runner template for POP16 photometry board.

This is a template. It intentionally does not assume a final serial protocol.
Fill the command strings after firmware UART/RS485 protocol is frozen.
"""
import argparse, csv, datetime, json, sys

COMMANDS = {
    'version': 'VER?\n',
    'adc': 'ADC?\n',
    'alarm_test': 'ALARMTEST\n',
}

def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--serial-number', required=True)
    ap.add_argument('--out', default='factory_test_result.csv')
    ap.add_argument('--dry-run', action='store_true')
    args = ap.parse_args()

    row = {
        'serial_number': args.serial_number,
        'date_time': datetime.datetime.now().isoformat(timespec='seconds'),
        'result': 'DRY_RUN' if args.dry_run else 'TODO',
        'notes': 'Template output; connect to final protocol before production.'
    }
    fields = ['serial_number','date_time','result','notes']
    with open(args.out, 'w', newline='', encoding='utf-8') as f:
        w = csv.DictWriter(f, fieldnames=fields)
        w.writeheader(); w.writerow(row)
    print(json.dumps(row, indent=2))

if __name__ == '__main__':
    main()
