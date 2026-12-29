"""Check the documented provisional bit budgets, independently of the C++ helpers."""
import re


def check_budgets(root, entries, errors):
    doc = (root / "docs/teds-memory-budget.md").read_text(encoding="utf-8")
    index = (root / "docs/templates.md").read_text(encoding="utf-8")
    sensors = {e["id"] for e in entries if e["kind"] == "sensor"}

    def sizing_rows(text, *, budgets=False):
        table = {}
        for line in text.splitlines():
            match = re.match(r"^\|\s*(\d+)(:\s*[^|]+)?\s*\|", line)
            if not match:
                continue
            number = int(match[1])
            if budgets and match[2] and number not in sensors:
                continue  # Separate calibration formula table.
            if number in table:
                errors.append(f"duplicate template sizing row: {number}")
            fields = [part.strip() for part in line.split("|")[2:-1]]
            if budgets:
                # Labelled rows combine ID and name. The other table
                # has a separate name column before the tutorial width.
                if not match[2]:
                    fields = fields[1:]
                if len(fields) >= 2:
                    fields[-2] = re.sub(r"^\*\*(.+)\*\*$", r"\1", fields[-2])
                table[number] = fields
            else:
                table[number] = fields[1:4]
        return table

    published, sensor_rows = sizing_rows(index), sizing_rows(doc, budgets=True)
    capacities = (4*31, 16*31)

    def usage(bits):
        size = (bits+7)//8
        return [f"{bits} / {size}"] + [
            str(cap-size) if cap >= size else "Does not fit" for cap in capacities]

    for entry in entries:
        number = entry["id"]
        width = entry.get("public_summary_max_bits")
        summary = published.get(number, [])
        if not summary or summary[0] != ("—" if width is None else str(width)):
            errors.append(f"template table width mismatch: {number}")
        low, high = entry.get("annex_a_min_bits"), entry.get("annex_a_max_bits")
        extent = str(low) if low == high else f"{low}–{high}"
        if summary[1:] != [extent, entry.get("annex_a_table")]:
            errors.append(f"template Annex A mismatch: {number}")
        if number not in sensors:
            continue
        if not isinstance(high, int) or (number == 28 and high != 355):
            errors.append(f"invalid Annex A maximum: {number}")
            continue
        if number in {26, 28, 29, 43}:
            if width is not None:
                errors.append(f"unexpected tutorial width: {number}")
            expected = [entry.get("annex_a_table"), extent]
        else:
            if width != high:
                errors.append(f"tutorial and Annex A maxima disagree: {number}")
            expected = [str(width)]
        fields, small, large = usage(high + 69)
        if sensor_rows.get(number) != expected + [fields, f"{small} / {large}"]:
            errors.append(f"sensor budget mismatch: {number}")

    if set(sensor_rows) != sensors or set(published) != {e["id"] for e in entries}:
        errors.append("sizing tables disagree with template catalogue")

    bridge_max = next(e.get("annex_a_max_bits") for e in entries if e["id"] == 33)
    if not isinstance(bridge_max, int):
        return  # Already diagnosed above.
    bridge = bridge_max + 69
    rows = {"Bridge only": bridge}
    for n in (5, 10, 16, 17, 20, 64, 98):
        rows[f"Plus {n} calibration points"] = bridge + 2 + 16 + 37*n
    for degree, terms in [("linear", 2), ("quadratic", 3), ("cubic", 4)]:
        rows[f"Plus one {degree} segment, {terms} terms"] = bridge + 2 + 17 + 20 + 39*terms
    for title, bits in rows.items():
        if (doc.count("| " + title + " |") != 1 or
                "| " + " | ".join([title] + usage(bits)) + " |" not in doc):
            errors.append("bridge budget mismatch: " + title)
    for name, fixed, width, unit in (("40", 16, 37, "points"), ("42", 15, 36, "points"),
                                     ("41, one segment", 37, 39, "terms")):
        row = [f"Template {name}"]
        for capacity in capacities:
            count, spare = divmod(capacity*8 - bridge - 2 - fixed, width)
            row.append(f"**{count} {unit}**, {spare} spare bits")
        if "| " + " | ".join(row) + " |" not in doc:
            errors.append("bridge fit count mismatch: " + name)
