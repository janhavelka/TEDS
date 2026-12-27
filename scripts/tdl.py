"""Offline IEEE 1451.4-2004 user TDL subset. See docs/tdl.md for exclusions."""

from dataclasses import dataclass
from fractions import Fraction
from hashlib import sha256
import re
from typing import Optional, Union


@dataclass(frozen=True)
class Source:
    """Reviewed bytes and ordered host dependencies. Names are opaque local keys."""

    data: bytes
    imports: tuple[str, ...] = ()


@dataclass(frozen=True)
class Limits:
    """Graph-wide maxima. Callers can lower any default, including to zero."""

    octets: int = 1 << 20
    tokens: int = 65536
    declarations: int = 4096
    symbols: int = 8192
    array_depth: int = 8
    imports: int = 256
    import_depth: int = 32
    selection_depth: int = 8

    def __post_init__(self):
        for name, value in vars(self).items():
            if type(value) is not int or not 0 <= value <= getattr(Limits, name):
                raise ValueError(f"invalid limit: {name}")


@dataclass(frozen=True)
class Location:
    source: str
    line: int
    column: int


class Error(ValueError):
    """First failure. Coordinates are one-based, or 0:edge for host imports."""

    def __init__(self, at: Location, reason: str, construct: str):
        self.at = at
        self.reason = reason
        self.construct = construct[:40]
        super().__init__(f"{at.source}:{at.line}:{at.column}: {reason} ({self.construct!r})")


@dataclass(frozen=True)
class Enumeration:
    at: Location
    name: str
    labels: tuple[str, ...]  # ordered by code, starting at zero


@dataclass(frozen=True)
class Unit:
    """Table 15 metadata. Inline tuples have no name. No numeric conversion."""

    at: Location
    name: Optional[str]
    mode: int
    twice_powers: tuple[int, ...]  # rad, sr, m, kg, s, A, K, mol, cd
    multiplier: Fraction
    offset: Fraction


@dataclass(frozen=True)
class Property:
    at: Location
    name: str
    label: str
    access: Optional[str]
    bits: int
    datatype: Union[str, Enumeration]
    format: str
    unit: Optional[Unit]
    constant: Optional[int]  # assigned values occupy no storage


@dataclass(frozen=True)
class Array:
    at: Location
    name: str
    label: str
    access: Optional[str]
    count_bits: int
    members: tuple[Union[Property, "Array"], ...]


@dataclass(frozen=True)
class Case:
    at: Location
    label: str
    code: int
    body: tuple[Union[Property, Array, "Selection"], ...]


@dataclass(frozen=True)
class Selection:
    at: Location
    label: str
    access: Optional[str]
    bits: int
    cases: tuple[Case, ...]  # sparse, in source order. A listed case may be empty.


@dataclass(frozen=True)
class Template:
    at: Location
    owner: int
    id_bits: int
    number: int
    title: str
    version: int
    version_at: Location
    body: tuple[Union[Enumeration, Unit, Property, Array, Selection], ...]


@dataclass(frozen=True)
class File:
    name: str
    digest: str
    templates: tuple[Template, ...]
    checksum: int


@dataclass(frozen=True)
class Definitions:
    files: tuple[File, ...]
    edition: str = "IEEE 1451.4-2004"
    schema: int = 2


@dataclass(frozen=True)
class _Token:
    at: Location
    text: str

    def fail(self, reason):
        raise Error(self.at, reason, self.text)


class _Budget:
    def __init__(self, limits):
        self.limits = limits
        self.remaining = vars(limits).copy()

    def charge(self, key, token, amount=1):
        if self.remaining[key] < amount:
            token.fail(key + " limit")
        self.remaining[key] -= amount


# One statement per line. A string cannot swallow a terminator or a control byte.
_LEXEME = re.compile(rb'[ \t]+|%?[A-Za-z][A-Za-z0-9_]*|-?[0-9]+(?:\.[0-9]+)?|[,=()]|"[ !#-~]*"')
# Don't let a local declaration reinterpret a command, control or built-in type.
_RESERVED = frozenset("""
    template endtemplate tdl_version_number validation_keycode enumerate ugid
    structarray endstructarray selectcase case endcase endselect abstract align spacing
    id cal usr physical_unit default initialize function readwrite functiontype ctrlfunctionmask
    unint date bit_digit bitbin chr5 ascii unicode string5 string7 string16 stringn
    single conres conrelres
""".split())


