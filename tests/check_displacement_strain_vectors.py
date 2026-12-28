# SPDX-License-Identifier: MIT
"""Reproduce the two placements in docs/reports/inputs/displacement-strain-v1.md."""
from datetime import date
from decimal import Decimal as D, localcontext
from fractions import Fraction
from hashlib import sha256
import json
import math
from pathlib import Path
import sys


def check(ok):
    if not ok:
        raise ValueError("displacement/strain worksheet mismatch")


def geometric(start, ratio, count):
    with localcontext() as ctx:
        ctx.prec = 75
        value = D(start)
        tolerance = (D(ratio) - 1) / 2
        values = []
        for k in range(count):
            values.append(value)
            check(abs(float(start) * float(ratio)**k / float(value) - 1) < 5.5e-13)
            value += 2 * tolerance * value
    return D(start), D(ratio), values


response = geometric("1e-6", "1.292", 63)
transformer = geometric("1", "1.086", 127)
factor = geometric("1.5", "1.000844", 8191)
area = geometric("0.2", "1.08", 127)
gauge = geometric("50", "1.000656", 8191)


def single(value, raw):
    x = float(value)
    sign = int(math.copysign(1, x) < 0) << 31
    if not math.isfinite(x):
        check((raw >> 23) & 255 == 255)
        check(bool(raw & 0x7fffff) == math.isnan(x))
        check(math.isnan(x) or sign == raw & (1 << 31))
        return raw
    if x == 0:
        return sign
    exponent = max(0, math.frexp(abs(x))[1] + 126)
    fraction = math.ldexp(abs(x), 150 - max(exponent, 1))
    check(fraction.is_integer())
    return sign + (max(exponent, 1) - 1) * (1 << 23) + int(fraction)


def recover(pair, width, scale):
    raw, value = pair
    if value is None:
        return (1 << width) - 1
    if width == 32:
        return single(value, raw)
    if len(scale) == 2:
        zero, divisor = scale
        k = Fraction(value) * divisor + zero
        check(k.denominator == 1)
        return int(k)
    start, ratio, values = scale
    with localcontext() as ctx:
        ctx.prec = 60
        check(abs(start * ratio**raw / D(value) - 1) < D('1e-19'))
    return min(range(len(values)), key=lambda k: abs(values[k] - D(value)))


def metadata(p):
    (day, stamp), (codes, text), (interval, days), (location, place) = p
    if stamp is None:
        check(day == 65535)
    else:
        d = date.fromisoformat(stamp)
        check(day == (d - date(1998, 1, 1)).days)
        year = lambda y: 365 + (y % 4 == 0 and (y % 100 != 0 or y % 400 == 0))
        months = [31, year(d.year)-337, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31]
        check(day == sum(map(year, range(1998, d.year))) + sum(months[:d.month-1]) + d.day-1)
    alphabet = " ABCDEFGHIJKLMNOPQRSTUVWXYZ,./_@"
    check(codes == [alphabet.index(c) for c in text])
    check(interval == (4095 if days is None else days))
    check(location == (2047 if place is None else place))
    return [(16, day), *((5, k) for k in codes), (12, interval), (11, location)]


def layout(row, profile):
    fields = [(2, 0), (8, row['id'])]
    volts = (-1, 10)
    hz = (-1, 1)
    values = []
    def add(name, width, scale=()):
        pair = profile[name]
        check(recover(pair, width, scale) == pair[0])
        fields.append((width, pair[0]))
        values.append(pair[1])

    if row['id'] == 34:
        fields.append((3, row['travel']))
        for side in ('low', 'high'):
            add(side + '_travel', 32)
        fields.append((1, row['precision']))
        for side in ('low', 'high'):
            add(side + '_ratio', 32 if row['precision'] else 11, (1000, 1000))
        add('response_s', 6, response)
        add('nominal_V', 8, volts)
        add('maximum_V', 8, volts)
        for name in ('nominal_Hz', 'minimum_Hz', 'maximum_Hz'):
            add(name, 12, hz)
        add('impedance_ohm', 7, transformer)
    else:
        for side in ('low', 'high'):
            add(side + '_strain', 14, (8000, 20000))
        for side in ('low', 'high'):
            add(side + '_ratio', 14, (8000, 8000))
        fields.append((5, row['gauge']))
        add('factor', 13, factor)
        add('transverse', 9, (250, 5000))
        add('offset_V_per_V', 20, (500000, 10000000))
        add('poisson', 14, (0, 10000))
        add('modulus_Pa', 14, (0, Fraction(1, 100000000)))
        add('area_mm2', 7, area)
        fields.append((2, row['bridge']))
        add('impedance_ohm', 13, gauge)
        add('response_s', 6, response)
        add('nominal_V', 8, volts)
        add('maximum_V', 8, volts)
    return fields + metadata(profile['metadata']), values


