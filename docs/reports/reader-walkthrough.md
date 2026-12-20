# Synthetic load-cell walkthrough

This source review uses the four-page pattern in
[`testRead`](../../tests/test_reader.cpp) as a saved dump, a logical
buffer and a simulated port. There is no file wrapper or four-byte
test transport offset in the dump. The first ten payload bytes sum to
1520. Adding 16 gives 1536. The other three pages each sum to 256.
The raw ID is `(0x84 >> 2) + ((0xBC & 3) << 6) = 33`. The top six bits
of `0xBC` belong to the opaque tail. No body or assigned identity is
claimed. See [fixture provenance](../../tests/README.md).

## Replay

From the checkout, choose an empty build folder for `$work` in PowerShell.
The commands create only the synthetic dump, client and executable there.
Use the C++17 compiler on PATH. The client returns zero only if all
comparisons pass.

```powershell
$work = 'build-reader-walk'
New-Item -ItemType Directory -Force $work | Out-Null
python -c "import pathlib,sys; p=bytes.fromhex('10 34 52 D1 48 AA EF CD AB 84 BC')+bytes(21); pathlib.Path(sys.argv[1]).write_bytes(p+b''.join(bytes([256-i])+bytes(30)+bytes([i]) for i in range(1,4)))" "$work/cell.bin"
python -c "import pathlib,sys; doc=pathlib.Path('docs/reports/reader-walkthrough.md').read_text(encoding='utf-8'); pathlib.Path(sys.argv[1]).write_text(doc.split('\n~~~cpp\n')[1].split('\n~~~')[0]+'\n',encoding='utf-8')" "$work/walk.cpp"
g++ -std=c++17 -Wall -Wextra -Wpedantic -Wconversion -Werror -fno-exceptions -fno-rtti -Iinclude "$work/walk.cpp" src/BasicTEDS.cpp src/BitStream.cpp src/Prefix.cpp src/ReadSource.cpp src/StorageImage.cpp -o "$work/walk.exe"
& "$work/walk.exe" "$work/cell.bin"
$LASTEXITCODE
```

## Client

~~~cpp
#include <TEDS/TEDS.h>
#include <algorithm>
#include <array>
#include <fstream>

using namespace teds;
using namespace teds::ieee1451_4;
constexpr auto edition = Edition::Ieee1451_4_2004;
using Dump = std::array<std::uint8_t, 128>;

bool inspect(Bytes bytes) {
    Prefix p{};
    if (inspectPrefixBits(edition, {bytes, 64}, p).status != Status::Ok ||
        p.stop != PrefixStop::BasicOnly || p.consumedBits != 64) return false;
    const auto cut = inspectPrefixBits(edition, {bytes, 73}, p);
    if (cut.status != Status::Truncated || cut.bitOffset != 66 || cut.index != 6 ||
        p.stop != PrefixStop::BasicOnly) return false;
    if (inspectPrefixBits(edition, {bytes, 74}, p).status != Status::Ok ||
        p.stop != PrefixStop::StandardTemplate || p.consumedBits != 74 ||
        p.selector != 0 || p.templateId != 33 || p.templateIdOutOfRange ||
        p.basic.manufacturerId != 0x1234 || p.basic.modelNumber != 0x2345 ||
        p.basic.versionLetterCode != 0x12 || p.basic.versionNumber != 0x2A ||
        p.basic.serialNumber != 0xABCDEF) return false;
    return inspectPrefixBits(Edition::Iso21451_4_2010, {bytes, 74}, p).status ==
           Status::UnsupportedEdition && p.templateId == 33;
}

struct Port {
    const Dump& data;
    unsigned generation = 1;
    unsigned expected = 1;
    unsigned calls = 0;
    bool replace = false;
};

ReadStatus current(void* ctx) noexcept {
    const auto& port = *static_cast<Port*>(ctx);
    return port.generation == port.expected ? ReadStatus::Ok : ReadStatus::SourceChanged;
}

ReadResult readChunk(void* ctx, std::size_t offset, Buffer out) noexcept {
    auto& port = *static_cast<Port*>(ctx);
    if (offset > port.data.size() || out.size > port.data.size() - offset)
        return {ReadStatus::OutOfRange, 0};
    std::copy_n(port.data.data() + offset, out.size, out.data);
    ++port.calls;
    if (port.replace && offset + out.size == port.data.size()) ++port.generation;
    return {ReadStatus::Ok, out.size};
}

int main(int argc, char** argv) {
    if (argc != 2) return 1;
    Dump file{};
    std::ifstream input(argv[1], std::ios::binary);
    if (!input.read(reinterpret_cast<char*>(file.data()), file.size()) ||
        input.peek() != std::char_traits<char>::eof() || input.bad()) return 2;
    const auto original = file;
    std::array<std::uint8_t, 124> payload{};
    Bytes logical{};
    if (decodePagedImage(edition, {file.data(), file.size()},
                         {payload.data(), payload.size()}, logical).status != Status::Ok ||
        logical.size != 124 || logical.data != payload.data() || file != original ||
        !inspect(logical)) return 3;
    const auto ram = payload;
    if (!inspect({ram.data(), ram.size()})) return 4;

    // The first simple page supplies 31 logical bytes. The next eight
    // (offsets 31 through 38) are zero, so all 39 still sum to 1520.
    const Application8 reg{0x34,0x52,0xD1,0x48,0xAA,0xEF,0xCD,0xAB};
    const Page32 page{0x10,0x84,0xBC};
    Logical39 combined{};
    if (decodeApplicationRegisterImage(edition, reg, page, combined).status != Status::Ok ||
        !std::equal(combined.begin(), combined.end(), ram.begin()) ||
        !inspect({combined.data(), combined.size()})) return 8;
    Payload31 wrong{};
    if (decodePage(edition, page, wrong).status != Status::ChecksumMismatch) return 9;

    Port port{file};
    ReadSource source{&port, readChunk, file.size(), 13, current};
    Dump scratch{};
    Bytes view{};
    if (readSnapshot(source, 0, file.size(), {scratch.data(), scratch.size()}, view)
        != ReadStatus::Ok || port.calls != 10 || view.data != scratch.data() ||
        view.size != file.size() || scratch != original) return 5;
    std::array<std::uint8_t, 124> captured{};
    Bytes mapped{};
    if (decodePagedImage(edition, view, {captured.data(), captured.size()}, mapped).status
        != Status::Ok || captured != ram || !inspect(mapped) || port.calls != 10) return 6;

    Dump pending{};
    port.calls = 0;
    port.replace = true;
    if (readSnapshot(source, 0, file.size(), {pending.data(), pending.size()}, view)
        != ReadStatus::SourceChanged || port.calls != 10 || pending != original ||
        view.data != scratch.data() || view.size != scratch.size() ||
        current(&port) != ReadStatus::SourceChanged) return 7;
    return 0;
}
~~~

The register case tests offline placement only. Its data page fails
the simple checksum alone. Neither transformation observes a lock.

The second capture changes the generation after copying the last 11
bytes. Even a byte-identical result must fail. The old view still points
to the first buffer. The owner's separate freshness check rejects it.
This simulates a reconnect without changing the stored identity.
