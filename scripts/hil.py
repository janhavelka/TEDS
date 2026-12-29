# SPDX-License-Identifier: MIT
"""Offline TEDS campaign plan and single-fixture preflight. No device backend."""
import json
import re
import sys


DRIVER = "3085b322077fffb498471c98f0ff61a98af99f34"
PROFILES = {"Ds2431A2Plus": (0x2D, 128), "Ds24b33": (0x23, 512)}
MAX_INPUT = 8192
CASES = {
    62: dict(setup="separate-line-bridge", requires=[15, 40, 80],
             reports=[8, 14, 15, 39, 40, 80],
             instruments=["independent_reader", "analog_recorder", "line_scope"],
             holds=["check independent bridge association and decode branch",
                    "observe analog signal throughout digital traffic",
                    "separately approve disconnect and replacement"],
             excludes=["excitation changes", "calibration admission", "programming"]),
    64: dict(setup="constant-current", requires=[40, 80],
             reports=[8, 39, 40, 80],
             instruments=["independent_reader", "transition_scope", "current_monitor"],
             holds=["verify switching limits, steering and safe measurement state",
                    "port owner controls switching and settling",
                    "confirm safe return even after interruption"],
             excludes=["bridge inference", "measurement before safe confirmation", "programming"]),
    65: dict(setup="multi-node-bridge", requires=[15, 68, 80],
             reports=[8, 9, 10, 11, 12, 14, 15, 37, 39, 40, 68, 74, 75, 80],
             instruments=["independent_reader", "line_scope", "load_monitor"],
             holds=["verify topology, cable, pull-up and measurement points",
                    "check ordered ROMs and all generations through final transfer",
                    "capture independent sensors separately"],
             excludes=["joining independent sensors", "partial assembly", "programming"],
             blocked="missing node mapping, adapter and driver-multi"),
    63: dict(setup="optional-scratch", requires=[42, 62, 80],
             reports=[8, 14, 32, 33, 39, 40, 41, 42, 43, 60, 62, 80],
             instruments=["independent_reader", "program_voltage_monitor", "hold_timer"],
             holds=["require completed 62 and separate scratch authorization",
                    "verify paired edit branches through 33 and 41 and snapshot checks through 43 and 60",
                    "verify backup, journal, approved edit and all budgets",
                    "before mutation record restoration authorization and budgets or approval to leave modified out of service",
                    "require fresh authorization and preflight before restoration"],
             excludes=["OTP", "locks", "controls", "provisioning", "automatic replay"],
             blocked="maintenance disabled pending stage 79 and driver-write"),
}


def plan():
    return dict(driver=DRIVER, ordinary_bytes={k: v[1] for k, v in PROFILES.items()},
                cases=[dict(case=k, **v) for k, v in CASES.items()],
                before_live=["complete 78, 79 and 80 and check 67 on frozen subset",
                             "match tested capability, resolved tag, SDK and image",
                             "verify fixture, owner, reader and electrical limits",
                             "require exact producer reports and handoffs for each decoded or edited branch",
                             "require fresh human approval for each action"],
                unavailable=["attended transport", "tagged target build",
                             "application registers require 36, 72 and driver-register",
                             "extensions require 31 and 69 for maintenance"])


def require(ok, reason):
    if not ok:
        raise ValueError(reason)


def unique(pairs):
    result = dict(pairs)
    require(len(result) == len(pairs), "duplicate key")
    return result


def fields(obj, names):
    require(type(obj) is dict and obj.keys() == set(names), "missing or unexpected fields")


def label(value):
    require(isinstance(value, str) and re.fullmatch(r"[a-zA-Z0-9][a-zA-Z0-9._+-]{0,63}", value),
            "invalid reference")


def check_rom(value, family):
    # Wire order. This consistency check never selects a profile or proves identity.
    require(isinstance(value, str) and re.fullmatch("[0-9a-f]{16}", value), "invalid ROM")
    raw = bytes.fromhex(value)
    require(raw[0] == family, "wrong family for profile")
    crc = 0
    for byte in raw:
        crc ^= byte
        for _ in range(8):
            crc = (crc >> 1) ^ (0x8C if crc & 1 else 0)
    require(crc == 0, "ROM checksum")


def preflight(case, stream):
    require(stream is not None, "missing fixture input")
    data = stream.read(MAX_INPUT + 1)
    require(len(data) <= MAX_INPUT, "fixture too large")
    try:
        fixture = json.loads(data.decode("utf-8"), object_pairs_hook=unique)
    except (UnicodeError, json.JSONDecodeError, RecursionError):
        raise ValueError("invalid fixture JSON") from None
    references = ("board", "fixture", "owner", "reader_version", "association",
                  "cable", "supply", "electrical_review")
    fields(fixture, (*references, "case", "setup", "driver", "edition", "instruments", "binding"))
    spec = CASES[case]
    require(type(fixture["case"]) is int and fixture["case"] == case and
            fixture["setup"] == spec["setup"], "fixture selection mismatch")
    require(fixture["driver"] == DRIVER, "unreviewed driver")
    require(fixture["edition"] == "Ieee1451_4_2004", "unsupported edition")
    for name in references:
        label(fixture[name])
    instruments = fixture["instruments"]
    fields(instruments, spec["instruments"])
    for value in instruments.values():
        label(value)
    binding = fixture["binding"]
    keys = ("port", "route", "epoch", "connection", "configuration", "content", "chip")
    fields(binding, (*keys, "profile", "rom", "address", "bytes"))
    for name in keys:
        require(type(binding[name]) is int and 0 < binding[name] < 2**64, "invalid binding")
    profile = binding["profile"]
    require(isinstance(profile, str) and profile in PROFILES, "unsupported profile")
    family, size = PROFILES[profile]
    check_rom(binding["rom"], family)
    require(type(binding["address"]) is int and binding["address"] == 0 and
            type(binding["bytes"]) is int and binding["bytes"] == size, "whole memory required")
    return dict(case=case, profile=profile, physical_bytes=size, fixture_shape="valid")


def run(args, stream):
    if args == ["plan"]:
        return 0, plan()
    if args == ["attended"]:
        return 3, dict(blocked="no frozen build or attended backend")
    if len(args) == 2 and args[0] == "preflight" and args[1] in map(str, CASES):
        case = int(args[1])
        if "blocked" in CASES[case]:
            return 3, dict(case=case, blocked=CASES[case]["blocked"])
        try:
            return 0, preflight(case, stream)
        except ValueError as exc:
            return 2, dict(case=case, error=str(exc))
        except OSError:
            return 2, dict(case=case, error="fixture read failed")
    return 2, dict(error="usage: hil.py plan | preflight {62,64,65,63} | attended")


def main():
    status, summary = run(sys.argv[1:], getattr(sys.stdin, "buffer", None))
    print(json.dumps(dict(summary, mode="offline", admitted=False, physical_evidence=False)))
    return status


if __name__ == "__main__":
    sys.exit(main())