def verify(row, fields, starts):
    image = bytes.fromhex(row['hex'])
    digits = ''.join(format(k, f'0{w}b')[::-1] for w, k in fields)
    check(len(digits) == row['bits'])
    check(bytes(int(digits[i:i+8][::-1], 2) for i in range(0, len(digits), 8)) == image)
    check(len(fields) == len(starts))
    total = 0
    for (width, code), start in zip(fields, starts):
        total += code * 2**start
        check(sum(((image[i//8] >> (i%8)) & 1) << (i-start)
                  for i in range(start, start+width)) == code)
    check(total.to_bytes(len(image), 'little') == image)
    return '{' + ','.join(map(str, image)) + '}'


def positions(row):
    end = row['bits'] - 3
    if row['id'] == 35:
        body = [74, 88, 102, 116, 130, 135, 148, 157, 177, 191, 205, 212, 214, 227, 233, 241]
    else:
        width = 32 if row['precision'] else 11
        body = [74, 77, 109, 141, 142, 142+width]
        body += [142+2*width+i for i in (0, 6, 14, 22, 34, 46, 58)]
    return [64, 66] + body + [end-54+i for i in (0, 16, 21, 26, 31, 43)]


def literal(value):
    if value is None:
        return 'std::nullopt'
    return repr(float(value)) if math.isfinite(float(value)) else 'NAN'


def main():
    source = Path(__file__).with_name('fixtures') / 'displacement-strain-v1.json'
    data = source.read_text(encoding='utf-8')
    check(sha256(data.encode()).hexdigest() ==
          '3ceb4a4bae592971ac0b7e557335319cdfd2809d9297f88f7aa8bc7d7f78d598')
    sheet = json.loads(data)
    basic = list(zip([14, 15, 5, 6, 24], sheet['basic']))
    prefix = [0, 14, 29, 34, 40]
    closing = [(2, 3), (1, 1)]
    lines = ['const Vector vectors[]{']
    sections = {}
    cuts = {}
    for group in ('records', 'retained_only', 'undefined_travel'):
        for row in sheet[group]:
            name = row['profile']
            p = sheet['profiles'][name]
            section, values = layout(row, p)
            offsets = positions(row)
            fields = basic + section + closing
            starts = prefix + offsets + [row['bits']-3, row['bits']-1]
            image = verify(row, fields, starts)
            a, b = (row['travel'], row['precision']) if row['id'] == 34 else (row['gauge'], row['bridge'])
            key = f'{name}:{a}' + (f':{b}' if row['id'] == 35 else '')
            sections[key] = section, offsets
            cuts[row['bits']] = fields, starts
            day, initials, interval, place = p['metadata']
            values = ','.join(map(literal, values))
            lines.append(f"    {{{row['id']},{a},{b},{row['bits']},{{{values}}},"
                         f"{day[0]},\"{initials[1]}\",{interval[0]},{place[0]},{image}}},")
    lines += ['};', 'const Chain chains[]{']
    for row in sheet['chains']:
        (first, s), (second, t) = [sections[k] for k in row['sources']]
        split, end = row['next_selector'], row['closure']
        starts = prefix + s + [i-64+split for i in t] + [end, end+2]
        image = verify(row, basic + first + second + closing, starts)
        lines.append(f"    {{{first[1][1]},{split},{end},{image}}},")
    lines.append('};')
    check(sum(cuts) == 920)
    for size, (fields, starts) in cuts.items():
        lines.append(f'constexpr unsigned starts{size}[]{{' + ','.join(map(str, starts)) + '};')
        for limit in range(size):
            remaining = limit
            for i, (width, _) in enumerate(fields):
                if remaining < width:
                    break
                remaining -= width
            check(limit-remaining == starts[i] == max(x for x in starts if x <= limit))
    if len(sys.argv) == 2:
        Path(sys.argv[1]).write_text('\n'.join(lines)+'\n', encoding='utf-8')
    print("Verified 78 ordinary, 18 retained, 6 invalid, 3 chained records and 920 cuts")


if __name__ == '__main__':
    main()
