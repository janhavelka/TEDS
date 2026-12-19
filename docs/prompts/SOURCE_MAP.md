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

The [local foundation](https://github.com/janhavelka/TEDS/tree/78737c841313bb8233d3686aeb35b80a12e2fcc8) supplies
the starting API. Review [decisions](../decisions.md), [references](../references/README.md)
and [consumer boundaries](../consumer-integration.md). Check [evidence](EVIDENCE.md)
before making new claims. A peer can establish naming and usage conventions.
Use the applicable primary document for protocol and format semantics.

## OneWireEEPROM evidence

The comparison above, the [audit snapshot](https://github.com/janhavelka/OneWireEEPROM/tree/f031bcdcccf28a42dd489a7d7bd775fadac93677)
and the [original consumer comparison](https://github.com/janhavelka/OneWireEEPROM/blob/76d1482533174fcdb73bd8a89a4aa728b1bdc642/docs/consumer-integration.md#blank-state-and-bench-ownership)
are references only. The [P6 comparison](../reports/pre/P6.md#driver-and-campaign-inputs)
found only ROM and CRC helpers in `include/OneWireEEPROM` and `src`
at [the P5 review](https://github.com/janhavelka/OneWireEEPROM/tree/ed519a29508e44e0151ac26157908c294d052dae)
and at the [published consumer contract](https://github.com/janhavelka/OneWireEEPROM/blob/9c7181de8ba2a983463f076a66a08de6aea36f49/docs/consumer-integration.md).
Use its blank-state rules, per-unit handoff and release checklist for
comparison. The driver operations described there remain planned.
The checker rejects those known revisions as `onewire-driver`. A different
hash still needs capability tests. The [documentation follow-up](../reports/pre/P6.md#onewireeeprom-follow-up)
tracks reciprocal links separately (TEDS-D056).
Each repository maintains and tests its own checkers independently.

For host integration record the full reviewed driver commit, public
interfaces and passing capability tests at that commit, including the
real driver on its test transport. Bind `driver-register`, `driver-write`
and `driver-multi` to that same commit when used. Repeat affected tests
on a change. Neither a sibling stage number nor a planned API supplies
this evidence. Host tests can precede a release. For physical use follow
the [bench requirements](SILICON.md#bench-firmware).
