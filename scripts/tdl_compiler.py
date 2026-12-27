"""Compile pinned user TDL to a single C++17 Descriptor v1 catalogue in memory."""

from dataclasses import dataclass
from typing import Optional

from . import tdl


@dataclass(frozen=True)
class Pin:
    """One reviewed file revision and template. Use the original octet digest."""

    source: str
    digest: str
    revision: int
    number: int
    id_bits: int
    owner: int = 16382
    version: int = 2
    edition: str = "IEEE 1451.4-2004"


@dataclass(frozen=True)
class _Cost:
    bits: int = 0
    fields: int = 0
    paths: int = 0
    work: int = 0

    def add(self, other, count=1):
        return _Cost(*(a + count * b for a, b in zip(self.values(), other.values())))

    def peak(self, other):
        return _Cost(*map(max, self.values(), other.values()))

    def values(self):
        return self.bits, self.fields, self.paths, self.work


def _text(value):
    # Fixed-width octal also isolates backslashes, question marks and digits.
    return '"' + "".join(f"\\{c:03o}" for c in value.encode("ascii")) + '"'


def _list(items):
    return ", ".join(map(str, items))


def _exact(value):
    if float(value) != value:
        raise ValueError("unit coefficient loses precision")
    return float(value).hex()


class _Body:
    """Append fields in traversal order. Never expand arrays."""

    def __init__(self):
        self.lines = []
        self.types = []
        self.fields = []
        self.labels = []
        self.units = {}
        self.enums = {}
        self.depth = 0

    def table(self, kind, name, items):
        if not 1 <= len(items) <= 256:
            raise ValueError("Descriptor v1 table size")
        self.lines.append(f"inline constexpr {kind} {name}[]{{\n    " +
                          ",\n    ".join(map(str, items)) + "\n};")

    def unit(self, node):
        if len(self.units) >= 255:
            raise ValueError("unit table size")
        self.units[node] = len(self.units) + 1

    def enumeration(self, node):
        name = f"enum{len(self.enums)}"
        self.enums[node] = name
        self.table("const char* const", name + "Labels", [_text(s) for s in node.labels])
        self.table("std::uint32_t", name, range(len(node.labels)))

    def field(self, node):
        prop = isinstance(node, tdl.Property)
        bits = node.count_bits if isinstance(node, tdl.Array) else node.bits
        kind = "Control"
        meanings = ""
        unit = 0
        if prop:
            if node.datatype == "UnInt":
                kind = "UnInt"
            else:
                kind = "Enumeration"
                enum = self.enums[node.datatype]
                meanings = f", {{{enum}, {len(node.datatype.labels)}}}"
            if node.unit is not None:
                if node.unit.name is None:
                    self.unit(node.unit)
                unit = self.units[node.unit]
        role = {None: "Omitted", "ID": "Id", "Cal": "Cal", "Usr": "Usr"}[node.access]
        index = len(self.types)
        self.types.append(f"makeType({{b::Kind::{kind}, {bits}, {unit}}}{meanings})")
        assigned = prop and node.constant is not None
        op = "Assigned" if assigned else "Stored"
        code = node.constant if assigned else 0
        self.fields.append(f"{{d::Op::{op}, {index}, d::Access::ReadOnly, {code}u, "
                           f"0, {{}}, 0, 0, d::Role::{role}, {index + 1}}}")
        self.labels.append(_text(node.label))
        return _Cost(0 if assigned else bits, 1, 0, 1)

    def control(self, node, depth):
        if depth > 8:
            raise ValueError("Descriptor v1 control depth")
        self.depth = max(self.depth, depth)
        index = len(self.fields)
        self.fields.append(None)  # fill after all children have exclusive ends
        if isinstance(node, tdl.Array):
            limit = (1 << node.count_bits) - 1
            element = self.sequence(node.members, depth).add(_Cost(paths=1, work=1))
            cost = _Cost(work=1).add(element, limit)
            self.fields[index] = (f"{{d::Op::Array, {index - 1}, d::Access::ReadOnly, "
                                  f"0, {len(self.fields)}, {{}}, 0, {limit}u}}")
            return cost

        peak = _Cost()
        branches = []
        labels = []
        for case in sorted(node.cases, key=lambda c: c.code):
            peak = peak.peak(self.sequence(case.body, depth))
            branches.append(f"{{{case.code}u, {len(self.fields)}}}")
            labels.append(_text(case.label))
        if len(self.fields) == index + 1:
            raise ValueError("Descriptor v1 requires a nonempty selection range")
        name = f"cases{index}"
        self.table("d::Branch", name, branches)
        self.table("const char* const", name + "Labels", labels)
        self.fields[index] = (f"{{d::Op::Select, {index - 1}, d::Access::ReadOnly, 0, "
                              f"{len(self.fields)}, {{{name}, {len(branches)}}}}}")
        return peak.add(_Cost(paths=1, work=1))

    def sequence(self, nodes, depth=0):
        cost = _Cost()
        for node in nodes:
            if isinstance(node, tdl.Unit):
                self.unit(node)
            elif isinstance(node, tdl.Enumeration):
                self.enumeration(node)
            else:
                cost = cost.add(self.field(node))
                if isinstance(node, (tdl.Array, tdl.Selection)):
                    cost = cost.add(self.control(node, depth + 1))
            if len(self.fields) > 256 or max(cost.values()) > 65535:
                raise ValueError("Descriptor v1 workspace or body limit")
        return cost

    def emit(self, pin, template):
        cost = self.sequence(template.body)
        self.table("d::Type", "types", self.types)
        self.table("d::Field", "fields", self.fields)
        self.table("const char* const", "labels", self.labels)
        self.table("std::uint32_t", "units", range(len(self.units) + 1))
        if self.units:
            self.lines.append("static_assert(std::numeric_limits<double>::is_iec559 && "
                              "std::numeric_limits<double>::digits >= 53);")
            self.table("b::Unit", "physical", [
                f"{{{u.mode}, {{{_list(u.twice_powers)}}}, {_exact(u.multiplier)}, {_exact(u.offset)}}}"
                for u in self.units])
        self.table("std::uint8_t", "digest", bytes.fromhex(pin.digest))
        return "\n".join([
            f"namespace id{template.number} {{",
            *self.lines,
            f"inline constexpr char title[] = {_text(template.title)};",
            f"inline constexpr Bounds bounds{{{_list(cost.values())}, {len(self.fields)}, {self.depth}}};",
            "inline constexpr d::Descriptor definition{",
            f"    1, {{Edition::Ieee1451_4_2004, 16382, {template.number}u}},",
            f"    d::Origin::Compiled, {pin.revision}u, {{digest, 32}},",
            f"    {{fields, {len(self.fields)}}}, {{types, {len(self.types)}}},",
            f"    {{units, {len(self.units) + 1}}}, {template.id_bits}}};",
            "}",
        ])


