"""Compare the owner regression with the separate stage 43 program."""
import json
from pathlib import Path
import subprocess
import sys
import tempfile


def main(owner, inspector):
    with tempfile.TemporaryDirectory() as work:
        path = Path(work) / "image.bin"
        path.write_bytes(bytes.fromhex("9a 11") + bytes(7) + bytes.fromhex("fc ff 5a") +
                         bytes(20) + b"\xff" + bytes(30) + b"\x01")
        observed = subprocess.check_output([owner], text=True, timeout=15).splitlines()
        expected = []
        for bits, code in [(64, 0), (73, 3), (74, 4), (77, 4)]:
            run = subprocess.run([inspector, "inspect", "--source", str(path), "--synthetic",
                                  "--edition", "Ieee1451_4_2004", "--layout", "paged",
                                  "--bits", str(bits)], capture_output=True, timeout=15)
            row = json.loads(run.stdout)
            if run.returncode != code or row["integrity"] != "Matched" or row["validBits"] != bits:
                raise AssertionError((code, run))
            if bits == 73:
                values = [bits, row["status"], row["bitOffset"], row["index"]]
            else:
                raw = row["raw"]
                values = [bits, row["status"], row["consumedBits"], raw["manufacturerId"],
                          raw["modelNumber"], raw["versionLetterCode"], raw["versionNumber"],
                          raw["serialNumber"], raw.get("selector", 0), raw.get("templateId", 0),
                          int(raw.get("templateIdOutOfRange", False))]
            expected.append(" ".join(map(str, values)))
        # Match the combined-fault cases in compareInspector as well.
        path.write_bytes(path.read_bytes()[:-1] + b"\x02")
        for layout, edition, bits, code, status in (
                ("paged", "Ieee1451_4_2004", 77, 5, "ChecksumMismatch"),
                ("paged", "Ieee1451_4_2004", 497, 2, "Truncated"),
                ("paged", "Ieee1451_0_2024", 497, 4, "UnsupportedEdition"),
                ("logical", "Ieee1451_0_2024", 513, 4, "UnsupportedEdition")):
            run = subprocess.run([inspector, "inspect", "--source", str(path), "--synthetic",
                                  "--edition", edition, "--layout", layout, "--bits", str(bits)],
                                 capture_output=True, timeout=15)
            if run.returncode != code or json.loads(run.stdout)["status"] != status:
                raise AssertionError((code, status, run))
        worksheet = Path(__file__).parent / "fixtures" / "node-list-v1.json"
        image = json.loads(worksheet.read_bytes())["assembly"]
        path.write_bytes(bytes.fromhex(image["hex"]))
        run = subprocess.run([inspector, "inspect", "--source", str(path), "--synthetic",
                              "--edition", "Ieee1451_4_2004", "--layout", "logical",
                              "--bits", str(image["bits"])], capture_output=True, timeout=15)
        row = json.loads(run.stdout)
        if run.returncode != 4 or row["stop"] != "OtherSelector" or row["validBits"] != 1198:
            raise AssertionError(run)
        raw = row["raw"]
        values = [row["validBits"], row["status"], row["consumedBits"], raw["manufacturerId"],
                  raw["modelNumber"], raw["versionLetterCode"], raw["versionNumber"],
                  raw["serialNumber"], raw["selector"], 0, 0]
        expected.extend([" ".join(map(str, values)), image["hex"]] * 2)
        if observed != expected:
            raise AssertionError((observed, expected))
        print("Passed port cases, four paged prefixes, four diagnostics and two node images.")


if __name__ == "__main__":
    main(*sys.argv[1:])
