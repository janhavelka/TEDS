# SPDX-License-Identifier: MIT
"""Verify Template 36–38 positions and emit frozen inputs for the runtime test."""
from decimal import Decimal
from hashlib import sha256
import itertools
import json
import math
from pathlib import Path
import struct
import sys


def check(ok):
    if not ok:
        raise ValueError("temperature worksheet mismatch")


def image_bytes(row, codes, starts):
    check(len(codes) + 1 == len(starts) and row['bits'] == starts[-1])
    word = 0
    for k, start, end in zip(codes, starts, starts[1:]):
        check(0 <= k < 2**(end-start))
        word += k << start
    image = bytes.fromhex(row['hex'])
    check(image == word.to_bytes((row['bits']+7)//8, 'little'))
    return image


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
    image = image_bytes(row, codes, starts)
    values = [float(Decimal(pair[1] or '0') * scale)
              for pair, scale in zip((low, high, left, right, impedance, delay),
                                     (1, 1, 1000, 1000, 1, 1))]
    columns = ','.join('{' + ','.join(map(str, items)) + '}' for items in (image, raw, values))
    volts = ','.join(pair[1] or 'std::nullopt' for pair in (left, right))
    return f'    {{{columns},{{{volts}}},"{initials[1]}"}},'


def single(pair):
    raw, value = pair
    if value is None:
        check(raw == 0xffffffff)
    elif value == 'nan':
        check(math.isnan(struct.unpack('>f', raw.to_bytes(4, 'big'))[0]))
    else:
        check(struct.pack('>f', float(value)) == raw.to_bytes(4, 'big'))


def resistance_row(bits, image, raw, widths, values, initials):
    special = {'+inf': 'INFINITY', '-inf': '-INFINITY', 'nan': 'NAN'}
    real = [special.get(x, repr(float(x))) if x is not None else '0.0'
            for _, x in values]
    columns = ','.join('{' + ','.join(map(str, items)) + '}' for items in (image, raw, widths, real))
    return f'    {{{bits},{columns},"{initials}"}},'


def rtd(sheet, row):
    p = sheet['profiles'][row['profile']]
    r, c = row['r0'], row['curve']
    r0 = sheet['fixed_r0_ohm'][r] if r < 3 else p['custom_r0_ohm']
    if r < 3:
        single(r0)
    if c < 6:
        abc = sheet['fixed_cvd'][c]
    else:
        abc = p['compact_cvd' if c == 6 else 'single_cvd']
    if c != 6:
        for pair in abc:
            single(pair)
    day, initials, interval, location = p['metadata']
    first = p['temperature_C'] + p['resistance_ohm']
    last = [p['response_s'], *p['current_A']]
    signal, mapping = sheet['signal_mapping']['37']
    raw = [signal, *(k for k, _ in first), mapping, r, r0[0], c,
           *(k for k, _ in abc + last), day[0], *initials[0], interval[0], location[0]]
    # Zero widths mark assignments. Keep their codes in the expected occurrences.
    h = 145 if r == 3 else 125
    curve_widths = [0]*3 if c < 6 else [13, 10, 7] if c == 6 else [32]*3
    widths = [0, 11, 11, 11, 13, 0, 2, 20 if r == 3 else 0, 3,
              *curve_widths, 6, 8, 8, 16, 5, 5, 5, 12, 11]
    response = h + sum(curve_widths)
    d = response + 22
    positions = [0, 14, 29, 34, 40, 64, 66, 74, 85, 96, 107, 120]
    if r == 3:
        positions.append(122)
    positions.append(h-3)
    if c == 6:
        positions.extend([h, h+13, h+23])
    if c == 7:
        positions.extend([h, h+32, h+64])
    positions.extend([response, response+6, response+14, d, d+16, d+21, d+26,
                      d+31, d+43, d+54, d+56, d+57])
    check(len(widths) == len(raw) == 21)
    stored = [k for k, w in zip(raw, widths) if w]
    check(positions[7:-2] == list(itertools.accumulate((w for w in widths if w), initial=74)))
    image = image_bytes(row, sheet['basic'] + [0, 37] + stored + [3, 1], positions)
    return resistance_row(row['bits'], image, raw, widths, first + [r0] + abc + last, initials[1])


def thermistor(sheet, row):
    p = sheet['profiles'][row['profile']]
    first = p['temperature_C'] + p['resistance_ohm']
    for pair in p['steinhart_hart']:
        single(pair)
    last = [p['r0_ohm'], *p['steinhart_hart'], p['response_s'], *p['current_A'], p['heating_W_per_C']]
    day, initials, interval, location = p['metadata']
    signal, mapping = sheet['signal_mapping']['38']
    raw = [signal, *(k for k, _ in first), mapping, *(k for k, _ in last),
           day[0], *initials[0], interval[0], location[0]]
    widths = [0, 11, 11, 18, 18, 0, 20, 32, 32, 32, 6, 8, 8, 5, 16, 5, 5, 5, 12, 11]
    positions = [0, 14, 29, 34, 40, 64, 66, 74, 85, 96, 114, 132, 152, 184, 216, 248,
                 254, 262, 270, 275, 291, 296, 301, 306, 318, 329, 331, 332]
    check(len(widths) == len(raw) == 20)
    stored = [k for k, w in zip(raw, widths) if w]
    check(positions[7:-2] == list(itertools.accumulate((w for w in widths if w), initial=74)))
    image = image_bytes(row, sheet['basic'] + [0, 38] + stored + [3, 1], positions)
    return resistance_row(row['bits'], image, raw, widths, first + last, initials[1])


def chain(sheet, row):
    first, second = (sheet['ordinary'][i] for i in row['rows'])
    ids = [int(r['profile'][:2]) for r in (first, second)]
    # Keep Basic only on the first record and closure only on the second.
    split = first['bits'] - 3
    check(split == row['next_selector'] and row['bits'] == split + second['bits'] - 64)
    left, right = (int.from_bytes(bytes.fromhex(r['hex']), 'little') for r in (first, second))
    word = (left & ((1 << split)-1)) | ((right >> 64) << split)
    image = bytes.fromhex(row['hex'])
    check(image == word.to_bytes((row['bits']+7)//8, 'little'))
    octets = ','.join(map(str, image))
    return f'    {{{ids[0]},{ids[1]},{split},{row["bits"]},{{{octets}}}}},'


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
    check(len(rows) == 28)
    lines = ['constexpr Vector vectors[]{', *(thermocouple(sheet, row) for row in rows), '};']
    rows = [r for r in sheet['ordinary'] + sheet['retained_only'] if r['profile'].startswith('37_')]
    check({(r['r0'], r['curve']) for r in rows if r['profile'] == '37_sample'} ==
          set(itertools.product(range(4), range(8))))
    check(len(rows) == 39 and {r['bits'] for r in rows} == {204, 224, 234, 254, 300, 320})
    lines += ['constexpr RtdVector rtdVectors[]{', *(rtd(sheet, row) for row in rows), '};']
    rows = [r for r in sheet['ordinary'] + sheet['retained_only'] if r['profile'].startswith('38_')]
    check(len(rows) == 5 and {r['profile'] for r in rows} ==
          {'38_sample', '38_low', '38_high', '38_excluded', '38_special'})
    lines += ['constexpr ThermistorVector thermistorVectors[]{',
              *(thermistor(sheet, row) for row in rows), '};']
    check([r['rows'] for r in sheet['chains']] == [[6, 49], [49, 50], [50, 6]])
    lines += ['constexpr Chain chains[]{', *(chain(sheet, row) for row in sheet['chains']), '};']
    if len(sys.argv) == 2:
        Path(sys.argv[1]).write_text('\n'.join(lines) + '\n', encoding='utf-8')
    print('Verified 28 thermocouple, 39 RTD and 5 thermistor images plus 3 chains')


if __name__ == '__main__':
    main()
