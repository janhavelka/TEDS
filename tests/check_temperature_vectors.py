# SPDX-License-Identifier: MIT
"""Verify Template 36 positions and emit the frozen inputs for the runtime test."""
from decimal import Decimal
from hashlib import sha256
import itertools
import json
from pathlib import Path
import sys


def check(ok):
    if not ok:
        raise ValueError("temperature worksheet mismatch")


def thermocouple(sheet, row):
    profile = sheet['profiles'][row['profile']]
    low, high = profile['temperature_C']
    left, right = profile['voltage_V']
    impedance = profile['impedance_ohm']
    delay = profile['response_s']
    day, initials, interval, location = profile['metadata']
    raw = [low[0], high[0], left[0], right[0], row['tc'], row['junction'],
           impedance[0], delay[0], day[0], *initials[0], interval[0], location[0]]
    starts = [0, 14, 29, 34, 40, 64, 66, 74, 85, 96, 103, 110, 114, 115, 127,
              133, 149, 154, 159, 164, 176, 187, 189, 190]
    codes = sheet['basic'] + [0, 36] + raw + [3, 1]
    check(len(codes) + 1 == len(starts) and row['bits'] == starts[-1])
    word = 0
    for k, start, end in zip(codes, starts, starts[1:]):
        check(0 <= k < 2**(end-start))
        word += k << start
    image = bytes.fromhex(row['hex'])
    check(image == word.to_bytes(24, 'little'))
    values = [float(Decimal(pair[1] or '0') * scale)
              for pair, scale in zip((low, high, left, right, impedance, delay),
                                     (1, 1, 1000, 1000, 1, 1))]
    columns = ','.join('{' + ','.join(map(str, items)) + '}' for items in (image, raw, values))
    volts = ','.join(pair[1] or 'std::nullopt' for pair in (left, right))
    return f'    {{{columns},{{{volts}}},"{initials[1]}"}},'


def main():
    source = Path(__file__).with_name('fixtures') / 'temperature-36-38-v1.json'
    data = source.read_text(encoding='utf-8')
    check(sha256(data.encode()).hexdigest() ==
          '694ad4f14fa34564d6ef16a2b3c4715e7b5f05d747a95e8bafc6b3228be5ae8f')
    sheet = json.loads(data)
    rows = [r for r in sheet['ordinary'] + sheet['retained_only']
            if r['profile'].startswith('36_')]
    check({(r['tc'], r['junction']) for r in rows if r['tc'] < 9} ==
          set(itertools.product(range(9), range(2))))
    check({r['tc'] for r in rows if r['tc'] >= 9} == set(range(9, 16)))
    lines = [thermocouple(sheet, row) for row in rows]
    check(len(lines) == 28)
    if len(sys.argv) == 2:
        Path(sys.argv[1]).write_text('\n'.join(lines) + '\n', encoding='utf-8')
    print('Verified 21 ordinary and 7 retained thermocouple images')


if __name__ == '__main__':
    main()