class _Line:
    def __init__(self, name, number, raw, budget):
        self.tokens = []
        self.index = 0
        pos = 0
        while pos < len(raw):
            at = Location(name, number, pos + 1)
            match = _LEXEME.match(raw, pos)
            if not match:
                if raw[pos] == ord('"'):
                    bad = re.search(rb"[^ -~]", raw[pos:])
                    if not bad:
                        raise Error(at, "unterminated string", raw[pos:pos + 40].decode("ascii"))
                    pos += bad.start()
                    at = Location(name, number, pos + 1)
                raise Error(at, "unsupported character", f"0x{raw[pos]:02x}")
            pos = match.end()
            if raw[match.start()] in b" \t":
                continue
            if pos - match.start() > 256:
                raise Error(at, "literal limit", raw[match.start():match.start() + 40].decode("ascii"))
            token = _Token(at, match[0].decode("ascii"))
            budget.charge("tokens", token)
            self.tokens.append(token)
        self.end = _Token(Location(name, number, pos + 1), "<end of line>")

    def peek(self):
        return self.tokens[self.index] if self.index < len(self.tokens) else self.end

    def take(self, expected=None):
        token = self.peek()
        if token is self.end:
            token.fail("missing " + (expected or "argument"))
        if expected and token.text != expected:
            token.fail("expected " + expected)
        self.index += 1
        return token

    def finish(self):
        if self.peek() is not self.end:
            self.peek().fail("unexpected argument")

    def string(self):
        token = self.take()
        if not token.text.startswith('"'):
            token.fail("expected string")
        return token.text[1:-1]

    def integer(self, maximum=0xffffffff, minimum=0):
        token = self.take()
        if not token.text.isdigit() or len(token.text) > 10:
            token.fail("invalid unsigned literal")
        value = int(token.text)
        if not minimum <= value <= maximum:
            token.fail("integer out of range")
        return value

    def field(self):
        label = self.string()
        self.take(",")
        level = None
        if self.peek().text != ",":
            access = self.take()
            level = {"id": "ID", "cal": "Cal", "usr": "Usr"}.get(access.text.lower())
            if level is None:
                access.fail("invalid access level")
        self.take(",")
        return label, level, self.integer(32, 1)

    def coefficient(self):
        self.take(",")
        token = self.take()
        if len(token.text) > 32 or not re.fullmatch(r"-?[0-9]+(?:\.[0-9]+)?", token.text):
            token.fail("invalid unit number")
        return token, Fraction(token.text)

    def unit_tuple(self, at, name=None):
        self.take("(")
        token = self.peek()
        mode = self.integer()
        if mode > 3:
            token.fail("unsupported unit mode")
        powers = []
        for _ in range(9):
            token, power = self.coefficient()
            doubled = power * 2
            if doubled.denominator != 1 or not -128 <= doubled <= 126:
                token.fail("invalid unit exponent")
            powers.append(int(doubled))
        token, multiplier = self.coefficient()
        if not multiplier:
            token.fail("zero unit multiplier")
        _, offset = self.coefficient()
        self.take(")")
        return Unit(at, name, mode, tuple(powers), multiplier, offset)


