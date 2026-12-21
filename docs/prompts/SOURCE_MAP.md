# Source map

These are immutable comparison snapshots for the initial plan. Inspect the
current upstream revision read-only before adopting a pattern. Record differences.
No sibling code or runtime dependency is imported through this map.

| Repository | Specific files | Use and limits |
| --- | --- | --- |
| [AT21CS11](https://github.com/janhavelka/AT21CS11/tree/7c940041a16d85d68128a1c33f4e931a13fc22d5) | [AT21CS.h](https://github.com/janhavelka/AT21CS11/blob/7c940041a16d85d68128a1c33f4e931a13fc22d5/include/AT21CS/AT21CS.h), [Bus.h](https://github.com/janhavelka/AT21CS11/blob/7c940041a16d85d68128a1c33f4e931a13fc22d5/include/AT21CS/Bus.h), [Transport.h](https://github.com/janhavelka/AT21CS11/blob/7c940041a16d85d68128a1c33f4e931a13fc22d5/include/AT21CS/Transport.h), [Status.h](https://github.com/janhavelka/AT21CS11/blob/7c940041a16d85d68128a1c33f4e931a13fc22d5/include/AT21CS/Status.h), [CommandContract.h](https://github.com/janhavelka/AT21CS11/blob/7c940041a16d85d68128a1c33f4e931a13fc22d5/examples/common/CommandContract.h), [BringupCli.h](https://github.com/janhavelka/AT21CS11/blob/7c940041a16d85d68128a1c33f4e931a13fc22d5/examples/common/BringupCli.h) | Borrowed bus, passive binding, generation, phase diagnostics and bounded command surface. The AT21CS single-wire protocol is distinct from Dallas 1-Wire. |
| [TMP1x2](https://github.com/janhavelka/TMP1x2/tree/0d5b1ab0858db48cb7ce5210097498e2b95461ca) | [Status.h](https://github.com/janhavelka/TMP1x2/blob/0d5b1ab0858db48cb7ce5210097498e2b95461ca/include/TMP1x2/Status.h), [BoardConfig.h](https://github.com/janhavelka/TMP1x2/blob/0d5b1ab0858db48cb7ce5210097498e2b95461ca/examples/common/BoardConfig.h), [pio.cmd](https://github.com/janhavelka/TMP1x2/blob/0d5b1ab0858db48cb7ce5210097498e2b95461ca/scripts/pio.cmd) | Board-local configuration, typed status and managed Windows PlatformIO entry. |
| [TMP11x](https://github.com/janhavelka/TMP11x/tree/922cc94d9bb517f137aa8f408d4b7b57686f5c08) | [SEQUENCE.json](https://github.com/janhavelka/TMP11x/blob/922cc94d9bb517f137aa8f408d4b7b57686f5c08/docs/prompts/SEQUENCE.json), [COMMON.md](https://github.com/janhavelka/TMP11x/blob/922cc94d9bb517f137aa8f408d4b7b57686f5c08/docs/prompts/COMMON.md), [check_promptset.py](https://github.com/janhavelka/TMP11x/blob/922cc94d9bb517f137aa8f408d4b7b57686f5c08/scripts/check_promptset.py), [Version.h](https://github.com/janhavelka/TMP11x/blob/922cc94d9bb517f137aa8f408d4b7b57686f5c08/include/TMP11x/Version.h) | Version 2 prompt format, audit checkpoints, handoffs, verification and version conventions. |
| [OneWireEEPROM](https://github.com/janhavelka/OneWireEEPROM/tree/033b45dd6d2607fa70d157b352c6d26ad50d9b41) | [device-profile-contract.md](https://github.com/janhavelka/OneWireEEPROM/blob/033b45dd6d2607fa70d157b352c6d26ad50d9b41/docs/device-profile-contract.md), [architecture.md](https://github.com/janhavelka/OneWireEEPROM/blob/033b45dd6d2607fa70d157b352c6d26ad50d9b41/docs/architecture.md), [consumer-integration.md](https://github.com/janhavelka/OneWireEEPROM/blob/033b45dd6d2607fa70d157b352c6d26ad50d9b41/docs/consumer-integration.md) | Driver boundary only. The optional target needs its own future reviewed revision with actual chip access. |

Compare the [original API](https://github.com/janhavelka/TEDS/tree/78737c841313bb8233d3686aeb35b80a12e2fcc8)
with the [reviewed foundation](../verification.md#standalone-build-evidence).
Review [decisions](../decisions.md), [references](../references/README.md)
and [consumer boundaries](../consumer-integration.md). Check [evidence](EVIDENCE.md)
before making new claims. A peer can establish naming and usage conventions.
Use the applicable primary document for protocol and format semantics.

## OneWireEEPROM evidence

The
[comparison of eleven revisions](https://github.com/janhavelka/TEDS/blob/00445b8364d636f5eb38e5ef9bd342769850f352/docs/reports/pre/P6.md#driver-and-campaign-inputs)
found only ROM and CRC helpers in `include/OneWireEEPROM` and `src` through `9c7181d` on 19
December 2026. A local check on 21 December found the same through `5bdcab4`; the eight
commits after `5152e44` changed only comments. The
[checker](../../scripts/check_promptset.py) lists those commits in `COMPARISON_ONLY_DRIVERS`
and rejects them as `onewire-driver`. Use the
[published contract](https://github.com/janhavelka/OneWireEEPROM/blob/9c7181de8ba2a983463f076a66a08de6aea36f49/docs/consumer-integration.md)
for the planned blank-state rules, per-unit handoff and release checklist.

The 20 December architecture review also compared `4a87962`, `ccd9932`
and [5152e44](https://github.com/janhavelka/OneWireEEPROM/tree/5152e44530f27b4f33881e7add8fb4d3fb021b13).
None changed `include/` or `src/` from `9c7181d`. All three remain
comparison-only. Use the [bounded operations](https://github.com/janhavelka/OneWireEEPROM/blob/5152e44530f27b4f33881e7add8fb4d3fb021b13/docs/consumer-integration.md#bounded-operations)
and [capture rules](https://github.com/janhavelka/OneWireEEPROM/blob/5152e44530f27b4f33881e7add8fb4d3fb021b13/docs/consumer-integration.md#reading-a-coherent-image)
to design the fake owner. Verify every capability against the actual API
when a driver revision becomes available.

[OneWireEEPROM 27713de](https://github.com/janhavelka/OneWireEEPROM/tree/27713de639fb270d312f1395842c87fc56898b6a)
linked its format documents and source register to
[TEDS b4ef8dc](https://github.com/janhavelka/TEDS/tree/b4ef8dcf364088f1d353530f66a6d3352cd159ad).
The [reciprocal review](https://github.com/janhavelka/TEDS/blob/00445b8364d636f5eb38e5ef9bd342769850f352/docs/reports/pre/P6.md#onewireeeprom-follow-up)
confirmed the links at `9c7181d`. The OneWireEEPROM maintainer owns the
next pin update. Each repository maintains its own checkers (TEDS-D056).

For host integration record the full reviewed driver commit, public
interfaces and passing capability tests at that commit, including the
real driver on its test transport. Bind `driver-register`, `driver-write`
and `driver-multi` to that same commit when used. Repeat affected tests
on a change. Neither a sibling stage number nor a planned API supplies
this evidence. Host tests can precede a release. For physical use follow
the [bench requirements](SILICON.md#bench-firmware).
