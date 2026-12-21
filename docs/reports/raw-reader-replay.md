# Raw reader fault replay

This host audit runs the [guide's caller](../reader-api.md#selected-paged-example)
with the [walkthrough port](reader-walkthrough.md#client). Both snippets
are compiled outside the checkout against the public header and native
archive. The owner selects the entire four-page region from offset zero.
No encoder or chip driver supplies the expected bytes.

## Input and observations

Start with the [synthetic Basic fields](../../tests/README.md). Their
eight bytes sum to 1200. Place selector zero at bit 64 and ID 255 at
66. Put a second zero and the pattern for ID 33 at 74 and 76. These
last ten bits belong to an opaque body. They test whether the reader
tries to resume at a plausible selector without knowing the length.

The three bytes after Basic are `FC 13 02`. Their sum is 273, so a
first checksum byte of `3F` brings the total to 1536. The middle pages
are zero. The last starts with `FF` and ends with `01`. For the control,
substitute ID 33 for the first ID. The three bytes become `84 10 02`
and the checksum becomes `BA`. Both versions use zero elsewhere.

| Case | Expected observation |
| --- | --- |
| Control | The prefix reports ID 33 at bit 74 with the range flag clear. |
| Replacement | The generation changes after the tenth transfer copies the final 11 bytes. The full scratch image matches, but the read returns `SourceChanged`. Discard scratch. |
| Corruption | Changing the last byte to zero leaves the first three pages valid. The complete capture remains available. Mapping fails at physical bit 768, page 3, before exposing any payload. |
| Unknown length | The first ID remains 255 with the range flag set. All 124 logical bytes survive. The stop at 74 leaves 918 bits uninspected, including the apparent second ID. |

On either failure the caller leaves the prefix uninspected. Default
codec statuses in skipped steps are initial values. Only the first
failed operation supplies a diagnostic. Both successful paths return
a partial prefix. Neither supplies a decoded body or a complete record.

## Replay

From the repository root in PowerShell, set `$work` to an empty build
directory and `$archive` to the matching Release library. The extraction
uses the walkthrough up to its original `main`, then appends the guide
example and the audit entry point below. A zero exit means all four
observations matched.

~~~powershell
@'
from pathlib import Path
import sys
def snippet(path, fence):
    text = Path(path).read_text(encoding="utf-8")
    return text.split(fence + "cpp\n", 1)[1].split("\n" + fence, 1)[0]
walk = snippet("docs/reports/reader-walkthrough.md", "~~~")
guide = snippet("docs/reader-api.md", "```")
audit = snippet("docs/reports/raw-reader-replay.md", "~~~")
client = walk[:walk.index("int main(")] + guide + "\n" + audit + "\n"
Path(sys.argv[1]).write_text(client, encoding="utf-8")
'@ | python -B - "$work/replay.cpp"
g++ -std=c++17 -O2 -Wall -Wextra -Wpedantic -Wconversion -Werror -fno-exceptions -fno-rtti -Iinclude "$work/replay.cpp" "$archive" -o "$work/replay.exe"
& "$work/replay.exe"
$LASTEXITCODE
~~~

## Audit entry point

~~~cpp
enum class Case { Control, Replacement, Corruption, Unknown };

bool replay(Case scenario) {
    Dump image{0x3F,0x34,0x52,0xD1,0x48,0xAA,0xEF,0xCD,0xAB,0xFC,0x13,0x02};
    image[96] = 0xFF;
    image.back() = 1;
    if (scenario == Case::Control) {
        image[0] = 0xBA;
        image[9] = 0x84;
        image[10] = 0x10;
    }
    if (scenario == Case::Corruption) image.back() = 0;
    const auto original = image;
    Port port{image};
    port.replace = scenario == Case::Replacement;
    const ReadSource source{&port, readChunk, image.size(), 13, current};
    Dump raw{};
    std::array<std::uint8_t, 124> payload{};
    payload.fill(0xCD);
    const auto before = payload;
    const auto out = inspectSelectedPages(source, image.size(),
        {raw.data(), raw.size()}, {payload.data(), payload.size()});
    if (port.calls != 10 || raw != original || image != original) return false;
    const auto& p = out.prefix;
    const bool untouched = payload == before && p.stop == PrefixStop::Uninspected &&
        p.consumedBits == 0 && out.inspection.status == Status::InvalidArgument;
    if (scenario == Case::Replacement)
        return out.read == ReadStatus::SourceChanged && current(&port) == ReadStatus::SourceChanged &&
               out.mapping.status == Status::InvalidArgument && untouched;
    if (out.read != ReadStatus::Ok || current(&port) != ReadStatus::Ok) return false;
    if (scenario == Case::Corruption)
        return out.mapping.status == Status::ChecksumMismatch && out.mapping.index == 3 &&
               out.mapping.bitOffset == 768 && untouched;
    for (std::size_t i = 0; i < payload.size(); ++i)
        if (payload[i] != original[1 + i + i / 31]) return false;
    const bool unknown = scenario == Case::Unknown;
    return out.mapping.status == Status::Ok && out.inspection.status == Status::Ok &&
           p.stop == PrefixStop::StandardTemplate && p.consumedBits == 74 && p.selector == 0 &&
           p.templateId == (unknown ? 255 : 33) && p.templateIdOutOfRange == unknown;
}

int main() {
    if (!replay(Case::Control)) return 1;
    if (!replay(Case::Replacement)) return 2;
    if (!replay(Case::Corruption)) return 3;
    if (!replay(Case::Unknown)) return 4;
    return 0;
}
~~~