class _Parser:
    def __init__(self, budget):
        self.budget = budget
        self.ids = set()
        self.id_bits = None

    def file(self, name, data):
        self.data = data
        self.name = name
        self.pos = self.number = 0
        templates = []
        while True:
            start = self.pos
            command = self.statement()
            if command.text.lower() == "validation_keycode":
                if not templates:
                    command.fail("missing template")
                if command.at.column != 1:
                    command.fail("indented checksum")
                key = self.line.peek()
                checksum = self.line.integer()
                self.line.finish()
                if checksum != (sum(data[:start]) & 0xffffffff):
                    key.fail("file checksum")
                if self.pos < len(data):
                    self.statement().fail("content after checksum")
                return File(name, sha256(data).hexdigest(), tuple(templates), checksum)
            if command.text.lower() != "template":
                command.fail("expected Template or Validation_Keycode")
            templates.append(self.template(command))

    def statement(self):
        if self.pos == len(self.data):
            raise Error(Location(self.name, self.number + 1, 1), "unexpected end", "<eof>")
        end = self.data.find(b"\n", self.pos)
        stop = len(self.data) if end < 0 else end
        raw = self.data[self.pos:stop]
        if end >= 0 and raw.endswith(b"\r"):
            raw = raw[:-1]
        self.pos = stop if end < 0 else end + 1
        self.number += 1
        self.line = _Line(self.name, self.number, raw, self.budget)
        return self.line.take()

    def template(self, command):
        self.budget.charge("declarations", command)
        line = self.line
        owner = line.peek()
        if line.integer() != 16382:
            owner.fail("unsupported owner")
        line.take(",")
        width = line.peek()
        bits = line.integer(32, 1)
        if self.id_bits is not None and bits != self.id_bits:
            width.fail("inconsistent ID width")
        self.id_bits = bits
        line.take(",")
        key = line.peek()
        number = line.integer((1 << bits) - 1)
        if number in self.ids:
            key.fail("duplicate template ID")
        self.ids.add(number)
        line.take(",")
        title = line.string()
        line.finish()

        version = self.statement()
        if version.text.lower() != "tdl_version_number":
            version.fail("expected TDL_Version_Number")
        value = self.line.peek()
        declared = self.line.integer()
        if declared != 2:
            value.fail({0: "beta version", 1: "draft version"}.get(declared, "unsupported version"))
        self.line.finish()
        self.names = set()
        self.types = {}
        self.units = {}
        body = self.body()
        return Template(command.at, 16382, bits, number, title, declared, version.at, body)

    def symbol(self, token, kind):
        name = (token.text[1:] if kind == "property" else token.text).lower()
        if not name[0].isalpha() or name in _RESERVED:
            token.fail("invalid or reserved name")
        if name in self.names:
            token.fail("duplicate " + kind)
        self.budget.charge("symbols", token)
        self.names.add(name)

    def body(self, selections=0, arrays=0):
        result = []
        close = "EndStructArray" if arrays else "EndCase" if selections else "EndTemplate"
        while True:
            command = self.statement()
            word = command.text.lower()
            if word == close.lower():
                self.line.finish()
                if not result and close != "EndCase":
                    command.fail("empty body")
                return tuple(result)
            if word in ("template", "validation_keycode", "endtemplate"):
                command.fail("missing " + close)
            if word in ("case", "endcase", "endselect", "endstructarray"):
                command.fail("missing " + close if arrays or selections else "unexpected control")
            if word == "tdl_version_number":
                command.fail("repeated version")
            self.budget.charge("declarations", command)
            if word.startswith("%mdef_") and len(word) > 6:
                result.append(self.property(command))
            elif word == "structarray":
                if arrays >= self.budget.limits.array_depth:
                    command.fail("array depth limit")
                name = self.line.take()
                self.symbol(name, "array")
                self.line.take(",")
                label, access, bits = self.line.field()
                self.line.finish()
                members = self.body(selections, arrays + 1)
                result.append(Array(command.at, name.text, label, access, bits, members))
            elif arrays:
                command.fail("illegal array member")
            elif word == "selectcase":
                if selections >= self.budget.limits.selection_depth:
                    command.fail("selection depth limit")
                result.append(self.selection(command, selections + 1))
            elif not selections and word == "enumerate":
                result.append(self.enumeration(command))
            elif not selections and word == "physical_unit":
                result.append(self.unit_definition(command))
            else:
                command.fail("unsupported command")

    def selection(self, command, depth):
        label, access, bits = self.line.field()
        self.line.finish()
        cases = []
        seen = set()
        while True:
            branch = self.statement()
            word = branch.text.lower()
            if word == "endselect":
                self.line.finish()
                if not cases:
                    branch.fail("empty selection")
                return Selection(command.at, label, access, bits, tuple(cases))
            if word != "case":
                branch.fail("missing EndSelect")
            self.budget.charge("declarations", branch)
            title = self.line.string()
            self.line.take(",")
            token = self.line.peek()
            code = self.line.integer()
            self.line.finish()
            if code >= 1 << bits:
                token.fail("case code out of range")
            if code in seen:
                token.fail("duplicate case code")
            seen.add(code)
            cases.append(Case(branch.at, title, code, self.body(depth)))

    def unit_definition(self, command):
        token = self.line.peek()
        name = self.line.string()
        if not name:
            token.fail("empty unit name")
        # Reject case-only collisions but never change the meaning of a quoted label.
        if name.lower() in self.units:
            token.fail("conflicting unit")
        self.budget.charge("symbols", token)
        self.line.take(",")
        unit = self.line.unit_tuple(command.at, name)
        self.line.finish()
        self.units[name.lower()] = unit
        return unit

    def enumeration(self, command):
        name = self.line.take()
        self.symbol(name, "type")
        labels = []
        seen = set()
        while True:
            self.line.take(",")
            token = self.line.peek()
            label = self.line.string()
            if not label or label.lower() in seen:
                token.fail("empty or duplicate enumeration label")
            self.budget.charge("symbols", token)
            labels.append(label)
            seen.add(label.lower())
            if self.line.peek() is self.line.end:
                break
        node = Enumeration(command.at, name.text, tuple(labels))
        self.types[name.text.lower()] = node
        return node

    def property(self, command):
        self.symbol(command, "property")
        line = self.line
        line.take(",")
        label, access, bits = line.field()
        line.take(",")
        token = line.take()
        datatype = "UnInt"
        if token.text.lower() != "unint":
            datatype = self.types.get(token.text.lower())
            if datatype is None:
                token.fail("unresolved type")
            if len(datatype.labels) != 1 << bits:
                token.fail("enumeration width mismatch")
        line.take(",")
        token = line.peek()
        if line.string():
            token.fail("unsupported format")
        line.take(",")
        token = line.peek()
        if token.text == "(":
            unit = line.unit_tuple(token.at)
        else:
            name = line.string()
            unit = self.units.get(name.lower())
            if name and (unit is None or unit.name != name):
                token.fail("unresolved unit")
        if unit is not None and datatype != "UnInt":
            token.fail("unsupported unit on enumeration")
        constant = None
        if line.peek().text == "=":
            assignment = line.take()
            if datatype != "UnInt":
                assignment.fail("unsupported assignment")
            constant = line.integer((1 << bits) - 2)
        line.finish()
        return Property(command.at, command.text[1:], label, access, bits, datatype, "", unit, constant)


