# SPDX-License-Identifier: MIT
"""Inspect the unstripped host rehearsal. Repeat on each eventual target image."""
import re
import subprocess
import sys


def main(nm, binary):
    output = subprocess.check_output([nm, "-C", "--defined-only", binary], text=True)
    # MinGW LTO also emits absolute, zero-valued names for eliminated methods.
    code = [m[1] for line in output.splitlines()
            if (m := re.match(r"^\s*[\da-fA-F]+\s+[tTwW]\s+(.+)", line))]
    if not any("onewireeeprom::" in symbol for symbol in code):
        raise SystemExit("No demangled driver code to inspect")
    mutation = re.compile(r"onewireeeprom::(Driver::(write|runWrite|prepareEmulation|permanently|edit)"
                          r"|Session::(stage|copyRow|writeUnit|writeRange|finishPoweredSlot))")
    unexpected = [name for name in code if mutation.search(name)]
    if unexpected:
        raise SystemExit("Unexpected mutation code:\n" + "\n".join(unexpected))
    if not any("bench::observe(" in name for name in code):
        raise SystemExit("No identifiable observation entry point")
    print("PASS: observation entry present, no named driver mutation functions in host text")


if __name__ == "__main__":
    main(*sys.argv[1:])
