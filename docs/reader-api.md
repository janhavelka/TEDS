# Read-only integration

The caller selects a region, layout and exact edition. A complete dump, an
extracted logical payload, a file with its own header and a validated sensor
descriptor are different inputs. Keep the original bytes. This API never
operates a bus, writes storage, approves calibration or changes excitation.

## Choose a path

| Available data | Start here | Preserve |
| --- | --- | --- |
| Logical bytes with a known edition | `ieee1451_4::inspectPrefix` for the 2004 layout | Complete logical input, edition and origin |
| Selected simple 32-byte pages | `decodePagedImage`, then inspect the logical result | Physical backup including checksum bytes |
| Single DS2430A application register and page | `decodeLegacyImage`, then inspect its 39 bytes | Both original regions independently |
| Local device, file or other bounded source | Bind a region reader to `ReadSource`, then call `readSnapshot` | Read outcome, raw bytes, profile, source and generation |
| Unknown edition, virtual file with unresolved container, or multi-node arrangement | Keep the dump opaque until identified | Every region, provenance and unsupported reason |
| Remote validated descriptor | Consume the owner's descriptor and health directly | Remote source, channel, generation, freshness and validity |

## Selected paged example

The example below expects a source already bound to one region. The caller
owns the two buffers and keeps them separate. The checked-in
[reader tests](../tests/test_reader.cpp) run this path with two capacities,
nonzero offsets and injected transport faults. The [minimal consumer](../examples/consumer/src/InspectExample.h)
shows direct logical input for a resistance thermometer.

```cpp
#include <TEDS/TEDS.h>

struct Observation {
    teds::ReadStatus read{teds::ReadStatus::InvalidArgument};
    teds::Status mapping{teds::Status::InvalidArgument};
    teds::Status inspection{teds::Status::InvalidArgument};
    teds::ieee1451_4::Prefix prefix{};
};

Observation inspectSelectedPages(teds::ReadSource source, std::size_t selectedBytes,
                                 teds::Buffer raw, teds::Buffer payload) {
    using namespace teds;
    using namespace teds::ieee1451_4;
    Observation out{};
    Bytes dump{}, logical{};
    out.read = readSnapshot(source, 0, selectedBytes, raw, dump);
    if (out.read != ReadStatus::Ok) return out;
    out.mapping = decodePagedImage(dump, payload, logical);
    if (out.mapping != Status::Ok) return out;
    out.inspection = inspectPrefix({Edition::Ieee1451_4_2004, logical}, out.prefix);
    return out;
}
```

Only inspect the next outcome if the preceding one succeeded. On a read error
the raw scratch buffer may be incomplete. Discard it. On a mapping error the
complete physical capture still exists for diagnostics. A successful prefix
inspection yields partial data only.

## Ownership and failure contract

- `Bytes` and `Buffer` borrow storage. Use distinct, stable source, scratch,
  output and active application records. Keep them alive through every use.
  Do not point a published record into scratch that the next request can overwrite.
- Bind one address space to each `ReadSource`. The context supplies any chip,
  node, lock, time limit and expected generation. The callback completes
  synchronously and never retains a buffer. Use an asynchronous owner's
  worker or pass its completed capture directly. Avoid blocking a real-time task.
- `readSnapshot` checks the requested interval, nonzero transfer bound and
  destination size before I/O. It submits at most
  `ceil(count / maxTransfer)` reads of contiguous chunks. There are no retries.
  The callback must cap every access to the supplied buffer, enforce cancellation
  and check source stability. Return `SourceChanged` on replacement. Reject
  results that became stale before publication, including after the last read.
- A reported short transfer stops immediately. Other failure statuses propagate.
  A reported count above the request is a transport error. On error the
  snapshot view is unchanged. No atomic snapshot across concurrent mutations
  is implied. The owner must serialize access or detect change.
- `decodePagedImage` needs complete selected pages with the simple checksum
  mapping. It verifies every page before copying any payload. Both destination
  and view remain unchanged on error. Per page budget 32 raw and 31 logical
  bytes when retaining both. A single-page reader may use `decodePage`.
  Unused, register, foreign or unselected pages must stay outside the input.
- `inspectPrefix` rejects every edition except `Ieee1451_4_2004`. That tag is an
  assertion by the caller. A wrongly labelled dump can still look plausible.
  On failure ignore any previous output. For eight logical bytes it reports
  only what was available. It cannot determine whether a longer record was cut
  at that exact boundary.

## Meaning of a successful inspection

| Stop | Consumed bits | Interpretation |
| --- | ---: | --- |
| SpecialManufacturer | 64 | Raw reserved identity pattern. Do not follow the ordinary template path. |
| BasicOnly | 64 | Only the eight raw bytes are present. Completeness is unknown. |
| OtherSelector | 66 | Selector is available. Additional bits remain opaque. |
| StandardTemplate | 74 | Selector zero and raw ID are available. The body is unparsed, even for known IDs. |

`Uninspected` is the initial state. For selector zero with only nine bytes
the result is `Truncated`. The original tail starts at bit `consumedBits`,
often inside a byte. Never byte-align it, search for another ID or re-encode
from the partial result. An all-zero page passes the additive checksum and
still has a special manufacturer pattern.

The [IEEE interface tutorial](https://standards.ieee.org/wp-content/uploads/import/documents/tutorials/1451d4.pdf)
on printed pages 8–10 and the [template tutorial](https://standards.ieee.org/wp-content/uploads/import/documents/tutorials/teds.pdf)
on pages 1–2 motivate these limited operations. The interface tutorial points
to section 6.4 for descriptor selectors. The underlying normative clause,
complete grammar and independent images remain unverified.