def parse_user_2004(root: str, sources: dict[str, Source], limits: Limits = Limits()) -> Definitions:
    """Validate the reachable graph in dependency order or raise Error without a result.

    Supply stable reviewed inputs. Only the caller specifies edges. Shared files
    count once, but every edge and every path is subject to the graph limits.
    """
    budget = _Budget(limits)
    parser = _Parser(budget)
    active = set()
    heights = {}
    files = []

    def visit(name, at, depth):
        if not re.fullmatch(r"[a-zA-Z0-9_.-]{1,64}", name):
            raise Error(at, "invalid source key", name)
        token = _Token(at, name)
        if name in active:
            token.fail("import cycle")
        if depth + heights.get(name, 0) > limits.import_depth:
            token.fail("import depth limit")
        if name in heights:
            return heights[name]
        if name not in sources:
            token.fail("missing source")
        source = sources[name]
        budget.charge("octets", _Token(Location(name, 1, 1), "file"), len(source.data))
        active.add(name)
        height = 0
        for index, child in enumerate(source.imports, 1):
            edge = Location(name, 0, index)
            budget.charge("imports", _Token(edge, child))
            height = max(height, 1 + visit(child, edge, depth + 1))
        active.remove(name)
        heights[name] = height
        files.append(parser.file(name, source.data))
        return height

    visit(root, Location("<root>", 0, 0), 0)
    return Definitions(tuple(files))