_HEADER = """#pragma once
#include "RuntimeBinding.h"
#include <limits>

namespace teds::compiled {
namespace d = descriptor;
namespace b = ieee1451_4::binding;
inline constexpr unsigned compilerVersion = 1, tdlVersion = 2, treeSchema = 2;
static_assert(d::DecodedResult::version == 1 && d::maxEntries >= 256 && d::maxDepth >= 8);
struct Bounds { std::size_t bits, fields, paths, work, scratch, depth; };
constexpr d::Type makeType(b::Field field, d::Span<const std::uint32_t> meanings = {}) noexcept {
    auto type = ieee1451_4::runtime::type(field);
    type.meanings = meanings;
    return type;
}"""


def compile_user_2004(root: str, sources: dict[str, tdl.Source], pins: tuple[Pin, ...],
                      *, schema: int = 1, expected: Optional[bytes] = None) -> bytes:
    """Return one deterministic header or raise ValueError without publishing data.

    Use immutable reviewed sources and independent pins. Only selected templates
    are emitted. Pass a cached header as expected to reject stale output.
    No source key, title or label is used as a path or a C++ identifier.
    """
    if type(schema) is not int or schema != 1:
        raise ValueError("unsupported runtime schema")
    if not 1 <= len(pins) <= 256:
        raise ValueError("catalogue size")
    tree = tdl.parse_user_2004(root, sources)
    if tree.schema != 2 or tree.edition != "IEEE 1451.4-2004":
        raise ValueError("unsupported TDL tree")
    available = {t.number: (file, t) for file in tree.files for t in file.templates}
    chosen = {}
    for pin in pins:
        if (any(type(v) is not int for v in (pin.number, pin.id_bits, pin.revision, pin.owner, pin.version))
                or not 1 <= pin.revision <= 0xffffffff or pin.number not in available):
            raise ValueError("invalid revision or template ID")
        if pin.number in chosen:
            raise ValueError("duplicate key")
        file, template = available[pin.number]
        if pin != Pin(file.name, file.digest, pin.revision, template.number, template.id_bits,
                      template.owner, template.version, tree.edition):
            raise ValueError("source or template identity mismatch")
        chosen[pin.number] = _Body().emit(pin, template)
    ids = sorted(chosen)
    entries = _list(f"id{i}::definition" for i in ids)
    result = "\n".join([_HEADER, *(chosen[i] for i in ids),
                        f"inline constexpr d::Descriptor rows[]{{{entries}}};",
                        f"inline constexpr d::Catalogue catalogue{{rows, {len(ids)}}};",
                        "} // namespace teds::compiled", ""]).encode("ascii")
    if expected is not None and result != expected:
        raise ValueError("stale descriptor header")
    return result
