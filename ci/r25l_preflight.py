#!/usr/bin/env python3
"""R25L source/layout preflight. This does not prove a PS4 build."""
import argparse
from pathlib import Path
import sys

def validate(root: Path):
    failures = []
    required = [
        "BACKEND_PCSX2/ps4/vm/CMakeLists.txt",
        "BACKEND_PCSX2/ps4/vm/build-wsl.sh",
        "BACKEND_PCSX2/ps4/toolchain/ps4-love-modern.cmake",
        "BACKEND_PCSX2/tools/ci/fetch-sdk.py",
        "BACKEND_PCSX2/pcsx2/vtlb.cpp",
        "BACKEND_PCSX2/ps4/core/ThreadAffinityPS4.cpp",
        "HIMURA_R25/scripts/verify-r25l-install-identity.py",
        "HIMURA_R25/scripts/package-r25l-side-by-side.sh",
    ]
    for name in required:
        if not (root / name).is_file():
            failures.append("MISSING: " + name)
    identity = root / "HIMURA_R25/scripts/package-r25l-side-by-side.sh"
    if identity.exists():
        txt = identity.read_text(encoding="utf8")
        for value in ("HIMU92511", "01.26", "HIMURAPS2R25L"):
            if value not in txt:
                failures.append("BAD IDENTITY: " + value)
    return failures

if __name__ == "__main__":
    parser = argparse.ArgumentParser()
    parser.add_argument("--root", type=Path, default=Path("."))
    args = parser.parse_args()
    problems = validate(args.root)
    if problems:
        print("\n".join("ERROR: " + p for p in problems), file=sys.stderr)
        sys.exit(1)
    print("PASS: R25L source identity/layout; PS4 PKG compilation NOT verified")
